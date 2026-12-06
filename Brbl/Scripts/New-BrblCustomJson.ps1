<#
.SYNOPSIS
Cree un profil BRBL interactif a partir du modele fournisseur.
.DESCRIPTION
TemplatePath designe le modele JSON. Entree conserve les valeurs proposees.
OutputDir recoit un JSON contenant les DID et les neuf cles generees pour ce profil.
#>

param(
    [Parameter(Mandatory)][string]$TemplatePath,
    [Parameter(Mandatory)][string]$OutputDir
)

$ErrorActionPreference = 'Stop'

if (-not (Test-Path -LiteralPath $TemplatePath)) {
    Write-Error "Template introuvable: $TemplatePath"
    exit 1
}
$template = Get-Content -LiteralPath $TemplatePath -Raw | ConvertFrom-Json

function Read-UInt {
    param([string]$Label, [uint64]$Default, [uint64]$Max = [uint32]::MaxValue)
    while ($true) {
        $raw = Read-Host "$Label [$Default]"
        if ([string]::IsNullOrWhiteSpace($raw)) { return $Default }
        try {
            if ($raw -match '^0[xX][0-9a-fA-F]+$') {
                $value = [Convert]::ToUInt64($raw.Substring(2), 16)
            } elseif ($raw -match '^\d+$') {
                $value = [Convert]::ToUInt64($raw, 10)
            } else {
                throw 'format'
            }
            if ($value -gt $Max) {
                Write-Host "  Valeur trop grande (max $Max)." -ForegroundColor Yellow
                continue
            }
            return $value
        } catch {
            Write-Host "  Valeur invalide: $raw (decimal ou 0x... attendu)" -ForegroundColor Yellow
        }
    }
}

function Read-Bool {
    param([string]$Label, [bool]$Default)
    $defaultText = if ($Default) { 'O' } else { 'N' }
    while ($true) {
        $raw = Read-Host "$Label (O/N) [$defaultText]"
        if ([string]::IsNullOrWhiteSpace($raw)) { return $Default }
        switch -Regex ($raw.Trim()) {
            '^(o|oui|y|yes|1)$' { return $true }
            '^(n|non|no|0)$'    { return $false }
            default { Write-Host "  Reponse invalide: $raw" -ForegroundColor Yellow }
        }
    }
}

function Read-FileSafeString {
    param([string]$Label, [int]$MaxBytes = 0)
    while ($true) {
        $raw = Read-Host $Label
        if ([string]::IsNullOrWhiteSpace($raw)) {
            Write-Host '  La valeur ne peut pas etre vide.' -ForegroundColor Yellow
            continue
        }
        $raw = $raw.Trim()
        if ($raw.IndexOfAny([IO.Path]::GetInvalidFileNameChars()) -ge 0) {
            Write-Host '  Valeur invalide (caracteres interdits pour un nom de fichier).' -ForegroundColor Yellow
            continue
        }
        if ($MaxBytes -gt 0 -and [Text.Encoding]::ASCII.GetByteCount($raw) -gt $MaxBytes) {
            Write-Host "  Valeur trop longue (max $MaxBytes octets pour un DID, cf. manuel UDS 6.3)." -ForegroundColor Yellow
            continue
        }
        return $raw
    }
}

Write-Host ''
Write-Host '--- Nom du fichier JSON ---' -ForegroundColor Cyan
$name = $null
while ($true) {
    $raw = Read-Host 'Nom du fichier (sans extension)'
    if ([string]::IsNullOrWhiteSpace($raw)) {
        Write-Host '  Le nom ne peut pas etre vide.' -ForegroundColor Yellow
        continue
    }
    $raw = $raw.Trim()
    if ($raw.IndexOfAny([IO.Path]::GetInvalidFileNameChars()) -ge 0) {
        Write-Host '  Nom invalide (caracteres interdits).' -ForegroundColor Yellow
        continue
    }
    $name = $raw
    break
}

Write-Host ''
Write-Host '--- brbl_version ---' -ForegroundColor Cyan
$brblVersion = [ordered]@{
    major = Read-UInt 'major' $template.brbl_version.major
    minor = Read-UInt 'minor' $template.brbl_version.minor
    patch = Read-UInt 'patch' $template.brbl_version.patch
}

Write-Host ''
Write-Host '--- uds_connect_msg ---' -ForegroundColor Cyan
$udsConnectMsg = [ordered]@{
    timeout = Read-UInt 'timeout (ms)' $template.uds_connect_msg.timeout
    rid     = Read-UInt 'rid' $template.uds_connect_msg.rid 0xFFFF
}

