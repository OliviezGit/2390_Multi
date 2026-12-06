<#
.SYNOPSIS
Lit le Part Number BRBL dans le DID 0xFE02 du profil JsonPath.
.DESCRIPTION
Ecrit le PN decode sur la sortie standard pour Build_BRBL.cmd.
La sortie reste vide si le PN est absent ou inutilisable dans un nom de fichier.
#>

param(
    [Parameter(Mandatory)][string]$JsonPath
)

$ErrorActionPreference = 'Stop'

$json = Get-Content -LiteralPath $JsonPath -Raw | ConvertFrom-Json
if (-not $json.PSObject.Properties['did_table']) { exit 0 }

$entry = @($json.did_table) | Where-Object { $_.did -eq 0xFE02 } | Select-Object -First 1
if (-not $entry) { exit 0 }

$pn = [Text.Encoding]::ASCII.GetString([Convert]::FromBase64String($entry.data)).Trim()
if ($pn -and $pn.IndexOfAny([IO.Path]::GetInvalidFileNameChars()) -lt 0) {
    Write-Output $pn
}
exit 0
