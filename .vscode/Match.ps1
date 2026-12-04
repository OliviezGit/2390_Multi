<#
@file Match.ps1
@brief Commandes VS Code pour les Makefiles MATCH existants, env en lecture seule.
@author Projet BMS_MultiC
@version 0.3.1
@date 2026-11-22
@par Evolution
- 2026-11-22 : Clean supprime aussi le rapport PC-lint genere par VS Code.
- 2026-11-01 : Build/Clean separes; selection et analyses conservees, Make natif pour les taches.
- 2026-10-21 : Selection PC/HW et commandes de compilation MATCH.
#>
<#
.SYNOPSIS
    Selectionne le profil editeur ou execute une commande MATCH depuis la CLI.
.PARAMETER Action
    Build/Clean appellent Make ; Debug ouvre TRACE32 en HW ; les analyses sont deleguees.
.PARAMETER Mode
    Cible ponctuelle de la commande. Sans valeur, utilise match-selection.json.
.PARAMETER Configuration
    Profil ponctuel Debug ou Release, sans modifier la selection enregistree.
.PARAMETER SelectMode
    Enregistre PC ou HW et actualise IntelliSense, puis termine sans Build.
.PARAMETER SelectConfiguration
    Enregistre Debug ou Release ; peut etre combine avec SelectMode.
.PARAMETER Plan
    Affiche l'action prevue sans ecriture ni execution de Build/Clean/Debug.
.EXAMPLE
    powershell -NoProfile -ExecutionPolicy Bypass -File .vscode/Match.ps1 -SelectMode PC
#>
param(
    [ValidateSet('Build','Clean','Debug','Lint')][string]$Action = 'Build',
    [ValidateSet('PC','HW')][string]$Mode,
    [ValidateSet('Debug','Release')][string]$Configuration,
    [ValidateSet('PC','HW')][string]$SelectMode,
    [ValidateSet('Debug','Release')][string]$SelectConfiguration,
    [switch]$Plan
)
$ErrorActionPreference = 'Stop'
$repositoryRoot = Split-Path -Parent $PSScriptRoot
$firmwareRoot = Join-Path $repositoryRoot 'C0_C'
. (Join-Path $PSScriptRoot 'Match-Profile.ps1')
$selectionFile = Join-Path $PSScriptRoot 'match-selection.json'
$selection = Get-Content -LiteralPath $selectionFile -Raw | ConvertFrom-Json
# Une selection est une action autonome ; elle ne doit pas poursuivre vers Build par defaut.
if ($SelectMode -or $SelectConfiguration) {
    if ($SelectMode) { $selection.Mode = $SelectMode }
    if ($SelectConfiguration) { $selection.Configuration = $SelectConfiguration }
    if ($Plan) { Write-Output ('Selection prevue : ' + $selection.Mode + ' / ' + $selection.Configuration); exit 0 }
    # Enregistrer la selection seulement apres la reussite de la mise a jour de l'editeur.
    Update-MatchEditorProfile $firmwareRoot $selection.Mode $selection.Configuration
    $selection | ConvertTo-Json | Set-Content -LiteralPath $selectionFile -Encoding UTF8
    Write-Output ($selection.Mode + ' / ' + $selection.Configuration)
    exit 0
}
if (!$Mode) { $Mode = $selection.Mode }
if (!$Configuration) { $Configuration = $selection.Configuration }
if ($Mode -notin @('PC','HW') -or $Configuration -notin @('Debug','Release')) { throw 'Selection MATCH invalide.' }
if ($Action -eq 'Debug') {
    if ($Mode -ne 'HW') { throw 'Debug dans Match.ps1 ouvre TRACE32 en HW. En PC, utiliser F5 dans VS Code.' }
    if ($Plan) { Write-Output 'TRACE32 HW : ouverture uniquement, aucun flash ni connexion automatique.'; exit 0 }
    $debugger = @('C:/T32/bin/windows64/t32mtc.exe','C:/T32/bin/windows/t32mtc.exe') | Where-Object { Test-Path -LiteralPath $_ } | Select-Object -First 1
    if (!$debugger) { throw 'TRACE32 TriCore introuvable : installer/configurer TRACE32 avant Debug HW.' }
    # Ouverture uniquement : aucun script de flash ou de connexion automatique.
    Start-Process -FilePath $debugger -WorkingDirectory $firmwareRoot -WindowStyle Normal
    exit 0
}
if ($Action -eq 'Lint') {
    # Restituer le code natif de l'analyseur pour que VS Code affiche le bon statut.
    & (Join-Path $PSScriptRoot 'Analyze.ps1') -Mode $Mode -Configuration $Configuration -Plan:$Plan
    exit $LASTEXITCODE
}
$makeArgs = @(Get-MatchMakeArguments $Mode $Configuration)
# Les taches de tasks.json passent directement par Make ; ce chemin conserve la CLI.
$makeProgram = Join-Path $firmwareRoot 'env/_com/make.exe'
if ($Action -eq 'Clean') {
    $makeArgs += @('-f', '../.vscode/clean.mk')
    $makeTarget = 'vscode-clean'
} else {
    $makeTarget = 'all'
}
if ($Plan) {
    Write-Output ('cwd: ' + $firmwareRoot)
    Write-Output ($makeProgram + ' ' + ($makeArgs -join ' ') + ' -j4 ' + $makeTarget)
    exit 0
}
# Ne pas laisser HyTerminat interrompre une session deja ouverte.
if (Get-Process -Name TTC2038 -ErrorAction SilentlyContinue) { throw 'Arreter la simulation/debug TTC2038 avant Build/Clean.' }
Push-Location -LiteralPath $firmwareRoot
try {
    # Compatibilite CLI : les taches VS Code appellent maintenant Make directement.
    & $makeProgram @makeArgs -j4 $makeTarget
    $result = $LASTEXITCODE
}
finally { Pop-Location }
exit $result
