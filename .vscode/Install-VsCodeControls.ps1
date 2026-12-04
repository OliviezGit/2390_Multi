<#
@file Install-VsCodeControls.ps1
@brief Creation du package VSIX prive et installation de Match_ttc_2xxxx dans VS Code.
@author oba Arquus
@version 0.5.0
@date 2026-10-18
@par Evolution
- 2026-10-18 : Installateur, sources et VSIX regroupes sous .vscode a la racine, hors firmware C0_C.
- 2026-10-18 : Generateur et pictogrammes de commit ChatGPT inclus dans TTC Controls 0.8.0 a la demande utilisateur.
- 2026-10-18 : Amorcage des anciennes installations a l'ouverture avec EnsureCurrent, sans reinstalls ni retrogradation.
- 2026-10-16 : Module de mise a jour automatique inclus dans le VSIX local.
- 2026-10-16 : Nom affiche Match_ttc_2xxxx repris dans le bilan d'installation.
- 2026-10-13 : Creation des acces rapides VS Code et de leur package local.
- 2026-10-13 : En-tete harmonise et historique documente pour Doxygen.
- 2026-10-14 : Attribution de l'auteur du projet a oba Arquus.
- 2026-10-15 : Metadonnees VSIX issues du manifeste TTC2xxx Controls et mise a jour locale.
- 2026-10-15 : Extension generique TTC-2XXX Controls dans match-ttc-2xxxx.
#>
<#
.SYNOPSIS
    Fabrique le VSIX local puis l'installe, sauf si BuildOnly est demande.
.PARAMETER BuildOnly
    Ecrit seulement le paquet sous .vscode/.cache/packages, sans toucher aux extensions installees.
.PARAMETER EnsureCurrent
    Evite la reinstallation et la retrogradation si la version installee est deja suffisante.
.PARAMETER CodeCli
    Chemin de code.cmd ; sinon utilise le lanceur VS Code disponible dans le PATH.
#>
param(
    [switch]$BuildOnly,
    [switch]$EnsureCurrent,
    [string]$CodeCli
)
$ErrorActionPreference = 'Stop'
$repositoryRoot = (Resolve-Path -LiteralPath (Join-Path $PSScriptRoot '..')).Path
$extensionRoot = Join-Path $PSScriptRoot 'match-ttc-2xxxx'
$extensionPackage = Get-Content -LiteralPath (Join-Path $extensionRoot 'package.json') -Raw | ConvertFrom-Json
if($BuildOnly -and $EnsureCurrent) { throw 'BuildOnly and EnsureCurrent are mutually exclusive.' }
function Remove-LegacyControls {
    <#
    .SYNOPSIS
        Retire les deux anciens identifiants de controles pour eviter les boutons en double.
    .DESCRIPTION
        Appele apres verification ou installation du paquet courant ; utilise CodeCli.
    #>
    $installedExtensions = @(& $CodeCli --list-extensions)
    if($LASTEXITCODE -ne 0) { throw 'Unable to verify installed extensions.' }
    foreach($legacyId in @('bms-local.bms-controls', 'ttc-local.ttc-2xxx-controls')) {
        if($installedExtensions -contains $legacyId) {
            & $CodeCli --uninstall-extension $legacyId
            if($LASTEXITCODE -ne 0) { throw ('Removal of the legacy extension failed: ' + $legacyId) }
        }
    }
}
if($EnsureCurrent) {
    if(!$CodeCli) { $CodeCli = (Get-Command code.cmd -ErrorAction Stop).Source }
    $extensionId = $extensionPackage.publisher + '.' + $extensionPackage.name
    $installedVersions = @(& $CodeCli --list-extensions --show-versions)
    if($LASTEXITCODE -ne 0) { throw 'Unable to check installed extension versions.' }
    foreach($installedVersion in $installedVersions) {
        if($installedVersion -match ('^' + [regex]::Escape($extensionId) + '@(\d+\.\d+\.\d+)$')) {
            if([version]$Matches[1] -ge [version]$extensionPackage.version) {
                Remove-LegacyControls
                Write-Output ($extensionId + ' already current (' + $Matches[1] + ').')
                return
            }
        }
    }
}
$packageRoot = Join-Path $PSScriptRoot '.cache/packages'
New-Item -ItemType Directory -Path $packageRoot -Force | Out-Null
$vsixPath = Join-Path $packageRoot ($extensionPackage.name + '-' + $extensionPackage.version + '.vsix')
$manifest = @'
<?xml version="1.0" encoding="utf-8"?>
<PackageManifest Version="2.0.0" xmlns="http://schemas.microsoft.com/developer/vsx-schema/2011">
  <Metadata>
    <Identity Language="en-US" Id="__ID__" Version="__VERSION__" Publisher="__PUBLISHER__" />
    <DisplayName>__DISPLAY_NAME__</DisplayName>
    <Description xml:space="preserve">__DESCRIPTION__</Description>
    <Tags>build,pc,ttc2xxx</Tags>
    <Categories>Other</Categories>
    <Properties><Property Id="Microsoft.VisualStudio.Code.Engine" Value="__ENGINE__" /></Properties>
  </Metadata>
  <Installation><InstallationTarget Id="Microsoft.VisualStudio.Code" /></Installation>
  <Dependencies />
  <Assets>
    <Asset Type="Microsoft.VisualStudio.Code.Manifest" Path="extension/package.json" Addressable="true" />
    <Asset Type="Microsoft.VisualStudio.Services.Content.Details" Path="extension/README.md" />
  </Assets>
