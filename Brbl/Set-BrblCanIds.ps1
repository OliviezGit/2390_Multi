param(
    [Parameter(Mandatory = $true)]
    [string]$JsonPath
)

$ErrorActionPreference = 'Stop'
$content = [IO.File]::ReadAllText($JsonPath)
$profile = ConvertFrom-Json -InputObject $content
$fields = [ordered]@{
    uds_on_can_rx_id = 'RX physique'
    uds_on_can_tx_id = 'TX physique'
    uds_on_can_func_rx_id = 'RX fonctionnel'
}
$maxExtendedId = 0x1FFFFFFF
$edited = $content

foreach ($name in $fields.Keys) {
    $field = $profile.can_config.$name
    if ($null -eq $field -or $field.extended -ne 1 -or $null -eq $field.id -or
        $field.id -lt 0 -or $field.id -gt $maxExtendedId) {
        throw "Identifiant CAN etendu invalide ou absent : $name"
    }
}

foreach ($name in $fields.Keys) {
    $current = $profile.can_config.$name.id
    $prompt = 'CAN {0} [0x{1:X8}] (Entree pour conserver)' -f $fields[$name], $current
    do {
        $inputId = Read-Host $prompt
        if ($null -eq $inputId) { throw 'Saisie interrompue.' }
        $inputId = $inputId.Trim()
        if ($inputId -eq '') {
            $value = $current
            break
        }
        if ($inputId -match '^(?:0x)?([0-9a-f]{1,8})$') {
            $value = [Convert]::ToUInt32($Matches[1], 16)
            if ($value -le $maxExtendedId) { break }
        }
        Write-Host 'Entrez un identifiant hexadecimal CAN sur 29 bits (0x0 a 0x1FFFFFFF).'
    } while ($true)

    if ($value -eq $current) { continue }

    $pattern = '("' + $name + '"\s*:\s*\{[^}]*?"id"\s*:\s*)\d+'
    if ([regex]::Matches($edited, $pattern).Count -ne 1) {
        throw "Champ JSON introuvable ou ambigu : $name"
    }
    $edited = [regex]::Replace($edited, $pattern, '${1}' + [string]$value)
}

$didFields = 61841, 65025, 65026
foreach ($did in $didFields) {
    $entries = @($profile.did_table | Where-Object { $_.did -eq $did })
    if ($entries.Count -ne 1 -or $entries[0].is_data_ref -ne $false -or
        $entries[0].data -isnot [string]) {
        throw ('DID 0x{0:X4} absent, ambigu ou sans donnees directes.' -f $did)
    }

    $currentBytes = [Convert]::FromBase64String($entries[0].data)
    $currentText = [Text.Encoding]::ASCII.GetString($currentBytes)
    if (@($currentBytes | Where-Object { $_ -lt 32 -or $_ -gt 126 }).Count -gt 0) {
        throw ('DID 0x{0:X4} contient des donnees non ASCII.' -f $did)
    }

    $prompt = 'Data DID 0x{0:X4} ({0}) [{1}] (Entree pour conserver)' -f $did, $currentText
    do {
        $inputText = Read-Host $prompt
        if ($null -eq $inputText) { throw 'Saisie interrompue.' }
        if ($inputText -cmatch '^[ -~]*\z') { break }
        Write-Host 'Entrez uniquement des caracteres ASCII imprimables.'
    } while ($true)

    if ($inputText -eq '' -or $inputText -ceq $currentText) { continue }

    $encoded = [Convert]::ToBase64String([Text.Encoding]::ASCII.GetBytes($inputText))
    $pattern = '(\{(?=[^{}]*"did"\s*:\s*' + $did + '\s*[,}])[^{}]*?"data"\s*:\s*")[^"]*(")'
    if ([regex]::Matches($edited, $pattern).Count -ne 1) {
        throw ('Champ data du DID 0x{0:X4} introuvable ou ambigu.' -f $did)
    }
    $edited = [regex]::Replace($edited, $pattern, '${1}' + $encoded + '${2}')
}

if ($edited -cne $content) {
    $null = ConvertFrom-Json -InputObject $edited
    $bytes = [IO.File]::ReadAllBytes($JsonPath)
    $hasBom = $bytes.Length -ge 3 -and $bytes[0] -eq 239 -and $bytes[1] -eq 187 -and $bytes[2] -eq 191
    [IO.File]::WriteAllText($JsonPath, $edited, [Text.UTF8Encoding]::new($hasBom))
    Write-Host 'Parametres BRBL enregistres dans le JSON.'
}
