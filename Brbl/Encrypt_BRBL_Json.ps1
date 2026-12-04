<#
.SYNOPSIS
Encrypts one BRBL JSON for every usable public certificate in PersonCertif.
Invalid certificates are skipped; at least one successful encrypted output is required.
#>
[CmdletBinding()]
param(
    [Parameter(Mandatory=$true)][string]$JsonPath,
    [Parameter(Mandatory=$true)][string]$CertDir,
    [Parameter(Mandatory=$true)][string]$OutputDir
)
$ErrorActionPreference = 'Stop'
$DocumentEncryptionOid = '1.3.6.1.4.1.311.80.1'
$SuccessCount = 0
$SkippedCount = 0
$Names = New-Object 'System.Collections.Generic.HashSet[string]' ([StringComparer]::OrdinalIgnoreCase)

try {
    $Json = (Resolve-Path -LiteralPath $JsonPath).ProviderPath
    $CertificateFolder = (Resolve-Path -LiteralPath $CertDir).ProviderPath
    $CertFiles = @(Get-ChildItem -LiteralPath $CertificateFolder -Filter '*.cer' -File)
    if ($CertFiles.Count -eq 0) { throw "Aucun certificat .cer dans $CertificateFolder" }
    New-Item -ItemType Directory -Path $OutputDir -Force | Out-Null

    Write-Host 'Encrypt_BRBL_Json FIXED v2 - certificats invalides ignores'
    foreach ($File in $CertFiles) {
        try {
            $Certificate = New-Object System.Security.Cryptography.X509Certificates.X509Certificate2($File.FullName)
            if ($Certificate.PublicKey.Oid.Value -ne '1.2.840.113549.1.1.1') {
                throw 'Certificat non RSA'
            }
            $NowUtc = [DateTime]::UtcNow
            if ($Certificate.NotBefore.ToUniversalTime() -gt $NowUtc) {
                throw ('Pas encore valide (debut UTC: {0:u})' -f $Certificate.NotBefore.ToUniversalTime())
            }
            if ($Certificate.NotAfter.ToUniversalTime() -le $NowUtc) {
                throw ('Expire (fin UTC: {0:u})' -f $Certificate.NotAfter.ToUniversalTime())
            }
            $Eku = $Certificate.Extensions | Where-Object { $_.Oid.Value -eq '2.5.29.37' } | Select-Object -First 1
            if ($null -eq $Eku) { throw 'Usage chiffrement de documents manquant' }
            $EkuObj = [System.Security.Cryptography.X509Certificates.X509EnhancedKeyUsageExtension]$Eku
            $EkuOids = @($EkuObj.EnhancedKeyUsages | ForEach-Object { $_.Value })
            if ($EkuOids -notcontains $DocumentEncryptionOid) {
                throw 'Usage chiffrement de documents manquant'
            }
            $Recipient = $File.BaseName -replace '^(?i)BRBL[-_]', ''
            if ($Recipient -notmatch '^[a-zA-Z0-9_-]+$') { throw 'Nom du certificat invalide' }
            $Name = '{0}_{1}.enc' -f [IO.Path]::GetFileNameWithoutExtension($Json), $Recipient
            if (-not $Names.Add($Name)) { throw "Nom de sortie en double: $Name" }
            $Target = Join-Path $OutputDir $Name
            # Avoid a previously generated file being mistaken for fresh output.
            $Temp = Join-Path $OutputDir ($Name + '.tmp')
            if (Test-Path -LiteralPath $Temp) { Remove-Item -LiteralPath $Temp -Force }
            try {
                Protect-CmsMessage -To $File.FullName -Path $Json -OutFile $Temp -ErrorAction Stop
                if (-not (Test-Path -LiteralPath $Temp)) { throw 'Fichier chiffre manquant' }
                Move-Item -LiteralPath $Temp -Destination $Target -Force -ErrorAction Stop
            } finally {
                if (Test-Path -LiteralPath $Temp) { Remove-Item -LiteralPath $Temp -Force }
            }
            Write-Host "OK: $Name"
            $SuccessCount++
        } catch {
            Write-Warning ("IGNORE: {0} - {1}" -f $File.Name, $_.Exception.Message)
            $SkippedCount++
        }
    }
    Write-Host "Chiffres: $SuccessCount | Ignores: $SkippedCount"
    if ($SuccessCount -eq 0) { throw 'Aucun fichier .enc genere' }
    exit 0
} catch {
    Write-Error ("ECHEC chiffrement BRBL : " + $_.Exception.Message)
    exit 1
}
