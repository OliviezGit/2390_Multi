Attribute VB_Name = "DatasetGenerator"
Option Explicit

' Offline BMSD v2 generator with automatic project and ECU identification.
' C0.dbmx supplies the parameter layout and ranges. Excel supplies calibration values.
Private Const BlockSize As Long = 4096
Private Const HeaderSize As Long = 96
Private Const MarkerCrc As String = "u32CrcLastIntFlashParamStored"
Private Const MarkerRevision As String = "u32RevisionLastIntFlashParamStored"
Private Const ClipboardUnicode As Long = 13

Private Declare PtrSafe Function BCryptOpenAlgorithmProvider Lib "bcrypt.dll" (ByRef algorithm As LongPtr, ByVal identifier As LongPtr, ByVal implementation As LongPtr, ByVal flags As Long) As Long
Private Declare PtrSafe Function BCryptHash Lib "bcrypt.dll" (ByVal algorithm As LongPtr, ByVal secret As LongPtr, ByVal secretSize As Long, ByRef data As Byte, ByVal length As Long, ByRef digest As Byte, ByVal digestSize As Long) As Long
Private Declare PtrSafe Function BCryptCloseAlgorithmProvider Lib "bcrypt.dll" (ByVal algorithm As LongPtr, ByVal flags As Long) As Long
Private Declare PtrSafe Function MoveFileExW Lib "kernel32" (ByVal currentName As LongPtr, ByVal newName As LongPtr, ByVal flags As Long) As Long
Private Declare PtrSafe Function OpenClipboard Lib "user32" (ByVal owner As LongPtr) As Long
Private Declare PtrSafe Function EmptyClipboard Lib "user32" () As Long
Private Declare PtrSafe Function CloseClipboard Lib "user32" () As Long
Private Declare PtrSafe Function SetClipboardData Lib "user32" (ByVal format As Long, ByVal memory As LongPtr) As LongPtr
Private Declare PtrSafe Function GlobalAlloc Lib "kernel32" (ByVal flags As Long, ByVal size As LongPtr) As LongPtr
Private Declare PtrSafe Function GlobalLock Lib "kernel32" (ByVal memory As LongPtr) As LongPtr
Private Declare PtrSafe Function GlobalUnlock Lib "kernel32" (ByVal memory As LongPtr) As Long
Private Declare PtrSafe Function GlobalFree Lib "kernel32" (ByVal memory As LongPtr) As LongPtr
Private Declare PtrSafe Sub CopyMemory Lib "kernel32" Alias "RtlMoveMemory" (ByVal target As LongPtr, ByVal source As LongPtr, ByVal size As LongPtr)

Private Type CalibrationApp
    name As String
    cpu As Long
    fdsAddress As Double
    fdsSize As Double
    Lists As Collection
    Rows As Collection
    PartNumber As String
    signature() As Byte
    values() As Double
End Type

' Button entry points and callable functions use the same validation and output paths.
Public Sub CreateDataset()
    On Error GoTo Failed
    If RefreshCalibrationTablesIfNeeded() Then Exit Sub
    MsgBox "Dataset generated:" & vbCrLf & GenerateDatasetFile() & vbCrLf & "DatasetCalibration_App01.c" & vbCrLf & "DatasetCalibration_App02.c", vbInformation, ProjectName()
    Exit Sub
Failed:
    MsgBox Err.Description, vbExclamation, "Dataset generator"
End Sub

Public Sub CopyApp01Mapping()
    CopyMapping 0
End Sub

Public Sub CopyApp02Mapping()
    CopyMapping 1
End Sub

Public Function GenerateDatasetFile(Optional ByVal destination As String = "") As String
    Dim apps(0 To 1) As CalibrationApp
    Dim files As Object, identification As Worksheet
    Dim identificationNumber As Double, revision As Double
    Dim pair() As Byte, identity() As Byte, block() As Byte
    Dim signatures(1 To 2, 1 To 1) As Variant
    Dim app As Long, item As Long, offset As Long, hexFile As String
    Dim output As String, mapping01 As String, mapping02 As String

    Set files = CreateObject("Scripting.FileSystemObject")
    Set identification = ThisWorkbook.Worksheets("Identification")
    RefreshDatasetIdentification True
    LoadProject files, apps
    ReadIdentification files, identification, identificationNumber, revision

    ' Finish validating both sheets before touching an output file or a workbook cell.
    For app = 0 To 1
        ReadValues ThisWorkbook.Worksheets(apps(app).name), apps(app)
        signatures(app + 1, 1) = ByteString(apps(app).signature)
    Next app

    ' BMSD-v2 identity binds both layouts and both payloads in application order.
    ReDim identity(0 To 79 + 4 * (apps(0).Rows.count + apps(1).Rows.count))
    PutText identity, 0, "BMSD-v2"
    PutU32 identity, 8, revision
    PutU32 identity, 12, identificationNumber
    offset = 16
    For app = 0 To 1
        PutBytes identity, offset, apps(app).signature
        offset = offset + 32
        For item = 0 To apps(app).Rows.count - 1
            PutU32 identity, offset, apps(app).values(item)
            offset = offset + 4
        Next item
    Next app
    pair = Sha256(identity)

    For app = 0 To 1
        ReDim block(0 To BlockSize - 1)
        PutText block, 4, "BMSD"
        PutU32 block, 8, 2
        PutU32 block, 12, app
        PutU32 block, 16, apps(app).Rows.count
        PutU32 block, 20, revision
        PutBytes block, 24, apps(app).signature
        PutBytes block, 56, pair
        PutU32 block, 88, identificationNumber
        For item = 0 To apps(app).Rows.count - 1
            PutU32 block, HeaderSize + 4 * item, apps(app).values(item)
        Next item
        PutU32 block, 0, BlockCrc(block)
        hexFile = hexFile & BlockHex(apps(app).fdsAddress, block)
    Next app

    ' Render both mappings from the same validated project snapshot as the DST.
    mapping01 = RenderMapping(apps, 0)
    mapping02 = RenderMapping(apps, 1)
    If destination = "" Then
        output = ProjectRoot(files) & "\Dataset\Output"
        If Not files.FolderExists(output) Then files.CreateFolder output
        destination = output & "\DST." & ProjectName() & ".hex"
    Else
        destination = files.GetAbsolutePathName(destination)
        output = files.GetParentFolderName(destination)
    End If
    SaveHex files, files.BuildPath(output, "DatasetCalibration_App01.c"), mapping01
    SaveHex files, files.BuildPath(output, "DatasetCalibration_App02.c"), mapping02
    SaveHex files, destination, hexFile & ":00000001FF" & vbLf
    ' Keep the metadata locked in Excel and allow the macro to refresh it.
    If identification.ProtectContents Then
        identification.Protect DrawingObjects:=True, Contents:=True, Scenarios:=True, UserInterfaceOnly:=True, AllowFiltering:=True
    End If
    identification.Range("B5:B6").Value2 = signatures
    GenerateDatasetFile = destination
End Function

Public Function DatasetMapping(ByVal owner As Long) As String
    Dim apps(0 To 1) As CalibrationApp
    Dim files As Object
    If owner < 0 Or owner > 1 Then Fail "Unknown application owner."
    Set files = CreateObject("Scripting.FileSystemObject")
    LoadProject files, apps
    DatasetMapping = RenderMapping(apps, owner)
End Function

Private Function RenderMapping(ByRef apps() As CalibrationApp, ByVal owner As Long) As String
    Dim row As Object, mapping As Object
    Dim pointers As String, bounds As String, listVariable As String
    Dim lines As Collection, listIndex As Long, slot As Long
    Dim domains As Collection, domain As String, member As String, sizeMember As String
    Dim allowed As Object, key As Variant, words As String, writer As String
    Set domains = New Collection
    For Each row In apps(owner).Rows
        If Len(pointers) > 0 Then
            pointers = pointers & "," & vbCrLf
            bounds = bounds & "," & vbCrLf
        End If
        member = "gDb_t" & row("list") & "." & row("cname")
        sizeMember = member
        If Right$(sizeMember, 1) = "]" Then sizeMember = Left$(sizeMember, InStrRev(sizeMember, "[") - 1) & "[0]"
        domain = "NULL, 0U"
        writer = "NULL"
        Set allowed = row("allowed")
        If allowed.count > 0 Then
            words = ""
            For Each key In allowed.keys
                If Len(words) > 0 Then words = words & ", "
                words = words & WordLiteral(CDbl(key))
            Next key
            domains.Add "static const TUint32 m_cau32Enum" & slot & "[] = { " & words & " };"
            domain = "m_cau32Enum" & slot & ", " & allowed.count & "U"
            writer = "vDatasetWriteEnum" & slot
            domains.Add "static TVoid " & writer & "(TVoid *pvDestination, TUint32 u32Value)"
            domains.Add "{"
            If Left$(CStr(row("nativeType")), 4) = "TINT" Then
                domains.Add "    const TInt32 s32Value = (u32Value <= 0x7FFFFFFFUL) ? (TInt32)u32Value : (-1 - (TInt32)(0xFFFFFFFFUL - u32Value));"
                domains.Add "    *(" & row("enumCType") & " *)pvDestination = (" & row("enumCType") & ")s32Value;"
            Else
                domains.Add "    *(" & row("enumCType") & " *)pvDestination = (" & row("enumCType") & ")u32Value;"
            End If
            domains.Add "}"
        End If
        bounds = bounds & "    {" & row("nativeType") & ", " & WordLiteral(row("minimum")) & ", " _
            & WordLiteral(row("maximum")) & ", " & domain & ", sizeof(" & sizeMember & "), " & writer & "}"
        pointers = pointers & "    &" & member
        slot = slot + 1
    Next row

    Set lines = New Collection
    lines.Add "/**"
    lines.Add " * @file     DatasetCalibration.c"
    lines.Add " * @brief    PDT calibration mapping for " & apps(owner).name & "."
    lines.Add " */"
    lines.Add ""
    lines.Add "/* INCLUDES ======================================================================================== */"
    lines.Add "#include <App_Db.h>"
    lines.Add "#include <App_DefEnu.h>"
    lines.Add "#include ""Dataset.h"""
    lines.Add ""
    lines.Add "/* LOCAL VARIABLE DEFINITIONS ===================================================================== */"
    lines.Add "static const TUint8 m_cau8Schema[] = { " & ByteString(apps(owner).signature, True) & " };"
    lines.Add ""
    lines.Add "// Typed assignments for C enums; actual field widths are validated by the reader."
    lines.Add JoinLines(domains)
    lines.Add "// Each slot stores type, bounds, enum domain, actual C width and typed writer."
    lines.Add "static const TDatasetValueCfg m_catValues[] ="
    lines.Add "{"
    lines.Add bounds
    lines.Add "};"
    lines.Add ""
    lines.Add "static TVoid * const m_capvParameters[] ="
    lines.Add "{"
    lines.Add pointers
    lines.Add "};"
    lines.Add ""
    lines.Add "// Each entry owns a consecutive range of the block's values."
    lines.Add "static const TDatasetListCfg m_catLists[] ="
    lines.Add "{"
    For listIndex = 1 To apps(owner).Lists.count
        Set mapping = apps(owner).Lists(listIndex)
        listVariable = "gDb_t" & mapping("name")
        lines.Add "    {"
        lines.Add "        &" & listVariable & ".tListRoot,"
        lines.Add "        &" & listVariable & "." & MarkerCrc & ","
        lines.Add "        &" & listVariable & "." & MarkerRevision & ","
        lines.Add "        " & mapping("count") & "U"
        lines.Add IIf(listIndex < apps(owner).Lists.count, "    },", "    }")
    Next listIndex
    lines.Add "};"
    lines.Add ""
    lines.Add "/* GLOBAL VARIABLE DECLARATIONS ==================================================================== */"
    lines.Add "const TDatasetCfg g_ctDatasetCfg ="
    lines.Add "{"
    lines.Add "    { GU32_PARAM_DATASET_ID, " & owner & "U, " & apps(owner).Rows.count & "U, m_cau8Schema, m_catValues },"
    lines.Add "    0x" & HexAddress(apps(owner).fdsAddress) & "UL,"
    lines.Add "    m_catLists,"
    lines.Add "    (TUint16)(sizeof(m_catLists) / sizeof(m_catLists[0])),"
    If owner = 0 Then
        lines.Add "    m_capvParameters,"
        lines.Add "    " & apps(owner).PartNumber & ","
        lines.Add "    (TUint16)sizeof(" & apps(owner).PartNumber & "),"
        lines.Add "    " & apps(1 - owner).cpu & "U"
    Else
        lines.Add "    m_capvParameters"
    End If
    lines.Add "};"
    RenderMapping = JoinLines(lines)
