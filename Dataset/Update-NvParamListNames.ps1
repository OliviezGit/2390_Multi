# Run on Windows with desktop Excel installed. Workbook must be closed.
# Enable "Trust access to the VBA project object model" manually if required.
[CmdletBinding()]
param([string]$Workbook = "")
$ErrorActionPreference = 'Stop'
if (-not $Workbook) {
    $project = Split-Path (Split-Path $PSScriptRoot -Parent) -Leaf
    $Workbook = Join-Path $PSScriptRoot "Calibration.$project.xlsm"
}
$path = (Resolve-Path -LiteralPath $Workbook).Path
$old = 'pattern.pattern = "^" & baseName & "(_[1-9][0-9]*)?$"'
$new = 'pattern.pattern = "^" & baseName & "(_[A-Za-z0-9_]+)?$"'
$excel = $null
$book = $null
try {
    $excel = New-Object -ComObject Excel.Application
    $excel.Visible = $false
    $excel.DisplayAlerts = $false
    $excel.AutomationSecurity = 3 # Disable workbook macro execution while editing.
    $book = $excel.Workbooks.Open($path, 0, $false)
    if ($book.ReadOnly) { throw 'Workbook opened read-only.' }
    $module = $book.VBProject.VBComponents.Item('DatasetGenerator').CodeModule
    $start = $module.ProcStartLine('LoadApp', 0)
    $count = $module.ProcCountLines('LoadApp', 0)
    $source = $module.Lines($start, $count)
    $oldCount = [regex]::Matches($source, [regex]::Escape($old)).Count
    $newCount = [regex]::Matches($source, [regex]::Escape($new)).Count
    if ($oldCount -eq 0 -and $newCount -eq 1) {
        Write-Output 'Already patched.'
        return
    }
    if ($oldCount -ne 1 -or $newCount -ne 0) { throw 'Unexpected LoadApp source; no change saved.' }
    $lineNumber = 0
    for ($i = $start; $i -lt ($start + $count); $i++) {
        $line = $module.Lines($i, 1)
        if ($line.Contains($old)) {
            $module.ReplaceLine($i, $line.Replace($old, $new))
            $lineNumber = $i
            break
        }
    }
    if (-not $lineNumber -or -not $module.Lines($lineNumber, 1).Contains($new)) {
        throw 'Verification failed; no change saved.'
    }
    foreach ($base in @('NvParamGeneral_1','NvParamGeneral_2')) {
        $rx = New-Object -ComObject VBScript.RegExp
        $rx.Pattern = '^' + $base + '(_[A-Za-z0-9_]+)?$'
        $other = if ($base.EndsWith('1')) {'NvParamGeneral_2'} else {'NvParamGeneral_1'}
        foreach ($name in @($base, ($base + '_1'), ($base + '_aplifrt'), ($base + '_CAN_Config'))) {
            if (-not $rx.Test($name)) { throw "Expected accepted: $name" }
        }
        foreach ($name in @(($base + '2'), ($base + '_'), ($base + '_bad-name'), ($other + '_aplifrt'))) {
            if ($rx.Test($name)) { throw "Expected rejected: $name" }
        }
    }
    $book.Save()
    Write-Output "Patched and verified LoadApp naming rule: $path"
}
finally {
    if ($null -ne $book) { $book.Close($false) }
    if ($null -ne $excel) { $excel.Quit() }
}
