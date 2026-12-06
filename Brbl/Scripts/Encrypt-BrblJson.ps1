<#
.SYNOPSIS
Chiffre le profil JsonPath au format CMS pour chaque certificat .cer de CertDir.
.DESCRIPTION
OutputDir recoit un dossier par destinataire. Le nom utilise le memo du DID 0xF1A0 et la version BRBL.
Le destinataire peut dechiffrer le fichier avec Unprotect-CmsMessage et sa cle privee.
#>

# Encrypts a custom BRBL JSON for each recipient certificate (CMS format).
# Output: <OutputDir>\<certificate name>\KEY_<MNEMO>_<version brbl>.<json name>_<certificate name>.enc
# (one folder per recipient: <username>_<machine>; MNEMO read from DID 0xF1A0).
# Only recipients holding the matching private key (TPM-backed) can decrypt
# with: Unprotect-CmsMessage -Path <file.enc>
param(
    [Parameter(Mandatory)][string]$JsonPath,
    [Parameter(Mandatory)][string]$CertDir,
    [Parameter(Mandatory)][string]$OutputDir
)

$ErrorActionPreference = 'Stop'
$documentEncryptionOid = '1.3.6.1.4.1.311.80.1'

function Test-EncryptionCertificate {
    param([System.Security.Cryptography.X509Certificates.X509Certificate2]$Certificate)
    foreach ($extension in $Certificate.Extensions) {
        if ($extension.Oid.Value -eq '2.5.29.37') {
            $eku = [System.Security.Cryptography.X509Certificates.X509EnhancedKeyUsageExtension]::new(
                $extension, $extension.Critical)
            foreach ($oid in $eku.EnhancedKeyUsages) {
                if ($oid.Value -eq $documentEncryptionOid) { return $true }
            }
        }
    }
    return $false
}

$jsonName = [IO.Path]::GetFileNameWithoutExtension($JsonPath)

# Nom cible: KEY_<MNEMO>_<version brbl>.<json>_<destinataire>.enc
$prefix = ''
try {
    $jsonData = Get-Content -LiteralPath $JsonPath -Raw | ConvertFrom-Json
    $mnemo = $null
    if ($jsonData.PSObject.Properties['did_table']) {
        $entry = @($jsonData.did_table) | Where-Object { $_.did -eq 0xF1A0 } | Select-Object -First 1
        if ($entry) {
            $decoded = [Text.Encoding]::ASCII.GetString([Convert]::FromBase64String($entry.data)).Trim()
            if ($decoded -and $decoded.IndexOfAny([IO.Path]::GetInvalidFileNameChars()) -lt 0) { $mnemo = $decoded }
        }
    }
    $version = "$($jsonData.brbl_version.major).$($jsonData.brbl_version.minor).$($jsonData.brbl_version.patch)"
    if ($mnemo) {
        $prefix = "KEY_${mnemo}_${version}."
    } else {
        Write-Host "AVERTISSEMENT: mnemonique (DID 0xF1A0) absent de $jsonName - prefixe KEY_ omis." -ForegroundColor Yellow
    }
}
catch {
    Write-Host "AVERTISSEMENT: lecture des metadonnees impossible ($($_.Exception.Message)) - prefixe KEY_ omis." -ForegroundColor Yellow
}

$certFiles = @(Get-ChildItem -LiteralPath $CertDir -Filter '*.cer' -File)
if ($certFiles.Count -eq 0) {
    Write-Error "Aucun certificat .cer dans $CertDir"
    exit 1
}

$failed = 0
foreach ($certFile in $certFiles) {
    try {
        $cert = [System.Security.Cryptography.X509Certificates.X509Certificate2]::new($certFile.FullName)
        try {
            $now = Get-Date
            if ($now -lt $cert.NotBefore -or $now -ge $cert.NotAfter) {
                throw "certificat expire ou pas encore valide (NotAfter: $($cert.NotAfter))"
            }
            if (-not (Test-EncryptionCertificate $cert)) {
                throw 'certificat sans EKU Document Encryption (1.3.6.1.4.1.311.80.1)'
            }
        }
        finally { $cert.Dispose() }

        $recipientDir = Join-Path $OutputDir $certFile.BaseName
        if (-not (Test-Path -LiteralPath $recipientDir)) {
            New-Item -ItemType Directory -Path $recipientDir | Out-Null
        }
        $outPath = Join-Path $recipientDir ($prefix + $jsonName + '_' + $certFile.BaseName + '.enc')
        Protect-CmsMessage -To $certFile.FullName -Path $JsonPath -OutFile $outPath
        Write-Host "ENC OK: $outPath"
    }
    catch {
        Write-Host "ERREUR chiffrement pour $($certFile.Name): $($_.Exception.Message)" -ForegroundColor Red
        $failed++
    }
}

if ($failed -gt 0) { exit 1 }
exit 0