End Function

Private Sub CopyMapping(ByVal owner As Long)
    On Error GoTo Failed
    CopyText DatasetMapping(owner)
    MsgBox "Paste the clipboard into C0_C/src/apps/App0" & (owner + 1) & "/Dataset/DatasetCalibration.c.", vbInformation, ProjectName()
    Exit Sub
Failed:
    MsgBox Err.Description, vbExclamation, "Dataset generator"
End Sub

Private Sub CopyText(ByVal text As String)
    Dim memory As LongPtr, address As LongPtr
    Dim size As LongPtr, errorText As String, opened As Boolean
    On Error GoTo Failed
    text = text & vbNullChar
    size = LenB(text)
    memory = GlobalAlloc(2, size) ' GMEM_MOVEABLE. Clipboard owns the allocation on success.
    If memory = 0 Then Fail "Could not allocate clipboard memory."
    address = GlobalLock(memory)
    If address = 0 Then Fail "Could not access clipboard memory."
    CopyMemory address, StrPtr(text), size
    GlobalUnlock memory
    If OpenClipboard(Application.Hwnd) = 0 Then Fail "Clipboard is busy."
    opened = True
    If EmptyClipboard() = 0 Then Fail "Could not open the clipboard for writing."
    If SetClipboardData(ClipboardUnicode, memory) = 0 Then Fail "Could not copy the C mapping."
    memory = 0
    CloseClipboard
    Exit Sub
Failed:
    errorText = Err.Description
    If opened Then CloseClipboard
    If memory <> 0 Then GlobalFree memory
    Fail errorText
End Sub

Private Function ProjectRoot(ByVal files As Object) As String
    ProjectRoot = files.GetParentFolderName(ThisWorkbook.Path)
End Function

Private Sub LoadProject(ByVal files As Object, ByRef apps() As CalibrationApp)
    Dim doc As Object, node As Object, ids As Object, types As Object
    Dim identifier As Object, export As String
    Dim owner As Long
    DiscoverDatasetLayout files, apps
    export = ProjectRoot(files) & "\XML\C0.dbmx"
    Set doc = CreateObject("MSXML2.DOMDocument.6.0")
    doc.async = False
    doc.resolveExternals = False
    doc.preserveWhiteSpace = True
    doc.setProperty "ProhibitDTD", True
    If Not doc.Load(export) Then Fail "Could not read " & export & ". " & doc.parseError.reason

    Set types = CreateObject("Scripting.Dictionary")
    For Each node In doc.SelectNodes("/MachineDataDBM/MatchInfo/Datatypes/Datatype")
        types.Add node.getAttribute("Key"), node.getAttribute("Value")
    Next node
    Set ids = CreateObject("Scripting.Dictionary")
    Set identifier = CreateObject("VBScript.RegExp")
    identifier.pattern = "^[A-Za-z_][A-Za-z_0-9]*$"
    For owner = 0 To 1
        apps(owner).name = "App0" & (owner + 1)
        LoadApp doc, ids, types, identifier, apps(owner), "NvParamGeneral_" & (owner + 1)
    Next owner
End Sub

