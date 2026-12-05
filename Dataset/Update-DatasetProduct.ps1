# Windows desktop Excel. Close workbook; enable VBA project access manually.
[CmdletBinding()]
param([string]$Workbook = "")
$ErrorActionPreference = 'Stop'
$root = Split-Path $PSScriptRoot -Parent
$product = Split-Path $root -Leaf
if ($product -notmatch '^[A-Za-z0-9_-]+$') { throw 'Unsupported project directory name.' }
if (-not $Workbook) { $Workbook = Join-Path $PSScriptRoot "Calibration.$product.xlsm" }
$path = (Resolve-Path -LiteralPath $Workbook).Path
if ((Split-Path (Split-Path $path -Parent) -Parent) -ne $root) { throw 'Workbook must be in project Dataset directory.' }
$nl = [Environment]::NewLine
$excel = $null
$book = $null
try {
    $excel = New-Object -ComObject Excel.Application
    $excel.Visible = $false
    $excel.DisplayAlerts = $false
    $excel.AutomationSecurity = 3
    $book = $excel.Workbooks.Open($path, 0, $false)
    if ($book.ReadOnly) { throw 'Workbook opened read-only.' }
    $module = $book.VBProject.VBComponents.Item('DatasetGenerator').CodeModule
    $source = $module.Lines(1, $module.CountOfLines)
    $helper = @'
Private Function ProjectName() As String
    Dim files As Object, check As Object
    Set files = CreateObject("Scripting.FileSystemObject")
    ProjectName = files.GetFileName(ProjectRoot(files))
    Set check = CreateObject("VBScript.RegExp")
    check.Pattern = "^[A-Za-z0-9_-]+$"
    If Not check.Test(ProjectName) Then Fail "Invalid project directory name."
End Function

Private Sub RefreshProduct()
    Dim sheet As Worksheet
    Set sheet = ThisWorkbook.Worksheets("Identification")
    If sheet.ProtectContents Then
        sheet.Protect DrawingObjects:=True, Contents:=True, Scenarios:=True, UserInterfaceOnly:=True, AllowFiltering:=True
    End If
    sheet.Range("B2").Value2 = ProjectName()
End Sub
'@
    if ($source -notmatch 'Private Function ProjectName\(') {
        $pairs = @(
            @{ Old = 'CellText(sheet.Range("B2")) <> "BMS_MultiC"'; New = 'CellText(sheet.Range("B2")) <> ProjectName()' },
            @{ Old = '""product"":""BMS_MultiC""}"'; New = '""product"":" & JsonQuote(ProjectName()) & "}"' },
            @{ Old = 'destination = output & "\DST.BMS_MultiC.hex"'; New = 'destination = output & "\DST." & ProjectName() & ".hex"' },
            @{ Old = 'Set identification = ThisWorkbook.Worksheets("Identification")'; New = ('Set identification = ThisWorkbook.Worksheets("Identification")' + $nl + '    RefreshProduct') }
        )
        foreach ($pair in $pairs) {
            if ([regex]::Matches($source, [regex]::Escape($pair.Old)).Count -ne 1) {
                throw "Unexpected VBA source: $($pair.Old). No change saved."
            }
            $source = $source.Replace($pair.Old, $pair.New)
        }
        $source = $source.Replace('vbInformation, "BMS_MultiC"', 'vbInformation, ProjectName()').Replace('vbExclamation, "BMS_MultiC"', 'vbExclamation, ProjectName()')
        $source = $source.TrimEnd() + $nl + $nl + $helper + $nl
        $module.DeleteLines(1, $module.CountOfLines)
        $module.AddFromString($source)
    }
    $actual = $module.Lines(1, $module.CountOfLines)
    foreach ($required in @('Private Function ProjectName()', 'Private Sub RefreshProduct()', 'JsonQuote(ProjectName())', 'destination = output & "\DST." & ProjectName() & ".hex"', 'CellText(sheet.Range("B2")) <> ProjectName()')) {
        if (-not $actual.Contains($required)) { throw "Migration verification failed: $required" }
    }
    $sheet = $book.Worksheets.Item('Identification')
    $protected = $sheet.ProtectContents
    if ($protected) { $sheet.Unprotect() }
    $sheet.Range('B2').Value2 = $product
    $sheet.Range('B2').Locked = $true
    if ($protected) { $sheet.Protect('', $true, $true, $true, $true) }
    if ($sheet.Range('B2').Value2 -ne $product) { throw 'Product update failed.' }
    $book.Save()
    Write-Output "Product migration saved: $product ($path)"
    Write-Warning 'Compile VBA and regenerate application mapping before deploying a dataset with a changed product signature.'
}
finally {
    if ($null -ne $book) { $book.Close($false) }
    if ($null -ne $excel) { $excel.Quit() }
}
