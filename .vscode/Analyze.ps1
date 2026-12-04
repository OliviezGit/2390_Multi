<#
.SYNOPSIS
    Lance PC-lint avec la commande native des Makefiles MATCH.
.DESCRIPTION
    Reutilise lint_app et lint_core des Makefiles MATCH MultiC.
    Aucun profil de regles ni modele de compilateur supplementaire n'est ajoute.
    La cible vscode-lint ne compile pas et ne regenere pas les interfaces PDT.
.PARAMETER Mode
    PC ou HW : selection du Makefile fournisseur.
.PARAMETER Configuration
    Debug ou Release : profil de la commande MATCH. Par defaut, suit la selection.
.PARAMETER Scope
    All : perimetre natif MATCH MultiC, conserve pour compatibilite CLI.
.PARAMETER Plan
    Affiche la commande native avec Make -n, sans analyse ni rapport.
#>
param(
    [ValidateSet('PC','HW')][string]$Mode,
    [ValidateSet('Debug','Release')][string]$Configuration,
    [ValidateSet('All')][string]$Scope = 'All',
    [switch]$Plan
)

# Resumer les diagnostics ; garder la sortie complete dans le terminal.
function Format-MatchLintReport {
    param([string]$ProjectName, [string]$Mode, [string]$Configuration,
          [string[]]$Lines, [int]$ExitCode, [DateTime]$StartedUtc)
    $steps = [Collections.Generic.List[string]]::new()
    $details = [Collections.Generic.List[string]]::new()
    $counts = @{ Error = 0; Warning = 0; Info = 0 }
    $step = 'Messages generaux'
    $lastDetailStep = ''
    foreach ($line in $Lines) {
        if ($line -match '^Run lint/hyparser for App (.+)$') {
            $step = $Matches[1].Trim()
            if (!$steps.Contains($step)) { $steps.Add($step) }
        } elseif ($line -match '^Run lint for system files') {
            $step = 'systeme'
            if (!$steps.Contains($step)) { $steps.Add($step) }
        } elseif ($line -notmatch '^PC-lint for C/C\+\+' -and ![string]::IsNullOrWhiteSpace($line)) {
            if ($line -match '\s(Error|Warning|Info|Note)\s+\d+:') {
                $severity = if ($Matches[1] -eq 'Note') { 'Info' } else { $Matches[1] }
                $counts[$severity]++
            }
            if ($step -ne $lastDetailStep) { $details.Add("[$step]"); $lastDetailStep = $step }
            $details.Add($line)
        }
    }
    $status = if ($ExitCode -ne 0) { "Echec de l'analyse (code Make $ExitCode)" }
        elseif ($counts.Error) { 'Erreurs signalees' }
        elseif ($counts.Warning) { 'Avertissements signales' }
        elseif ($details.Count) { 'Analyse terminee - messages a consulter' }
        elseif (!$steps.Count) { "Aucune sortie d'analyse recue" }
        else { 'Analyse terminee, aucun diagnostic signale' }
    $paris = [TimeZoneInfo]::ConvertTimeBySystemTimeZoneId($StartedUtc, 'Romance Standard Time')
    $scope = if ($steps.Count) { $steps -join ', ' } else { 'aucune etape confirmee' }
    $summary = @(
        "Analyse PC-lint MATCH - $ProjectName",
        "Resultat : $status",
        "Profil : $Mode / $Configuration",
        "Etapes lancees : $scope",
        ('Date : ' + $paris.ToString('dd/MM/yyyy HH:mm:ss') + ' (Paris)')
    )
    if ($counts.Error + $counts.Warning + $counts.Info) {
        $summary += "Diagnostics : $($counts.Error) erreur(s), $($counts.Warning) avertissement(s), $($counts.Info) information(s)"
    }
    if ($details.Count) { $summary += @('', 'Messages :') + $details.ToArray() }
    return ($summary -join [Environment]::NewLine)
}

$ErrorActionPreference = 'Stop'
if (!$Mode -or !$Configuration) {
    $selectionPath = Join-Path $PSScriptRoot 'match-selection.json'
    if (!(Test-Path -LiteralPath $selectionPath -PathType Leaf)) {
        throw "Selection MATCH absente : $selectionPath"
    }
    $selection = Get-Content -LiteralPath $selectionPath -Raw | ConvertFrom-Json
    if (!$Mode) { $Mode = $selection.Mode }
    if (!$Configuration) { $Configuration = $selection.Configuration }
}
if ($Mode -notin @('PC','HW') -or $Configuration -notin @('Debug','Release')) {
    throw 'Selection MATCH invalide.'
}

. (Join-Path $PSScriptRoot 'Match-Profile.ps1')
$firmwareRoot = Join-Path (Split-Path $PSScriptRoot -Parent) 'C0_C'
$makeProgram = Join-Path $firmwareRoot 'env/_com/make.exe'
# Activer le parcours PC-lint standard de MATCH pour cette commande seulement.
# Les chemins, regles, includes et sources restent ceux du Makefile fournisseur.
$makeArguments = @(Get-MatchMakeArguments $Mode $Configuration) + @(
    'LINT_CHECK=YES',
    '-f', '../.vscode/analysis.mk', 'vscode-lint'
)
Push-Location -LiteralPath $firmwareRoot
try {
    if ($Plan) {
        Write-Output "Profil $Mode / $Configuration : PC-lint MATCH"
        & $makeProgram @makeArguments -n
        exit $LASTEXITCODE
    }

    $reportRoot = Join-Path $firmwareRoot '_debug/analysis'
    New-Item -ItemType Directory -Path $reportRoot -Force | Out-Null
    $reportPath = Join-Path $reportRoot 'PC-lint.txt'
    $startedUtc = [DateTime]::UtcNow
    $projectName = Split-Path (Split-Path $firmwareRoot -Parent) -Leaf
    "Analyse PC-lint MATCH - $projectName`r`nAnalyse en cours : $Mode / $Configuration" |
        Set-Content -LiteralPath $reportPath -Encoding UTF8
    $lines = [Collections.Generic.List[string]]::new()
    Write-Output "Analyse MATCH : $Mode / $Configuration"
    # La sortie complete reste dans le terminal, y compris stderr natif PowerShell 5.
    $ErrorActionPreference = 'Continue'
    & $makeProgram @makeArguments 2>&1 | ForEach-Object {
        $line = $_.ToString()
        $lines.Add($line)
        Write-Output $line
    }
    $result = $LASTEXITCODE
    $ErrorActionPreference = 'Stop'
    Format-MatchLintReport -ProjectName $projectName -Mode $Mode -Configuration $Configuration `
        -Lines $lines.ToArray() -ExitCode $result -StartedUtc $startedUtc |
        Set-Content -LiteralPath $reportPath -Encoding UTF8
    Write-Output "Rapport : $reportPath (code $result)"
    exit $result
} finally {
    Pop-Location
}