Write-Host ''
Write-Host '--- sec_key_table ---' -ForegroundColor Cyan
$keyCount = 9  # une cle par niveau d'acces
Write-Host "Generation automatique de $keyCount cles secretes (une par niveau d'acces)." -ForegroundColor DarkGray
# Chaque cle de 16 octets est stockee en quatre entiers non signes de 32 bits.
$rng = [Security.Cryptography.RandomNumberGenerator]::Create()
$secKeyTable = @()
for ($k = 0; $k -lt $keyCount; $k++) {
    $bytes = New-Object byte[] 16
    $rng.GetBytes($bytes)
    $words = @()
    for ($w = 0; $w -lt 4; $w++) {
        $words += [BitConverter]::ToUInt32($bytes, $w * 4)
    }
    $secKeyTable += [ordered]@{ sec_key = $words }
}
$rng.Dispose()

Write-Host ''
Write-Host '--- did_table ---' -ForegroundColor Cyan
$blPn = Read-FileSafeString 'Bootloader PN (DID 0xFE01)' 16
$pn = Read-FileSafeString 'Part Number BRBL (DID 0xFE02, nomme le HEX: BRBL.<PN>.hex)' 16
$mnemo = $null
while ($true) {
    $mnemo = Read-FileSafeString 'Mnemonique <NOM>_<adresse source> (DID 0xF1A0, ex: CCU_11, BMS_1A, HPCU_EF)' 16
    if ($mnemo -match '^\w+_[0-9A-Fa-f]{1,4}$') { break }
    Write-Host "  Format attendu: <NOM>_<adresse source hex> (ex: CCU_11, BMS_1A, HPCU_EF)." -ForegroundColor Yellow
}
# Le format BRBL stocke les valeurs ASCII des DID en Base64.
$didTable = @(
    [ordered]@{
        did         = 0xFE01
        data        = [Convert]::ToBase64String([Text.Encoding]::ASCII.GetBytes($blPn))
        acc_op      = 0
        is_data_ref = $false
    },
    [ordered]@{
        did         = 0xFE02
        data        = [Convert]::ToBase64String([Text.Encoding]::ASCII.GetBytes($pn))
        acc_op      = 0
        is_data_ref = $false
    },
    [ordered]@{
        did         = 0xF1A0
        data        = [Convert]::ToBase64String([Text.Encoding]::ASCII.GetBytes($mnemo))
        acc_op      = 0
        is_data_ref = $false
    }
)

Write-Host ''
Write-Host '--- can_config ---' -ForegroundColor Cyan
Write-Host "baudrate     : inchange (repris du template)" -ForegroundColor DarkGray
Write-Host "can_fd_enable: inchange (repris du template: $($template.can_config.can_fd_enable))" -ForegroundColor DarkGray

$canConfig = [ordered]@{
    baudrate      = $template.can_config.baudrate
    can_fd_enable = $template.can_config.can_fd_enable
}
if ($template.can_config.PSObject.Properties['data_baudrate']) {
    $canConfig['data_baudrate'] = $template.can_config.data_baudrate
}
$canConfig['channel'] = Read-UInt 'channel' $template.can_config.channel 7

foreach ($idField in 'uds_on_can_rx_id', 'uds_on_can_tx_id', 'uds_on_can_func_rx_id') {
    Write-Host "  $idField :"
    $templateId = $template.can_config.$idField
    $extended = Read-UInt '    extended (0=standard, 1=etendu)' $templateId.extended 1
    $maxId = if ($extended -eq 1) { 0x1FFFFFFF } else { 0x7FF }
    $id = Read-UInt '    id (decimal ou 0x...)' $templateId.id $maxId
    $canConfig[$idField] = [ordered]@{ extended = $extended; id = $id }
}

if ($template.can_config.PSObject.Properties['abrd_cfg']) {
    Write-Host '  abrd_cfg :'
    $canConfig['abrd_cfg'] = [ordered]@{
        abrd_timeout = Read-UInt '    abrd_timeout (ms)' $template.can_config.abrd_cfg.abrd_timeout
    }
}

Write-Host ''
Write-Host '--- dynamic_addr_enable ---' -ForegroundColor Cyan
$dynamicAddrEnable = Read-Bool 'dynamic_addr_enable' $template.dynamic_addr_enable

$result = [ordered]@{
    brbl_version        = $brblVersion
    uds_connect_msg     = $udsConnectMsg
    sec_key_table       = $secKeyTable
    did_table           = $didTable
    can_config          = $canConfig
    dynamic_addr_enable = $dynamicAddrEnable
}

if (-not (Test-Path -LiteralPath $OutputDir)) {
    New-Item -ItemType Directory -Path $OutputDir | Out-Null
}
$outPath = Join-Path $OutputDir "$name.json"
if (Test-Path -LiteralPath $outPath) {
    if (-not (Read-Bool "Le fichier $name.json existe deja. Ecraser ?" $false)) {
        Write-Host 'Abandon: fichier non ecrase.' -ForegroundColor Yellow
        exit 1
    }
}

$json = $result | ConvertTo-Json -Depth 8
[IO.File]::WriteAllText($outPath, $json, (New-Object System.Text.UTF8Encoding($false)))
Write-Host ''
Write-Host "JSON cree: $outPath" -ForegroundColor Green
exit 0