</PackageManifest>
'@
$manifest = $manifest.Replace('__VERSION__', [Security.SecurityElement]::Escape($extensionPackage.version))
$manifest = $manifest.Replace('__ID__', [Security.SecurityElement]::Escape($extensionPackage.name))
$manifest = $manifest.Replace('__PUBLISHER__', [Security.SecurityElement]::Escape($extensionPackage.publisher))
$manifest = $manifest.Replace('__DISPLAY_NAME__', [Security.SecurityElement]::Escape($extensionPackage.displayName))
$manifest = $manifest.Replace('__DESCRIPTION__', [Security.SecurityElement]::Escape($extensionPackage.description))
$manifest = $manifest.Replace('__ENGINE__', [Security.SecurityElement]::Escape($extensionPackage.engines.vscode))
$contentTypes = @'
<?xml version="1.0" encoding="utf-8"?>
<Types xmlns="http://schemas.openxmlformats.org/package/2006/content-types">
  <Default Extension="json" ContentType="application/json" />
  <Default Extension="js" ContentType="application/javascript" />
  <Default Extension="md" ContentType="text/markdown" />
  <Default Extension="svg" ContentType="image/svg+xml" />
  <Default Extension="vsixmanifest" ContentType="text/xml" />
</Types>
'@
# Un VSIX est une archive ZIP avec manifeste et types de contenu ; pas de dependance npm.
Add-Type -AssemblyName System.IO.Compression
Add-Type -AssemblyName System.IO.Compression.FileSystem
$zipStream = [IO.File]::Open($vsixPath, [IO.FileMode]::Create)
$zipArchive = [IO.Compression.ZipArchive]::new($zipStream, [IO.Compression.ZipArchiveMode]::Create)
try {
    # Liste explicite : ne jamais embarquer les tests, caches ou fichiers du firmware.
    foreach($packageFile in @('package.json','extension.js','auto-update.js','commit-message.js','README.md','resources/chatgpt-light.svg','resources/chatgpt-dark.svg')) {
        [IO.Compression.ZipFileExtensions]::CreateEntryFromFile($zipArchive, (Join-Path $extensionRoot $packageFile), ('extension/' + $packageFile)) | Out-Null
    }
    foreach($textEntry in @(@{ Name='extension.vsixmanifest'; Text=$manifest }, @{ Name='[Content_Types].xml'; Text=$contentTypes })) {
        $entry = $zipArchive.CreateEntry($textEntry.Name)
        $writer = [IO.StreamWriter]::new($entry.Open(), [Text.UTF8Encoding]::new($false))
        try { $writer.Write($textEntry.Text) } finally { $writer.Dispose() }
    }
} finally { $zipArchive.Dispose(); $zipStream.Dispose() }
Write-Output ('VSIX prepared: ' + $vsixPath)
if($BuildOnly) { return }
# L'installation cible le profil de la CLI VS Code choisie, puis demande un rechargement.
if(!$CodeCli) { $CodeCli = (Get-Command code.cmd -ErrorAction Stop).Source }
& $CodeCli --install-extension $vsixPath --force
if($LASTEXITCODE -ne 0) { throw 'VS Code extension installation failed.' }
Remove-LegacyControls
Write-Output ($extensionPackage.displayName + ' installed locally. Reload the VS Code window once to activate this update.')