Private Sub LoadApp(ByVal doc As Object, ByVal ids As Object, ByVal types As Object, ByVal identifier As Object, ByRef app As CalibrationApp, ByVal baseName As String)
    Dim list As Object, candidates As Collection, ordered As Collection
    Dim listNames As Object, name As String, pattern As Object
    Dim entries As String, json As String, ascii() As Byte
    Dim headerFile As Object, fs As Object, enumHeader As String
    Set fs = CreateObject("Scripting.FileSystemObject")
    Set headerFile = fs.OpenTextFile(ProjectRoot(fs) & "\C0_C\src\apps\" & app.name & "\AUTO_CEN_" & EcuType() & "\App_DefEnu.h", 1, False, 0)
    enumHeader = headerFile.ReadAll
    headerFile.Close

    ' Accept the base name and numbered lists of the same owner. Use native indices for block order.
    Set candidates = New Collection
    Set listNames = CreateObject("Scripting.Dictionary")
    Set pattern = CreateObject("VBScript.RegExp")
    pattern.pattern = "^" & baseName & "(_[A-Za-z0-9_]+)?$"
    For Each list In doc.SelectNodes(".//ListPar")
        name = Field(list, "HeaderPar/Name")
        If pattern.Test(name) Then
            If listNames.Exists(name) Then Fail "Duplicate PDT list " & name & "."
            listNames.Add name, True
            candidates.Add list
        End If
    Next list
    If candidates.count = 0 Then Fail "No PDT parameter list for " & app.name & "."

    Set app.Rows = New Collection
    Set app.Lists = New Collection
    Set ordered = SortedNodes(candidates, "HeaderPar/Index")
    For Each list In ordered
        LoadList list, ids, types, identifier, app, entries, enumHeader
    Next list
    If app.Rows.count > (BlockSize - HeaderSize) \ 4 Then Fail "Too many values for the 4 KiB block of " & app.name & "."
    If app.name = "App01" And Len(app.PartNumber) = 0 Then Fail "Missing App01 DST part number."

    json = "{""app"":" & JsonQuote(app.name) & ",""format"":1,""parameters"":[" & entries & "],""product"":" & JsonQuote(ProjectName()) & "}"
    ascii = StrConv(json, vbFromUnicode)
    app.signature = Sha256(ascii)
End Sub

Private Sub LoadList(ByVal list As Object, ByVal ids As Object, ByVal types As Object, ByVal identifier As Object, ByRef app As CalibrationApp, ByRef entries As String, ByVal enumHeader As String)
    Dim header As Object, variables As Object, variable As Object, mapping As Object
    Dim ordered As Collection, defaults As Object, defaultValue As Object, positions As Object
    Dim permission As Object, row As Object
    Dim code As String, dataType As String, kind As String, json As String, listName As String
    Dim nativeType As String, enumCType As String, enumSchema As String, readOnlyApps As String
    Dim symbols As Object, allowed As Object, enumDef As Object, enumInfo As Object, peer As Object
    Dim key As Variant, word As Double
    Dim index As Double, comId As Double, listIndex As Double, flashIndex As Double
    Dim low As Double, high As Double, nominal As Double
    Dim dimension As Long, item As Long, firstCount As Long
    Dim foundCrc As Boolean, foundRevision As Boolean

    firstCount = app.Rows.count
    Set header = list.SelectSingleNode("HeaderPar")
    listName = Field(header, "Name")
    If Field(header, "MainApplication") <> app.name Or Field(header, "Type") <> "DB_NVM" _
        Or Field(header, "Class") <> "DB_NVM_PAR" Or Field(header, "NvmCrcProtectionActive") <> "true" Then
        Fail "Expected a CRC-protected NvMem parameter list owned by " & app.name & ": " & listName & "."
    End If
    For Each peer In header.SelectNodes("ReadOnlyApplications/ReadOnlyApplication/Name")
        If Len(readOnlyApps) > 0 Then readOnlyApps = readOnlyApps & ", "
        readOnlyApps = readOnlyApps & peer.text
    Next peer
    listIndex = Unsigned(Field(header, "Index"), listName & " index")
    flashIndex = Unsigned(Field(header, "VersionIndexDataFlashValues"), listName & " flash index")
    Set variables = list.SelectNodes("Variables/Variable")
    If variables.length > 255 Then Fail "More than 255 MATCH variables in " & listName & "."
    Set ordered = SortedNodes(variables, "Index")

    For Each variable In ordered
        code = Field(variable, "CodeName")
        If Not identifier.Test(code) Then Fail "Invalid PDT code name in " & listName & "."
        index = Unsigned(Field(variable, "Index"), code & " index")
        comId = Unsigned(Field(variable, "ComId"), code & " ComId")
        If ids.Exists(comId) Then Fail "Duplicate PDT ComId for " & code & "."
        ids.Add comId, True
        dimension = Unsigned(Field(variable, "Dimension"), code & " dimension", 1000)
        dataType = Field(variable, "Type")
        kind = Field(variable, "Kind")
        Set defaults = variable.SelectNodes("DefaultDatasets/DefaultDataset/DefaultValues/DefaultValue")
        If code = MarkerCrc Or code = MarkerRevision Then
            If dataType <> "U32TUINT32" Or kind <> "VAR" Or dimension <> 1 Or defaults.length <> 1 Then
                Fail code & " must be a scalar U32."
            End If
            If PdtNumber(types, Field(defaults.item(0), "Value"), code, 4294967295#) <> 0 Then Fail code & " default must be zero."
            If PdtSlotWord(types, Field(variable, "Min"), "TUINT32", code) <> 0# Or PdtSlotWord(types, Field(variable, "Max"), "TUINT32", code) <> 4294967295# Then Fail "Invalid marker bounds: " & code
            RequireDiagnosticRO variable, code
            If code = MarkerCrc Then
                If foundCrc Then Fail "Duplicate CRC marker in " & listName & "."
                foundCrc = True
            Else
                If foundRevision Then Fail "Duplicate revision marker in " & listName & "."
                foundRevision = True
            End If
        Else
            nativeType = NativeScalar(dataType)
            enumCType = "": enumSchema = ""
            Set symbols = CreateObject("Scripting.Dictionary")
            Set allowed = CreateObject("Scripting.Dictionary")
            If nativeType = "" Then
                Set enumInfo = ResolveEnum(variable.ownerDocument, dataType, enumHeader, app.name)
                nativeType = enumInfo("native")
                enumCType = enumInfo("ctype")
                enumSchema = enumInfo("signature")
                Set symbols = enumInfo("symbols")
            Else
                Set symbols = NativeEnumSymbols(types, nativeType)
            End If
            If nativeType = "" Or dimension = 0 Or defaults.length <> dimension _
                Or (kind <> "ARR" And kind <> "VAR") Or (kind = "VAR" And dimension <> 1) Then
                Fail "Unsupported PDT parameter " & listName & "." & code & "."
            End If
            ' Bind F182 to the actual owner list even when the PDT lists are renamed or split.
            If app.name = "App01" And code = "au8DST_Arquus_Pn" Then
                If nativeType <> "TUINT8" Or kind <> "ARR" Or dimension <> 16 Then Fail "Expected a 16-byte U8 array for the App01 DST part number."
                RequireDiagnosticRO variable, code
                If Len(app.PartNumber) > 0 Then Fail "Duplicate App01 DST part number."
                app.PartNumber = "gDb_t" & listName & "." & code
            End If
            low = ResolvedWord(types, symbols, Field(variable, "Min"), nativeType, code)
            high = ResolvedWord(types, symbols, Field(variable, "Max"), nativeType, code)
            If Not InSlotRange(low, low, high, nativeType) Then Fail "Invalid PDT bounds for " & code & "."
            If Len(enumCType) > 0 Then
                For Each key In symbols.keys
                    word = CDbl(symbols(key))
                    If InSlotRange(word, low, high, nativeType) Then
                        If Not allowed.Exists(word) Then allowed.Add word, True
                    End If
                Next key
                If allowed.count = 0 Or allowed.count > 65535 Then Fail "Invalid enum domain for " & code & "."
            End If
            Set positions = CreateObject("Scripting.Dictionary")
            If kind = "ARR" Then
                For Each defaultValue In defaults
                    item = Unsigned(CStr(defaultValue.getAttribute("Index")), code & " array index", dimension - 1)
                    If positions.Exists(item) Then Fail "Duplicate array index for " & code & "."
                    positions.Add item, defaultValue
                Next defaultValue
            Else
                positions.Add CLng(0), defaults.item(0)
            End If
            For item = 0 To dimension - 1
                Set defaultValue = positions(item)
                nominal = ResolvedWord(types, symbols, Field(defaultValue, "Value"), nativeType, code)
                If Not InSlotRange(nominal, low, high, nativeType) Then Fail "Invalid PDT range for " & code & "."
                If allowed.count > 0 Then
                    If Not allowed.Exists(nominal) Then Fail "Default is not an allowed enum value for " & code & "."
                End If
                Set row = CreateObject("Scripting.Dictionary")
                row.Add "code", code
                row.Add "cname", code
                row.Add "list", listName
                row.Add "nativeType", nativeType
                row.Add "minimum", low
                row.Add "maximum", high
                row.Add "dataType", dataType
                row.Add "uuid", Field(variable, "Id")
                row.Add "minimumText", Field(variable, "Min")
                row.Add "maximumText", Field(variable, "Max")
                row.Add "defaultText", Field(defaultValue, "Value")
                row.Add "unit", Field(variable, "UnitEcu")
                row.Add "description", Field(variable, "VariableDescription")
                row.Add "shared", readOnlyApps
                row.Add "enumCType", enumCType
                row.Add "constants", types
                row.Add "symbols", symbols
                row.Add "allowed", allowed
                If kind = "ARR" Then
                    row("code") = code & "[" & item & "]"
                    ' The ACB emits a scalar member for a dimension-one array.
                    If dimension = 1 Then
                        If Left$(code, 1) <> "a" Then Fail "Unexpected name for a one-element array: " & code & "."
                        row("cname") = Mid$(code, 2)
                    Else
                        row("cname") = row("code")
                    End If
                End If
                app.Rows.Add row
                json = "{""code"":" & JsonQuote(row("code")) & ",""comid"":" & Dec(comId) _
                    & ",""description"":" & JsonQuote(Field(variable, "VariableDescription"))
                If kind = "ARR" Then json = json & ",""dimension"":" & Dec(dimension) & ",""element"":" & Dec(item)
                json = json & ",""factor"":" & JsonField(variable, "ServiceToolFactor") & ",""flash_index"":" & Dec(flashIndex) _
                    & ",""id"":" & JsonField(variable, "Id") & ",""index"":" & Dec(index) & ",""list"":" & JsonQuote(listName) _
                    & ",""list_index"":" & Dec(listIndex) & ",""maximum"":" & Dec(high) & ",""minimum"":" & Dec(low) _
                    & ",""offset"":" & JsonField(variable, "ServiceToolOffset") & ",""type"":" & JsonQuote(dataType) _
                    & ",""unit"":" & JsonField(variable, "UnitEcu")
                If Len(enumSchema) > 0 Then json = json & ",""enum"":" & enumSchema
                json = json & "}"
                If Len(entries) > 0 Then entries = entries & ","
                entries = entries & json
            Next item
        End If
    Next variable
    If Not foundCrc Or Not foundRevision Then Fail "Missing NvMem identity fields in " & listName & "."
    If app.Rows.count = firstCount Then Fail "No calibration values in " & listName & "."
    Set mapping = CreateObject("Scripting.Dictionary")
    mapping.Add "name", listName
    mapping.Add "count", app.Rows.count - firstCount
    app.Lists.Add mapping
End Sub

Private Sub RequireDiagnosticRO(ByVal variable As Object, ByVal code As String)
    Dim level As Variant, node As Object
    For Each level In Array("IDE_DEVELOPMENT", "ENGINEERING", "INTEGRATION", "OEM", "SERVICE", "PRODUCTION", "DEALER", "CUSTOMER")
        Set node = variable.SelectSingleNode("AccessRights/AccessRight[@Name='" & CStr(level) & "']")
        If node Is Nothing Then Fail "Missing diagnostic level for " & code & "."
        If node.text <> "RO" Then Fail code & " must be protected from diagnostic writes."
    Next level
End Sub

Private Function SortedNodes(ByVal variables As Object, ByVal indexPath As String) As Collection
    Dim result As Collection, variable As Object, slot As Object
    Dim index As Double, otherIndex As Double, position As Long
    Set result = New Collection
    For Each variable In variables
        index = Unsigned(Field(variable, indexPath), "PDT index")
        For position = 1 To result.count
            Set slot = result(position)
            otherIndex = Unsigned(Field(slot, indexPath), "PDT index")
            If index = otherIndex Then Fail "Duplicate PDT index."
            If index < otherIndex Then Exit For
        Next position
        If position > result.count Then
            result.Add variable
        Else
            result.Add variable, Before:=position
        End If
    Next variable
    Set SortedNodes = result
End Function

Private Function Field(ByVal node As Object, ByVal name As String) As String
    Dim value As Object
    Set value = node.SelectSingleNode(name)
    If Not value Is Nothing Then Field = value.text
End Function

Private Function PdtNumber(ByVal types As Object, ByVal text As String, ByVal label As String, ByVal maximum As Double) As Double
    If types.Exists(text) Then text = types(text)
    PdtNumber = Unsigned(text, label, maximum)
End Function

Private Function Unsigned(ByVal text As String, ByVal label As String, Optional ByVal maximum As Double = 4294967295#) As Double
    Dim position As Long, digit As Long, value As Double
    If Len(text) = 0 Then Fail label & " is empty."
    For position = 1 To Len(text)
        digit = AscW(Mid$(text, position, 1)) - 48
        If digit < 0 Or digit > 9 Then Fail label & " must be an unsigned integer."
        value = value * 10# + digit
        If value > maximum Then Fail label & " is outside its permitted range."
    Next position
    Unsigned = value
End Function

Private Function CellText(ByVal cell As Range) As String
    Dim value As Variant
    If cell.HasFormula Then Fail "Formula in " & cell.Worksheet.name & "!" & cell.address(False, False) & "."
    value = cell.Value2
    If IsError(value) Then Fail "Excel error in " & cell.Worksheet.name & "!" & cell.address(False, False) & "."
    CellText = CStr(value)
End Function

Private Sub ReadIdentification(ByVal files As Object, ByVal sheet As Worksheet, ByRef identification As Double, ByRef revision As Double)
    Dim names As Variant, row As Long, owner As Long
    Dim file As Object, text As String, pattern As Object, matches As Object
    names = Array("Field", "product", "format", "revision", "App01_schema", "App02_schema", "PARAM_DATASET_ID")
    For row = 1 To 7
        If CellText(sheet.Cells(row, 1)) <> names(row - 1) Then Fail "Unexpected label in Identification!A" & row & "."
        text = CellText(sheet.Cells(row, 2))
    Next row
    If CellText(sheet.Range("B1")) <> "Value" Or CellText(sheet.Range("B2")) <> ProjectName() _
        Or CellText(sheet.Range("B3")) <> "1" Then Fail "Unexpected workbook product or format."
    revision = Unsigned(CellText(sheet.Range("B4")), "Dataset revision")
    identification = Unsigned(text, "PARAM_DATASET_ID")
    If revision = 0 Or identification = 0 Then Fail "Dataset revision and compatibility identifier must be nonzero."

    ' Require the same compatibility number in the PDT-generated C headers and the workbook.
    Set pattern = CreateObject("VBScript.RegExp")
    pattern.pattern = "^#define[ \t]+GU32_PARAM_DATASET_ID[ \t]+\(\(TUint32\)[ \t]*([0-9]+)\)"
    pattern.MultiLine = True
    For owner = 1 To 2
        Set file = files.OpenTextFile(ProjectRoot(files) & "\C0_C\src\apps\App0" & owner & "\AUTO_CEN_" & EcuType() & "\App_DefEnu.h")
        text = file.ReadAll
        file.Close
        Set matches = pattern.Execute(text)
        If matches.count <> 1 Then Fail "Missing PDT compatibility identifier for App0" & owner & "."
        If Unsigned(matches(0).SubMatches(0), "PDT identifier") <> identification Then
            Fail "Workbook compatibility identifier differs from the PDT identifier for App0" & owner & "."
        End If
    Next owner
End Sub

Private Function CalibrationTableMatches(ByVal sheet As Worksheet, ByRef app As CalibrationApp) As Boolean
    Dim item As Long, row As Object
    If sheet.Cells(sheet.Rows.count, 1).End(xlUp).row <> app.Rows.count + 1 Then Exit Function
    For item = 1 To app.Rows.count
        Set row = app.Rows(item)
        If CellText(sheet.Cells(item + 1, 1)) <> row("list") & "." & row("code") Then Exit Function
        If CellText(sheet.Cells(item + 1, 3)) <> row("dataType") Then Exit Function
        If CellText(sheet.Cells(item + 1, 9)) <> row("uuid") Then Exit Function
    Next item
    CalibrationTableMatches = True
End Function

' An explicit interactive migration is required when the exported PDT schema changes.
' Keep edited values only for the same list, code, PDT UUID and declared type.
Private Function RefreshCalibrationTablesIfNeeded() As Boolean
    Dim apps(0 To 1) As CalibrationApp, files As Object, owner As Long
    Dim changed As Boolean
    Set files = CreateObject("Scripting.FileSystemObject")
    LoadProject files, apps
    For owner = 0 To 1
        If Not CalibrationTableMatches(ThisWorkbook.Worksheets(apps(owner).name), apps(owner)) Then changed = True
    Next owner
    If Not changed Then
        RefreshEnumValidation apps
        Exit Function
    End If
    RefreshCalibrationTablesIfNeeded = True
    If MsgBox("PDT calibration layout changed. Rebuild both tables from C0.dbmx? Existing values are retained only for unchanged parameter identities; new parameters use PDT defaults. No HEX will be generated until you review the tables and click CreateDataset again.", vbYesNo + vbQuestion + vbDefaultButton2, "Dataset generator") <> vbYes Then Exit Function
    For owner = 0 To 1
        RebuildCalibrationTable ThisWorkbook.Worksheets(apps(owner).name), apps(owner)
    Next owner
    RefreshEnumValidation apps
    With ThisWorkbook.Worksheets("Identification")
        If .ProtectContents Then .Protect DrawingObjects:=True, Contents:=True, Scenarios:=True, UserInterfaceOnly:=True, AllowFiltering:=True
        .Range("B5:B6").ClearContents
    End With
    MsgBox "PDT tables updated. Review the values and the Dataset ID, then click CreateDataset again.", vbInformation, "Dataset generator"
End Function

Private Sub RebuildCalibrationTable(ByVal sheet As Worksheet, ByRef app As CalibrationApp)
    Dim previous As Object, row As Object, key As String, item As Long, last As Long, dest As Long
    Dim value As String, output() As Variant, wasProtected As Boolean, reason As String
    Set previous = CreateObject("Scripting.Dictionary")
    last = sheet.Cells(sheet.Rows.count, 1).End(xlUp).row
    For item = 2 To last
        key = CellText(sheet.Cells(item, 1)) & "|" & CellText(sheet.Cells(item, 3)) & "|" & CellText(sheet.Cells(item, 9))
        If previous.Exists(key) Then Fail "Duplicate prior calibration row in " & sheet.name & "."
        previous.Add key, CellText(sheet.Cells(item, 2))
    Next item
    ReDim output(1 To app.Rows.count, 1 To 10)
    For item = 1 To app.Rows.count
        Set row = app.Rows(item)
        output(item, 1) = row("list") & "." & row("code")
        output(item, 3) = row("dataType")
        output(item, 9) = row("uuid")
        key = output(item, 1) & "|" & output(item, 3) & "|" & output(item, 9)
        value = CStr(row("defaultText"))
        If previous.Exists(key) Then value = CStr(previous(key))
        output(item, 2) = value
        output(item, 4) = row("minimumText")
        output(item, 5) = row("maximumText")
        output(item, 6) = row("defaultText")
        output(item, 7) = row("unit")
        output(item, 8) = row("shared")
        output(item, 10) = row("description")
    Next item
    wasProtected = sheet.ProtectContents
    On Error GoTo Failed
    If wasProtected Then sheet.Unprotect
    If sheet.AutoFilterMode Then sheet.AutoFilterMode = False
    If last > 1 Then
        For item = 2 To last
            ClearGeneratedEnumValidation sheet.Cells(item, 2)
        Next item
        sheet.Range("A2:J" & last).ClearContents
    End If
    dest = app.Rows.count + 1
    With sheet.Range("A2:J" & dest)
        .NumberFormat = "@"
        .Locked = True
        .Value2 = output
    End With
    sheet.Range("B2:B" & dest).Locked = False
    sheet.Range("A1:J" & dest).AutoFilter
    If wasProtected Then sheet.Protect DrawingObjects:=True, Contents:=True, Scenarios:=True, UserInterfaceOnly:=True, AllowFiltering:=True
    Exit Sub
Failed:
    reason = Err.Description
    If wasProtected Then sheet.Protect DrawingObjects:=True, Contents:=True, Scenarios:=True, UserInterfaceOnly:=True, AllowFiltering:=True
    Fail reason
End Sub

Private Sub ReadValues(ByVal sheet As Worksheet, ByRef app As CalibrationApp)
    Dim item As Long, row As Object, value As Double
    If CellText(sheet.Range("A1")) <> "Parameter" Or CellText(sheet.Range("B1")) <> "Value" Then
        Fail "Missing parameter and value headers in " & app.name & "."
    End If
    If sheet.Cells(sheet.Rows.count, 1).End(xlUp).row <> app.Rows.count + 1 _
        Or sheet.Cells(sheet.Rows.count, 2).End(xlUp).row <> app.Rows.count + 1 Then
        Fail "Workbook parameter count differs from the PDT in " & app.name & "."
    End If
    If Not CalibrationTableMatches(sheet, app) Then Fail "Calibration table identity differs from PDT in " & app.name & ". Use CreateDataset to refresh."
    ReDim app.values(0 To app.Rows.count - 1)
    For item = 1 To app.Rows.count
        Set row = app.Rows(item)
        If CellText(sheet.Cells(item + 1, 1)) <> row("list") & "." & row("code") Then
            Fail "Workbook parameter differs from the PDT in " & app.name & "!A" & (item + 1) & "."
        End If
        value = ResolvedWord(row("constants"), row("symbols"), CellText(sheet.Cells(item + 1, 2)), row("nativeType"), row("code"))
        Dim allowed As Object
        Set allowed = row("allowed")
        If allowed.count > 0 Then
            If Not allowed.Exists(value) Then Fail "Value is not an allowed enum member for " & row("list") & "." & row("code") & "."
        End If
        If Not InSlotRange(value, row("minimum"), row("maximum"), row("nativeType")) Then
            Fail "Value outside the PDT range for " & row("list") & "." & row("code") & "."
        End If
        app.values(item - 1) = value
    Next item
End Sub

' Native MATCH database scalars. Custom enums are resolved against the owning generated header.
Private Function NativeScalar(ByVal dataType As String) As String
    Select Case dataType
        Case "BOTBOOLEAN", "CHTCHAR", "U8TUINT8", "I8TINT8"
            NativeScalar = Mid$(dataType, 3)
        Case "U16TUINT16", "I16TINT16", "U32TUINT32", "I32TINT32", "F32TFLOAT32"
            NativeScalar = Mid$(dataType, 4)
        Case "BI2TBIT2", "BI3TBIT3", "BI4TBIT4", "BI5TBIT5", "BI6TBIT6", "BI7TBIT7"
            NativeScalar = Mid$(dataType, 4)
    End Select
End Function


' Native MATCH symbols come from /MachineDataDBM/MatchInfo/Datatypes/Datatype.
' Do not invent labels or duplicate native numeric constants. MIN/MAX are bounds,
' not state labels. Unnamed representable values keep a decimal choice.
' Only user-defined C enums use discrete domains and generated typed writers.
Private Function NativeEnumSymbols(ByVal types As Object, ByVal nativeType As String) As Object
    Dim result As Object, represented As Object, key As Variant
    Dim prefix As String, name As String, word As Double, minimum As Long, maximum As Long, number As Long
    Set result = CreateObject("Scripting.Dictionary")
    Set represented = CreateObject("Scripting.Dictionary")
    Select Case nativeType
        Case "TBOOLEAN"
            If Not types.Exists("FALSE") Or Not types.Exists("TRUE") Then Fail "Missing MATCH Boolean definitions. Regenerate C0.dbmx."
            For Each key In Array("FALSE", "TRUE")
                word = SlotWord(CStr(types(key)), nativeType, CStr(key))
                result.Add CStr(key), word
                If Not represented.Exists(word) Then represented.Add word, True
            Next key
            If represented.Count <> 2 Then Fail "Inconsistent MATCH Boolean definitions."
        Case "TBIT2", "TBIT3", "TBIT4", "TBIT5", "TBIT6", "TBIT7"
            prefix = "BI" & Right$(nativeType, 1) & "_"
            If Not types.Exists(prefix & "MIN") Or Not types.Exists(prefix & "MAX") Then Fail "Missing MATCH bounds for " & nativeType & "."
            minimum = CLng(SlotWord(CStr(types(prefix & "MIN")), nativeType, prefix & "MIN"))
            maximum = CLng(SlotWord(CStr(types(prefix & "MAX")), nativeType, prefix & "MAX"))
            If minimum > maximum Then Fail "Invalid MATCH bounds for " & nativeType & "."
            For Each key In types.Keys
                name = CStr(key)
                If Left$(name, Len(prefix)) = prefix And name <> prefix & "MIN" And name <> prefix & "MAX" Then
                    word = SlotWord(CStr(types(key)), nativeType, name)
                    If word < minimum Or word > maximum Then Fail "MATCH symbol outside its native bounds: " & name
                    result.Add name, word
                    If Not represented.Exists(word) Then represented.Add word, True
                End If
            Next key
            For number = minimum To maximum
                word = CDbl(number)
                If Not represented.Exists(word) Then result.Add Dec(word), word
            Next number
    End Select
    Set NativeEnumSymbols = result
End Function

Private Function PdtSlotWord(ByVal types As Object, ByVal text As String, ByVal nativeType As String, ByVal label As String) As Double
    If types.Exists(text) Then text = types(text)
    PdtSlotWord = SlotWord(text, nativeType, label)
End Function

Private Function NativeWidth(ByVal nativeType As String) As Long
    Select Case nativeType
        Case "TBOOLEAN", "TBIT2", "TBIT3", "TBIT4", "TBIT5", "TBIT6", "TBIT7", "TCHAR", "TINT8", "TUINT8": NativeWidth = 1
        Case "TINT16", "TUINT16": NativeWidth = 2
        Case "TINT32", "TUINT32", "TFLOAT32": NativeWidth = 4
        Case Else: Fail "Unsupported storage type: " & nativeType
    End Select
End Function

Private Function ResolvedWord(ByVal types As Object, ByVal symbols As Object, ByVal value As String, ByVal nativeType As String, ByVal label As String) As Double
    Dim key As String
    key = Trim$(value)
    If Left$(key, 3) = "GE_" Then key = Mid$(key, 4)
    If symbols.Exists(key) Then
        ResolvedWord = CDbl(symbols(key))
    Else
        ResolvedWord = PdtSlotWord(types, value, nativeType, label)
    End If
End Function

' Match the XML enum to the actual generated C type in this application. The DBMX can
' repeat identical definitions for two applications without including an owner attribute.
' Do not silently choose conflicting definitions; compare the owner header and domain.
Private Function ResolveEnum(ByVal doc As Object, ByVal definition As String, ByVal headerText As String, ByVal owner As String) As Object
    Dim candidate As Object, info As Object, selected As Object
    For Each candidate In doc.SelectNodes("/MachineDataDBM/EnumDefinitions/EnumDefinition")
        If CStr(candidate.getAttribute("Definition")) = definition Then
            Set info = ReadEnumDefinition(candidate, headerText, definition)
            If Not info Is Nothing Then
                If selected Is Nothing Then
                    Set selected = info
                ElseIf selected("signature") <> info("signature") Then
                    Fail "Ambiguous enum definition " & definition & " for " & owner & "."
                End If
            End If
        End If
    Next candidate
    If selected Is Nothing Then Fail "Unsupported or unresolved PDT enum " & definition & " for " & owner & ". Regenerate MATCH."
    Set ResolveEnum = selected
End Function

Private Function ReadEnumDefinition(ByVal candidate As Object, ByVal headerText As String, ByVal definition As String) As Object
    Dim native As String, ctype As String, name As String, block As String, signature As String
    Dim pattern As Object, matches As Object, hit As Object, item As Object, symbols As Object
    Dim generated As Object, result As Object, word As Double, value As String, key As Variant, keys As Variant, a As Long, b As Long, swap As Variant
    native = CStr(candidate.getAttribute("Datatype"))
    If NativeScalar(native) <> "" Then native = NativeScalar(native)
    Select Case native
        Case "TINT8", "TUINT8", "TINT16", "TUINT16", "TINT32", "TUINT32"
        Case Else: Exit Function
    End Select
    ctype = "E" & CStr(candidate.getAttribute("Name"))
    Set pattern = CreateObject("VBScript.RegExp")
    pattern.pattern = "^[A-Za-z_][A-Za-z_0-9]*$"
    If Not pattern.Test(ctype) Or Not pattern.Test(definition) Then Exit Function
    pattern.Global = True
    pattern.pattern = "typedef[ \t\r\n]+enum[ \t\r\n]*\{([^}]*)\}[ \t]+" & ctype & "[ \t]*;"
    Set matches = pattern.Execute(headerText)
    If matches.count <> 1 Then Exit Function
    block = matches(0).SubMatches(0)
    Set generated = CreateObject("Scripting.Dictionary")
    pattern.MultiLine = True
    pattern.pattern = "^[ \t]*GE_([A-Za-z_][A-Za-z_0-9]*)[ \t]*=[ \t]*([^,\r\n/]+)"
    For Each hit In pattern.Execute(block)
        name = hit.SubMatches(0)
        If Not (name = definition & "_8BIT" Or name = definition & "_16BIT" Or name = definition & "_32BIT") Then
            If generated.Exists(name) Then Exit Function
            generated.Add name, Trim$(hit.SubMatches(1))
        End If
    Next hit
    Set symbols = CreateObject("Scripting.Dictionary")
    For Each item In candidate.SelectNodes("EnumValues/EnumValue")
        name = CStr(item.getAttribute("Name"))
        value = CStr(item.getAttribute("Value"))
        If symbols.Exists(name) Or Not generated.Exists(name) Then Exit Function
        word = SlotWord(value, native, definition & "." & name)
        ' MATCH currently emits decimal enumerator constants. Refuse unknown expressions.
        If SlotWord(CStr(generated(name)), native, definition & "." & name) <> word Then Exit Function
        symbols.Add name, word
    Next item
    If symbols.count = 0 Or symbols.count <> generated.count Then Exit Function
    keys = symbols.keys
    For a = 0 To UBound(keys) - 1
        For b = a + 1 To UBound(keys)
            If StrComp(CStr(keys(a)), CStr(keys(b)), vbBinaryCompare) > 0 Then
                swap = keys(a): keys(a) = keys(b): keys(b) = swap
            End If
        Next b
    Next a
    signature = "{""ctype"":" & JsonQuote(ctype) & ",""native"":" & JsonQuote(native) & ",""symbols"":{"
    For Each key In keys
        If Right$(signature, 1) <> "{" Then signature = signature & ","
        signature = signature & JsonQuote(CStr(key)) & ":" & Dec(CDbl(symbols(key)))
    Next key
    signature = signature & "}}"
    Set result = CreateObject("Scripting.Dictionary")
    result.Add "native", native
    result.Add "ctype", ctype
    result.Add "symbols", symbols
    result.Add "signature", signature
    Set ReadEnumDefinition = result
End Function

Private Function SlotWord(ByVal text As String, ByVal nativeType As String, ByVal label As String) As Double
    Static integerPattern As Object, floatPattern As Object
    Dim number As Double, minimum As Double, maximum As Double
    Dim binary32 As Single, bits As Long
    text = Trim$(text)
    If nativeType = "TBOOLEAN" Then
        Select Case UCase$(text)
            Case "TRUE", "VRAI": text = "1"
            Case "FALSE", "FAUX": text = "0"
        End Select
    End If

    ' Accept decimal text in invariant or local notation and round F32 exactly once.
    If nativeType = "TFLOAT32" Then
        If floatPattern Is Nothing Then
            Set floatPattern = CreateObject("VBScript.RegExp")
            floatPattern.pattern = "^[+-]?([0-9]+(\.[0-9]*)?|\.[0-9]+)([Ee][+-]?[0-9]+)?$"
        End If
        text = Replace$(text, ",", ".")
        If Not floatPattern.Test(text) Then Fail label & " requires a finite F32 value."
        number = Val(text)
        If Abs(number) > 3.40282346638529E+38 Then Fail label & " is outside the F32 range."
        binary32 = CSng(number)
        If binary32 <> 0! Then
            CopyMemory VarPtr(bits), VarPtr(binary32), 4
            SlotWord = UnsignedLong(bits)
        End If
        Exit Function
    End If

    If integerPattern Is Nothing Then
        Set integerPattern = CreateObject("VBScript.RegExp")
        integerPattern.pattern = "^[+-]?[0-9]+$"
    End If
    If Not integerPattern.Test(text) Then Fail label & " requires an integer value."
    Select Case nativeType
        Case "TBOOLEAN": maximum = 1
        Case "TBIT2", "TBIT3", "TBIT4", "TBIT5", "TBIT6", "TBIT7"
            maximum = 2 ^ CInt(Right$(nativeType, 1)) - 1
        Case "TCHAR": minimum = -127: maximum = 127
        Case "TINT8": minimum = -128: maximum = 127
        Case "TUINT8": maximum = 255
        Case "TINT16": minimum = -32768: maximum = 32767
        Case "TUINT16": maximum = 65535
        Case "TINT32": minimum = -2147483648#: maximum = 2147483647#
        Case "TUINT32": maximum = 4294967295#
        Case Else: Fail "Unsupported native type for " & label & "."
    End Select
    number = Val(text)
    If number < minimum Or number > maximum Then Fail label & " is outside the " & nativeType & " range."

    ' Signed values use a sign-extended 32-bit word. Double is exact for every integer here.
    If number < 0# Then number = number + 4294967296#
    SlotWord = number
End Function

Private Function UnsignedLong(ByVal value As Long) As Double
    UnsignedLong = CDbl(value)
    If value < 0 Then UnsignedLong = UnsignedLong + 4294967296#
End Function

Private Function WordLiteral(ByVal word As Double) As String
    If word >= 2147483648# Then word = word - 4294967296#
    WordLiteral = "0x" & Right$("00000000" & Hex$(CLng(word)), 8) & "UL"
End Function

Private Function OrderedWord(ByVal word As Double, ByVal nativeType As String) As Double
    ' Compare encoded words numerically, including negative numbers and finite F32.
    If nativeType = "TFLOAT32" Then
        If word = 0# Or word = 2147483648# Then
            OrderedWord = 2147483648#
        ElseIf word >= 2147483648# Then
            OrderedWord = 4294967295# - word
        Else
            OrderedWord = 2147483648# + word
        End If
    ElseIf word >= 2147483648# And (nativeType = "TCHAR" Or Left$(nativeType, 4) = "TINT") Then
        OrderedWord = word - 4294967296#
    Else
        OrderedWord = word
    End If
End Function

Private Function InSlotRange(ByVal word As Double, ByVal low As Double, ByVal high As Double, ByVal nativeType As String) As Boolean
    Dim ordered As Double
    ordered = OrderedWord(word, nativeType)
    InSlotRange = (ordered >= OrderedWord(low, nativeType) And ordered <= OrderedWord(high, nativeType))
End Function

Private Function JsonField(ByVal node As Object, ByVal name As String) As String
    Dim value As Object
    Set value = node.SelectSingleNode(name)
    If value Is Nothing Then
        JsonField = "null"
    Else
        JsonField = JsonQuote(value.text)
    End If
End Function

Private Function JsonQuote(ByVal text As String) As String
    Dim result As String, position As Long, code As Long, character As String
    result = """"
    For position = 1 To Len(text)
        character = Mid$(text, position, 1)
        code = AscW(character) And &HFFFF&
        Select Case code
            Case 8: result = result & "\b"
            Case 9: result = result & "\t"
            Case 10: result = result & "\n"
            Case 12: result = result & "\f"
            Case 13: result = result & "\r"
            Case 34, 92: result = result & "\" & character
            Case 32 To 126: result = result & character
            Case Else: result = result & "\u" & LCase$(Right$("0000" & Hex$(code), 4))
        End Select
    Next position
    JsonQuote = result & """"
End Function

Private Function Dec(ByVal value As Double) As String
    Dec = format$(value, "0")
End Function

Private Function Sha256(ByRef data() As Byte) As Byte()
    Dim algorithm As LongPtr, result As Long, identifier As String, digest(0 To 31) As Byte
    identifier = "SHA256"
    If BCryptOpenAlgorithmProvider(algorithm, StrPtr(identifier), 0, 0) <> 0 Then Fail "Could not initialize SHA-256."
    result = BCryptHash(algorithm, 0, 0, data(0), UBound(data) + 1, digest(0), 32)
    BCryptCloseAlgorithmProvider algorithm, 0
    If result <> 0 Then Fail "SHA-256 calculation failed."
    Sha256 = digest
End Function

Private Sub PutText(ByRef data() As Byte, ByVal offset As Long, ByVal text As String)
    Dim position As Long
    For position = 1 To Len(text)
        data(offset + position - 1) = AscW(Mid$(text, position, 1))
    Next position
End Sub

Private Sub PutBytes(ByRef data() As Byte, ByVal offset As Long, ByRef bytes() As Byte)
    Dim item As Long
    For item = 0 To UBound(bytes)
        data(offset + item) = bytes(item)
    Next item
End Sub

Private Sub PutU32(ByRef data() As Byte, ByVal offset As Long, ByVal value As Double)
    Dim index As Long, remaining As Double
    For index = 0 To 3
        remaining = Fix(value / 256#)
        data(offset + index) = CByte(value - 256# * remaining)
        value = remaining
    Next index
End Sub

Private Function BlockCrc(ByRef data() As Byte) As Double
    Dim crc As Long, nextBit As Long, index As Long, bit As Long
    ' CRC-32/ISO-HDLC over all bytes after the stored CRC, including the zero padding.
    crc = -1
    For index = 4 To UBound(data)
        crc = crc Xor CLng(data(index))
        For bit = 1 To 8
            nextBit = (crc And &H7FFFFFFE) \ 2
            If crc < 0 Then nextBit = nextBit Or &H40000000
            If (crc And 1) <> 0 Then nextBit = nextBit Xor &HEDB88320
            crc = nextBit
        Next bit
    Next index
    crc = Not crc
    BlockCrc = CDbl(crc)
    If crc < 0 Then BlockCrc = BlockCrc + 4294967296#
End Function

Private Function HexByte(ByVal value As Long) As String
    HexByte = Right$("0" & Hex$(value And &HFF&), 2)
End Function

Private Function ByteString(ByRef values() As Byte, Optional ByVal cStyle As Boolean = False) As String
    Dim index As Long, result As String
    For index = 0 To UBound(values)
        If cStyle Then
            If index > 0 Then result = result & ", "
            result = result & "0x" & HexByte(CLng(values(index))) & "U"
        Else
            result = result & LCase$(HexByte(CLng(values(index))))
        End If
    Next index
    ByteString = result
End Function

Private Function BlockHex(ByVal baseAddress As Double, ByRef data() As Byte) As String
    Dim result As String, offset As Long, index As Long, address As Long, checksum As Long
    Dim segment As Long, previousSegment As Long, absoluteAddress As Double
    If baseAddress < 0 Or baseAddress + UBound(data) >= 4294967296# Then Fail "Invalid HEX address."
    If baseAddress / 16# <> Fix(baseAddress / 16#) Then Fail "Unaligned FDS address."
    If (UBound(data) + 1) Mod 16 <> 0 Then Fail "Invalid HEX block length."
    previousSegment = -1
    For offset = 0 To UBound(data) Step 16
        absoluteAddress = baseAddress + offset
        segment = CLng(Fix(absoluteAddress / 65536#))
        address = CLng(absoluteAddress - segment * 65536#)
        If segment <> previousSegment Then
            result = result & ":02000004" & HexByte(segment \ 256) & HexByte(segment) _
                & HexByte(-(6 + segment \ 256 + (segment And &HFF&))) & vbLf
            previousSegment = segment
        End If
        checksum = 16 + address \ 256 + (address And &HFF&)
        result = result & ":10" & Right$("0000" & Hex$(address), 4) & "00"
        For index = offset To offset + 15
            result = result & HexByte(CLng(data(index)))
            checksum = checksum + data(index)
        Next index
        result = result & HexByte(-checksum) & vbLf
    Next offset
    BlockHex = result
End Function

Private Sub SaveHex(ByVal files As Object, ByVal destination As String, ByVal content As String)
    Dim temporary As String, handle As Integer, opened As Boolean
    Dim bytes() As Byte, errorText As String
    On Error GoTo Failed
    temporary = files.BuildPath(files.GetParentFolderName(destination), files.GetTempName())
    bytes = StrConv(content, vbFromUnicode)
    handle = FreeFile
    Open temporary For Binary Access Write As #handle
    opened = True
    Put #handle, , bytes
    Close #handle
    opened = False
    ' Write in the destination directory and replace only after a complete export.
    If MoveFileExW(StrPtr(temporary), StrPtr(destination), 9) = 0 Then Fail "Could not write " & destination & "."
    Exit Sub
Failed:
    errorText = Err.Description
    If opened Then Close #handle
    If files.FileExists(temporary) Then files.DeleteFile temporary, True
    Fail errorText
End Sub

Private Function JoinLines(ByVal lines As Collection) As String
    Dim line As Variant, result As String
    For Each line In lines
        result = result & line & vbCrLf
    Next line
    JoinLines = result
End Function

Private Sub Fail(ByVal message As String)
    Err.Raise vbObjectError + 517, "DatasetGenerator", message
End Sub

' Product is the project directory name, never the name of the workbook.
Private Function ProjectName() As String
    Dim files As Object, pattern As Object
    Set files = CreateObject("Scripting.FileSystemObject")
    ProjectName = files.GetFileName(ProjectRoot(files))
    Set pattern = CreateObject("VBScript.RegExp")
    pattern.pattern = "^[A-Za-z0-9_-]+$"
    If Not pattern.Test(ProjectName) Then Fail "Invalid project directory name."
End Function

' The native MATCH MAP, not a folder-name guess, identifies the hardware package.
Private Function ReadNativeMap(ByRef detectedTarget As String) As String
    Dim files As Object, root As String, folder As Object, item As Object
    Dim inputFile As Object, mapText As String, pattern As Object
    Dim matches As Object, hit As Object, target As String, candidate As String
    Dim mapPackage As String, package As String, count As Long
    Set files = CreateObject("Scripting.FileSystemObject")
    root = ProjectRoot(files) & "\C0_C\_debug\cen_hw"
    If Not files.FolderExists(root) Then Fail "No hardware build directory: " & root
    Set pattern = CreateObject("VBScript.RegExp")
    pattern.pattern = "cenTtc2xxx[/\\]Hw[/\\](V_[0-9]+_[0-9]+)[/\\](ttc[0-9]+)[/\\]dist[/\\]"
    pattern.IgnoreCase = True
    pattern.Global = True
    For Each folder In files.GetFolder(root).SubFolders
        For Each item In folder.files
            If LCase$(files.GetExtensionName(item.name)) = "map" Then
                Set inputFile = files.OpenTextFile(item.Path, 1, False, 0)
                mapText = inputFile.ReadAll
                inputFile.Close
                Set matches = pattern.Execute(mapText)
                If matches.count = 0 Then Fail "No MATCH hardware package in " & item.Path
                mapPackage = ""
                For Each hit In matches
                    candidate = UCase$(hit.SubMatches(1))
                    ' Accept the TTC target identified by the actual MATCH hardware package.
                    ' FDS and task checks below reject invalid or ambiguous layouts.
                    package = UCase$(hit.SubMatches(0)) & "/" & candidate
                    If Len(mapPackage) <> 0 And mapPackage <> package Then Fail "Ambiguous MATCH hardware package: " & item.Path
                    mapPackage = package
                    If Len(target) <> 0 And target <> candidate Then Fail "Several hardware targets found. Keep only the selected build."
                    target = candidate
                Next hit
                If StrComp(files.GetBaseName(item.name), target, vbTextCompare) <> 0 Or StrComp(folder.name, target, vbTextCompare) <> 0 Then
                    Fail "MAP path and detected ECU type differ: " & item.Path
                End If
                count = count + 1
            End If
        Next item
    Next folder
    If count <> 1 Then Fail "Exactly one native hardware MAP is required."
    detectedTarget = target
    ReadNativeMap = mapText
End Function

Private Function EcuType() As String
    Dim target As String, mapText As String
    mapText = ReadNativeMap(target)
    EcuType = target
End Function

' Refresh the protected identification cells without changing the editable revision.
Public Sub RefreshDatasetIdentification(Optional ByVal strict As Boolean = False)
    Dim sheet As Worksheet, reason As String, product As String
    Dim apps(0 To 1) As CalibrationApp, files As Object, target As String
    On Error GoTo Failed
    Set sheet = ThisWorkbook.Worksheets("Identification")
    If sheet.ProtectContents Then
        sheet.Protect DrawingObjects:=True, Contents:=True, Scenarios:=True, UserInterfaceOnly:=True, AllowFiltering:=True
    End If
    product = ProjectName()
    If CellText(sheet.Range("B2")) <> product Then
        sheet.Range("B5:B6").ClearContents
    End If
    sheet.Range("B2").Value2 = product
    sheet.Range("B8:B12").ClearContents
    Set files = CreateObject("Scripting.FileSystemObject")
    sheet.Range("B8").Value2 = EcuType()
    DiscoverDatasetLayout files, apps
    sheet.Range("B9").Value2 = "CPU" & apps(0).cpu
    sheet.Range("B10").Value2 = "FDS" & apps(0).cpu & " @ 0x" & HexAddress(apps(0).fdsAddress)
    sheet.Range("B11").Value2 = "CPU" & apps(1).cpu
    sheet.Range("B12").Value2 = "FDS" & apps(1).cpu & " @ 0x" & HexAddress(apps(1).fdsAddress)
    Exit Sub
Failed:
    reason = Err.Description
    If Not sheet Is Nothing Then
        On Error Resume Next
        If Len(CStr(sheet.Range("B8").Value2)) = 0 Then sheet.Range("B8").Value2 = "NOT DETECTED"
        sheet.Range("B9:B12").Value2 = "NOT DETECTED"
        On Error GoTo 0
    End If
    If strict Then Fail reason
End Sub


' Read all CPU lists, including empty lists. CPU ownership comes from MATCH, not sheet order.
Private Function ReadTaskPlacement(ByVal files As Object) As Object
    Dim inputFile As Object, taskText As String, raw As Variant, line As String
    Dim decl As Object, header As Object, footer As Object, task As Object
    Dim declared As Object, cores As Object, tasks As Object, hit As Object, key As Variant
    Dim activeCpu As Long, declaredCount As Long, actualCount As Long, cpu As Long, appName As String
    Set decl = CreateObject("VBScript.RegExp")
    Set header = CreateObject("VBScript.RegExp")
    Set footer = CreateObject("VBScript.RegExp")
    Set task = CreateObject("VBScript.RegExp")
    decl.pattern = "^APPCFG_TEMPLATE_EXTERNAL_DECLARATION[ \t]*\([ \t]*([A-Za-z_][A-Za-z0-9_]*)[ \t]*\)$"
    header.pattern = "^APPCFG_TEMPLATE_LIST_HEADER[ \t]*\([ \t]*([0-9]+)[ \t]*,[ \t]*([0-9]+)[ \t]*\)$"
    footer.pattern = "^APPCFG_TEMPLATE_LIST_FOOTER[ \t]*\([ \t]*([0-9]+)[ \t]*\)$"
    task.pattern = "^APPCFG_TEMPLATE_TASKCONFIG[ \t]*\([ \t]*([A-Za-z_][A-Za-z0-9_]*)[ \t]*,[ \t]*([0-9]+)[ \t]*,[ \t]*[A-Za-z_][A-Za-z0-9_]*[ \t]*\)[ \t]*,?$"
    Set declared = CreateObject("Scripting.Dictionary")
    Set cores = CreateObject("Scripting.Dictionary")
    Set tasks = CreateObject("Scripting.Dictionary")
    Set inputFile = files.OpenTextFile(ProjectRoot(files) & "\C0_C\src\system\AUTO_TASKS\AppTaskCfg.c", 1, False, 0)
    taskText = inputFile.ReadAll
    inputFile.Close
    activeCpu = -1
    For Each raw In Split(Replace(taskText, vbCr, ""), vbLf)
        line = Trim$(Replace(CStr(raw), vbTab, " "))
        If decl.Test(line) Then
            Set hit = decl.Execute(line)(0)
            appName = hit.SubMatches(0)
            If declared.Exists(appName) Then Fail "Duplicate task declaration: " & appName
            declared.Add appName, True
        ElseIf header.Test(line) Then
            If activeCpu <> -1 Then Fail "Unclosed MATCH CPU task list."
            Set hit = header.Execute(line)(0)
            activeCpu = CLng(hit.SubMatches(0))
            declaredCount = CLng(hit.SubMatches(1))
            If cores.Exists(CStr(activeCpu)) Then Fail "Duplicate MATCH CPU task list."
            cores.Add CStr(activeCpu), True
            actualCount = 0
        ElseIf task.Test(line) Then
            Set hit = task.Execute(line)(0)
            appName = hit.SubMatches(0)
            cpu = CLng(hit.SubMatches(1))
            If activeCpu < 0 Or cpu <> activeCpu Then Fail "Task CPU and list CPU differ: " & appName
            If tasks.Exists(appName) Then Fail "Duplicate application task: " & appName
            tasks.Add appName, cpu
            actualCount = actualCount + 1
        ElseIf footer.Test(line) Then
            Set hit = footer.Execute(line)(0)
            If activeCpu < 0 Or CLng(hit.SubMatches(0)) <> activeCpu Or actualCount <> declaredCount Then
                Fail "Invalid MATCH task list footer or task count."
            End If
            activeCpu = -1
        ElseIf Left$(line, 16) = "APPCFG_TEMPLATE_" Then
            Fail "Unsupported MATCH task configuration: " & line
        End If
    Next raw
    If activeCpu <> -1 Then Fail "Incomplete MATCH task list."
    If tasks.count <> 2 Or declared.count <> tasks.count Then Fail "This workbook requires exactly App01 and App02."
    If Not tasks.Exists("App01") Or Not tasks.Exists("App02") Then Fail "App01/App02 task missing."
    For Each key In tasks.keys
        If Not declared.Exists(key) Then Fail "Missing MATCH task declaration: " & key
    Next key
    If tasks("App01") = tasks("App02") Then Fail "Applications share a CPU/FDS slot; independent datasets are not defined."
    Set ReadTaskPlacement = tasks
End Function

' Parse unsigned 32-bit addresses without VBA signed-Long overflow.
Private Function HexUnsigned(ByVal value As String) As Double
    Dim index As Long, digit As Long, number As Double
    If LCase$(Left$(value, 2)) <> "0x" Or Len(value) <= 2 Then Fail "Invalid MAP hex number."
    For index = 3 To Len(value)
        digit = InStr(1, "0123456789ABCDEF", UCase$(Mid$(value, index, 1)), vbBinaryCompare) - 1
        If digit < 0 Then Fail "Invalid MAP hex digit."
        number = number * 16# + digit
        If number > 4294967295# Then Fail "MAP address outside 32-bit range."
    Next index
    HexUnsigned = number
End Function

Private Function HexAddress(ByVal value As Double) As String
    Dim high As Long, low As Long
    If value < 0 Or value > 4294967295# Or value <> Fix(value) Then Fail "Invalid 32-bit address."
    high = CLng(Fix(value / 65536#))
    low = CLng(value - high * 65536#)
    HexAddress = Right$("0000" & Hex$(high), 4) & Right$("0000" & Hex$(low), 4)
End Function

' Use only the native MAP Memory Configuration table, not text or symbols elsewhere.
Private Function ReadFlashRegions(ByVal mapText As String) As Object
    Const UnusedAppLength As String = "0xffffffffffff8000"
    Dim pending As Object, key As Variant, bankName As String, bank As Variant
    Dim regions As Object, pattern As Object, hit As Object, raw As Variant
    Dim line As String, inside As Boolean, tableCount As Long, closedCount As Long
    Dim name As String, first As Double, size As Double
    Set regions = CreateObject("Scripting.Dictionary")
    Set pending = CreateObject("Scripting.Dictionary")
    Set pattern = CreateObject("VBScript.RegExp")
    pattern.pattern = "^(pflash[0-9]+|pflash_[A-Za-z0-9_]+)[ \t]+(0x[0-9A-Fa-f]+)[ \t]+(0x[0-9A-Fa-f]+)[ \t]+(0x[0-9A-Fa-f]+)[ \t]+(0x[0-9A-Fa-f]+)([ \t]+.*)?$"
    pattern.IgnoreCase = True
    For Each raw In Split(Replace(mapText, vbCr, ""), vbLf)
        line = Trim$(CStr(raw))
        If line = "Memory Configuration" Then
            If inside Then Fail "Ambiguous MAP memory table."
            tableCount = tableCount + 1
            inside = True
        ElseIf line = "List of aliases" Then
            If inside Then
                closedCount = closedCount + 1
                inside = False
            End If
        ElseIf inside And LCase$(Left$(line, 6)) = "pflash" Then
            If Not pattern.Test(line) Then Fail "Invalid PFLASH MAP row: " & line
            Set hit = pattern.Execute(line)(0)
            name = LCase$(hit.SubMatches(0))
            If regions.Exists(name) Or pending.Exists(name) Then Fail "Duplicate MAP region: " & name
            first = HexUnsigned(hit.SubMatches(1))
            ' MATCH subtracts FDS and taskcfg (2 x 0x4000) even for an empty bank.
            ' Defer only an unused application row. Never truncate a 64-bit length.
            If (name Like "pflash_app[1-9]") And LCase$(hit.SubMatches(2)) = UnusedAppLength Then
                If HexUnsigned(hit.SubMatches(3)) <> 0# Or LCase$(hit.SubMatches(4)) <> UnusedAppLength Then
                    Fail "Inconsistent unused MAP region: " & name
                End If
                pending.Add name, first
            Else
                size = HexUnsigned(hit.SubMatches(2))
                If first + size > 4294967296# Then Fail "MAP region overflows address space: " & name
                regions.Add name, Array(first, first + size)
            End If
        End If
    Next raw
    If inside Or tableCount <> 1 Or closedCount <> 1 Or regions.count = 0 Then Fail "Missing or ambiguous MAP memory table."
    ' Check the physical bank after collecting the entire table, in any row order.
    ' Omitted slots cannot satisfy the linked application checks in DiscoverDatasetLayout.
    For Each key In pending.Keys
        bankName = "pflash" & Mid$(CStr(key), Len("pflash_app") + 1)
        If Not regions.Exists(bankName) Then Fail "Missing MAP bank for " & key
        bank = regions(bankName)
        If bank(0) <> bank(1) Or bank(0) <> pending(key) Then
            Fail "Invalid MAP length for " & key & " in " & bankName
        End If
    Next key
    Set ReadFlashRegions = regions
End Function

Private Sub ValidateFdsRegion(ByVal regions As Object, ByVal regionName As String)
    Dim area As Variant, other As Variant, key As Variant, bankPattern As Object
    Dim banks As Long, size As Double
    If Not regions.Exists(regionName) Then Fail "Missing native FDS region: " & regionName
    area = regions(regionName)
    size = area(1) - area(0)
    If size < BlockSize Or area(0) / 16# <> Fix(area(0) / 16#) Then Fail "Invalid FDS size/alignment: " & regionName
    Set bankPattern = CreateObject("VBScript.RegExp")
    bankPattern.pattern = "^pflash[0-9]+$"
    For Each key In regions.keys
        other = regions(key)
        If bankPattern.Test(CStr(key)) Then
            If other(0) <= area(0) And area(1) <= other(1) Then banks = banks + 1
        ElseIf CStr(key) <> regionName And other(0) < other(1) Then
            If area(0) < other(1) And other(0) < area(1) Then Fail "FDS overlaps " & key & ": " & regionName
        End If
    Next key
    If banks <> 1 Then Fail "FDS is outside a unique PFLASH bank: " & regionName
End Sub

' The selected storage convention is one FDS per application flash slot.
' Require source task CPU and linked application placement to agree.
Private Sub DiscoverDatasetLayout(ByVal files As Object, ByRef apps() As CalibrationApp)
    Dim target As String, mapText As String, tasks As Object, regions As Object, placements As Object
    Dim pattern As Object, matches As Object, hit As Object, appName As String, cpu As Long
    Dim area As Variant, key As String, owner As Long, first As Double, last As Double
    mapText = ReadNativeMap(target)
    Set tasks = ReadTaskPlacement(files)
    Set regions = ReadFlashRegions(mapText)
    Set placements = CreateObject("Scripting.Dictionary")
    Set pattern = CreateObject("VBScript.RegExp")
    pattern.pattern = "^(0x[0-9A-Fa-f]+)[ \t]+(0x[0-9A-Fa-f]+)[ \t]+[0-9]+[ \t]+[A-Za-z][ \t]+[^ \t\r\n]+[ \t]+pflash_app([0-9]+)[ \t]+\.APPTASK_([A-Za-z_][A-Za-z0-9_]*)\.text[ \t]+[^\r\n]*[/\\]APP_([A-Za-z_][A-Za-z0-9_]*)\.lib[ \t\r]*$"
    pattern.Global = True
    pattern.MultiLine = True
    Set matches = pattern.Execute(mapText)
    For Each hit In matches
        cpu = CLng(hit.SubMatches(2))
        appName = hit.SubMatches(3)
        If appName <> hit.SubMatches(4) Then Fail "MAP section/library application mismatch."
        If Not tasks.Exists(appName) Then Fail "Linked application absent from task configuration: " & appName
        If cpu <> CLng(tasks(appName)) Then Fail "MAP and AppTaskCfg CPU differ: " & appName
        key = "pflash_app" & cpu
        If Not regions.Exists(key) Then Fail "Missing MAP application region: " & key
        area = regions(key)
        first = HexUnsigned(hit.SubMatches(0))
        last = HexUnsigned(hit.SubMatches(1))
        If first < area(0) Or last < first Or last >= area(1) Then Fail "Linked symbol outside application region: " & appName
        If Not placements.Exists(appName) Then placements.Add appName, cpu
    Next hit
    If placements.count <> tasks.count Then Fail "Missing linked application placement in MAP."
    For owner = 0 To 1
        appName = "App0" & (owner + 1)
        If Not placements.Exists(appName) Then Fail "Application not linked: " & appName
        cpu = CLng(tasks(appName))
        key = "pflash_fds" & cpu
        ValidateFdsRegion regions, key
        area = regions(key)
        apps(owner).name = appName
        apps(owner).cpu = cpu
        apps(owner).fdsAddress = area(0)
        apps(owner).fdsSize = area(1) - area(0)
    Next owner
End Sub



' Populate one contiguous, range-filtered list per parameter. The PDT and the
' generated MATCH header are already reconciled by LoadProject. No enum name
' or value is hardcoded; aliases are retained and invalid members omitted.
Public Sub RefreshUserEnums()
    RefreshEnums
End Sub

Public Sub RefreshEnums()
    Dim apps(0 To 1) As CalibrationApp, files As Object, owner As Long
    On Error GoTo Failed
    Set files = CreateObject("Scripting.FileSystemObject")
    LoadProject files, apps
    For owner = 0 To 1
        If Not CalibrationTableMatches(ThisWorkbook.Worksheets(apps(owner).name), apps(owner)) Then
            Fail "PDT layout changed. Use CreateDataset to migrate the calibration tables first."
        End If
    Next owner
    RefreshEnumValidation apps
    Exit Sub
Failed:
    MsgBox Err.Description, vbExclamation, "MATCH / User Enum refresh"
End Sub

Private Sub RefreshEnumValidation(ByRef apps() As CalibrationApp)
    Dim catalogue As Worksheet, target As Worksheet, owner As Long, item As Long
    Dim record As Object, allowed As Object, symbols As Object, member As Variant
    Dim numericChoices As Object, numericKey As String
    Dim first As Long, nextRow As Long, last As Long, word As Double, displayValue As Double
    Dim wasProtected As Boolean, catalogueProtected As Boolean, reason As String
    Dim validationFormula As String, data As Variant
    On Error Resume Next
    Set catalogue = ThisWorkbook.Worksheets("Enums")
    If catalogue Is Nothing Then Set catalogue = ThisWorkbook.Worksheets("UserEnums")
    On Error GoTo Failed
    If catalogue Is Nothing Then
        Set catalogue = ThisWorkbook.Worksheets.Add(After:=ThisWorkbook.Worksheets(ThisWorkbook.Worksheets.Count))
    End If
    If catalogue.name <> "Enums" Then catalogue.name = "Enums"
    catalogueProtected = catalogue.ProtectContents
    If catalogueProtected Then catalogue.Unprotect
    catalogue.Cells.ClearContents
    catalogue.Range("A1:E1").Value = Array("Application", "Parameter", "PDT type", "Choice", "Value")
    catalogue.Range("A1:E1").Font.Bold = True
    catalogue.Range("A1:E1").Interior.Color = RGB(31, 78, 120)
    catalogue.Range("A1:E1").Font.Color = RGB(255, 255, 255)
    catalogue.Columns("A").ColumnWidth = 15
    catalogue.Columns("B").ColumnWidth = 52
    catalogue.Columns("C:D").ColumnWidth = 26
    catalogue.Columns("E").ColumnWidth = 18
    catalogue.Columns("D").NumberFormat = "General"
    catalogue.Columns("E").NumberFormat = "0"
    nextRow = 2
    For owner = 0 To 1
        Set target = ThisWorkbook.Worksheets(apps(owner).name)
        wasProtected = target.ProtectContents
        If wasProtected Then target.Unprotect
        last = target.Cells(target.Rows.Count, 1).End(xlUp).Row
        For item = 1 To apps(owner).Rows.Count
            Set record = apps(owner).Rows(item)
            Set allowed = record("allowed")
            Set symbols = record("symbols")
            ' Remove only previously generated enum validation from this cell.
            ClearGeneratedEnumValidation target.Cells(item + 1, 2)
            If symbols.Count > 0 Then
                first = nextRow
                Set numericChoices = CreateObject("Scripting.Dictionary")
                For Each member In symbols.Keys
                    word = CDbl(symbols(member))
                    If InSlotRange(word, CDbl(record("minimum")), CDbl(record("maximum")), CStr(record("nativeType"))) _
                        And (allowed.Count = 0 Or allowed.Exists(word)) Then
                        If nextRow > catalogue.Rows.Count Then Fail "Enum catalogue exceeds Excel capacity."
                        displayValue = word
                        If Left$(CStr(record("nativeType")), 4) = "TINT" And word >= 2147483648# Then displayValue = word - 4294967296#
                        numericKey = Dec(displayValue)
                        If Not numericChoices.Exists(numericKey) Then numericChoices.Add numericKey, displayValue
                        ' Native unnamed values are already decimal keys; append them only once below.
                        If CStr(member) <> numericKey Then
                            data = Array(apps(owner).name, record("list") & "." & record("code"), record("dataType"), CStr(member), displayValue)
                            catalogue.Cells(nextRow, 1).Resize(1, 5).Value = data
                            nextRow = nextRow + 1
                        End If
                    End If
                Next member
                For Each member In numericChoices.Keys
                    If nextRow > catalogue.Rows.Count Then Fail "Enum catalogue exceeds Excel capacity."
                    displayValue = CDbl(numericChoices(member))
                    ' Store an actual numeric cell, not a string, so Excel accepts numeric input.
                    data = Array(apps(owner).name, record("list") & "." & record("code"), record("dataType"), displayValue, displayValue)
                    catalogue.Cells(nextRow, 1).Resize(1, 5).Value = data
                    nextRow = nextRow + 1
                Next member
                If nextRow = first Then Fail "No permitted value for " & record("code") & "."
                validationFormula = "=INDIRECT(""'Enums'!$D$" & first & ":$D$" & (nextRow - 1) & """)"
                With target.Cells(item + 1, 2).Validation
                    .Delete
                    .Add Type:=xlValidateList, AlertStyle:=xlValidAlertStop, Formula1:=validationFormula
                    .IgnoreBlank = False
                    .InCellDropdown = True
                    .ShowError = True
                    .ErrorTitle = "Invalid Enum"
                    .ErrorMessage = "Select a value permitted by MATCH and the PDT."
                End With
            End If
        Next item
        If wasProtected Then target.Protect DrawingObjects:=True, Contents:=True, Scenarios:=True, UserInterfaceOnly:=True, AllowFiltering:=True
        Set target = Nothing
        wasProtected = False
    Next owner
    catalogue.Protect DrawingObjects:=True, Contents:=True, Scenarios:=True, UserInterfaceOnly:=True, AllowFiltering:=True
    Exit Sub
Failed:
    reason = Err.Description
    On Error Resume Next
    If Not target Is Nothing Then
        If wasProtected Then target.Protect DrawingObjects:=True, Contents:=True, Scenarios:=True, UserInterfaceOnly:=True, AllowFiltering:=True
    End If
    If Not catalogue Is Nothing Then
        If catalogueProtected Then catalogue.Protect DrawingObjects:=True, Contents:=True, Scenarios:=True, UserInterfaceOnly:=True, AllowFiltering:=True
    End If
    On Error GoTo 0
    Fail reason
End Sub

Private Sub ClearGeneratedEnumValidation(ByVal cell As Range)
    Dim formula As String
    On Error Resume Next
    If cell.Validation.Type = xlValidateList Then formula = cell.Validation.Formula1
    On Error GoTo 0
    If InStr(1, formula, "UserEnums", vbTextCompare) > 0 Or InStr(1, formula, "'Enums'!", vbTextCompare) > 0 Then cell.Validation.Delete
End Sub
