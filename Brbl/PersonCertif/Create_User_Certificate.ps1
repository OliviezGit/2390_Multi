<#
.SYNOPSIS
Cree ou reutilise le certificat utilisateur de chiffrement BRBL sur Windows.
.DESCRIPTION
La cle privee RSA reste dans le TPM. Seul le certificat public .cer est exporte.
Le parametre -Renew force la creation d un nouveau certificat.
#>

#requires -Version 5.1
[CmdletBinding()]
param(
    [switch]$Renew
)

Set-StrictMode -Version Latest
$ErrorActionPreference = 'Stop'
$documentEncryptionOid = '1.3.6.1.4.1.311.80.1'
$tpmProvider = 'Microsoft Platform Crypto Provider'

function Test-EncryptionCertificate {
    param([System.Security.Cryptography.X509Certificates.X509Certificate2]$Certificate)

    $hasEku = $false
    $hasKeyUsage = $false
    foreach ($extension in $Certificate.Extensions) {
        if ($extension.Oid.Value -eq '2.5.29.37') {
            $eku = [System.Security.Cryptography.X509Certificates.X509EnhancedKeyUsageExtension]::new(
                $extension, $extension.Critical)
            foreach ($oid in $eku.EnhancedKeyUsages) {
                if ($oid.Value -eq $documentEncryptionOid) { $hasEku = $true }
            }
        }
        if ($extension.Oid.Value -eq '2.5.29.15') {
            $usage = [System.Security.Cryptography.X509Certificates.X509KeyUsageExtension]::new(
                $extension, $extension.Critical)
            $encryptionFlags = [System.Security.Cryptography.X509Certificates.X509KeyUsageFlags]::KeyEncipherment -bor
                [System.Security.Cryptography.X509Certificates.X509KeyUsageFlags]::DataEncipherment
            $hasKeyUsage = ($usage.KeyUsages -band $encryptionFlags) -ne 0
        }
    }
    return $hasEku -and $hasKeyUsage
}

function Assert-TpmPrivateKey {
    param([System.Security.Cryptography.X509Certificates.X509Certificate2]$Certificate)

    if (-not $Certificate.HasPrivateKey -or -not (Test-EncryptionCertificate $Certificate)) {
        throw 'Certificate missing private key, document-encryption EKU, or encryption Key Usage.'
    }
    $rsa = [System.Security.Cryptography.X509Certificates.RSACertificateExtensions]::GetRSAPrivateKey($Certificate)
    try {
        if ($rsa -isnot [System.Security.Cryptography.RSACng] -or $rsa.Key.Provider.Provider -ne $tpmProvider) {
            throw 'Certificate is not backed by Microsoft Platform Crypto Provider.'
        }
        if ($rsa.Key.ExportPolicy -ne [System.Security.Cryptography.CngExportPolicies]::None) {
            throw 'Private key export policy is not locked.'
        }
    }
    finally {
        if ($null -ne $rsa) { $rsa.Dispose() }
    }
}

function New-TpmEncryptionCertificate {
    param([string]$Subject)

    $comObjects = [System.Collections.Generic.List[object]]::new()
    try {
        $key = New-Object -ComObject X509Enrollment.CX509PrivateKey
        $comObjects.Add($key)
        $key.ProviderName = $tpmProvider
        $key.MachineContext = $false
        $key.Length = 2048
        $key.KeySpec = 0
        $key.ExportPolicy = 0
        $key.Create()

        $dn = New-Object -ComObject X509Enrollment.CX500DistinguishedName
        $comObjects.Add($dn)
        $dn.Encode($Subject, 0)
        $oid = New-Object -ComObject X509Enrollment.CObjectId
        $comObjects.Add($oid)
        $oid.InitializeFromValue($documentEncryptionOid)
        $oids = New-Object -ComObject X509Enrollment.CObjectIds
        $comObjects.Add($oids)
        $oids.Add($oid)
        $eku = New-Object -ComObject X509Enrollment.CX509ExtensionEnhancedKeyUsage
        $comObjects.Add($eku)
        $eku.InitializeEncode($oids)
        $usage = New-Object -ComObject X509Enrollment.CX509ExtensionKeyUsage
        $comObjects.Add($usage)
        $usage.InitializeEncode(0x20)
        $usage.Critical = $true

        $request = New-Object -ComObject X509Enrollment.CX509CertificateRequestCertificate
        $comObjects.Add($request)
        $request.InitializeFromPrivateKey(1, $key, '')
        $request.Subject = $dn
        $request.Issuer = $dn
        $now = Get-Date
        $request.NotBefore = $now.AddMinutes(-60)
        $request.NotAfter = $now.AddYears(1)
        $request.X509Extensions.Add($eku)
        $request.X509Extensions.Add($usage)
        $request.Encode()

        $enrollment = New-Object -ComObject X509Enrollment.CX509Enrollment
        $comObjects.Add($enrollment)
        $enrollment.InitializeFromRequest($request)
        $enrollment.CertificateFriendlyName = $Subject
        $encoded = $enrollment.CreateRequest(1)
        $enrollment.InstallResponse(2, $encoded, 1, '')
    }
    finally {
        for ($i = $comObjects.Count - 1; $i -ge 0; $i--) {
            [void][System.Runtime.InteropServices.Marshal]::FinalReleaseComObject($comObjects[$i])
        }
    }
}

$store = [System.Security.Cryptography.X509Certificates.X509Store]::new('My', 'CurrentUser')
try {
    $identifier = [Environment]::UserName + '_' + [Environment]::MachineName
    if ($identifier -cnotmatch '^[A-Za-z0-9_-]+$') {
        throw 'Unsupported characters in Windows username or machine name.'
    }
    $subject = 'CN=BRBL-' + $identifier
    $path = Join-Path $PSScriptRoot ($identifier + '.cer')
    $store.Open([System.Security.Cryptography.X509Certificates.OpenFlags]::ReadOnly)
    $now = Get-Date
    $candidates = @($store.Certificates | Where-Object {
        $_.Subject -eq $subject -and $_.HasPrivateKey -and
        $now -ge $_.NotBefore -and $now -lt $_.NotAfter -and
        (Test-EncryptionCertificate $_)
    })
    if ($candidates.Count -gt 1 -and -not $Renew) {
        throw 'Several valid BRBL certificates exist. Resolve manually; no key will be replaced.'
    }
    if (-not $Renew -and $candidates.Count -eq 1) {
        $certificate = $candidates[0]
    }
    else {
        $priorThumbprints = @($store.Certificates | ForEach-Object { $_.Thumbprint })
        $store.Close()
        New-TpmEncryptionCertificate $subject
        $store.Open([System.Security.Cryptography.X509Certificates.OpenFlags]::ReadOnly)
        $newCertificates = @($store.Certificates | Where-Object {
            $_.Subject -eq $subject -and $_.HasPrivateKey -and
            $_.Thumbprint -notin $priorThumbprints -and (Test-EncryptionCertificate $_)
        })
        if ($newCertificates.Count -ne 1) {
            throw "Expected one newly installed certificate; found $($newCertificates.Count)."
        }
        $certificate = $newCertificates[0]
    }
    Assert-TpmPrivateKey $certificate
    $writeCertificate = $true
    if (Test-Path -LiteralPath $path) {
        $old = [System.Security.Cryptography.X509Certificates.X509Certificate2]::new($path)
        try {
            if ($old.Thumbprint -ne $certificate.Thumbprint) {
                if (-not $Renew) {
                    throw "Different certificate already present at $path. Use -Renew."
                }
                $backup = Join-Path $PSScriptRoot ($identifier + '_' + $old.Thumbprint + '.cer.bak')
                [System.IO.File]::Copy($path, $backup, $false)
                Write-Host "Previous public certificate backed up: $backup"
            }
            else {
                $writeCertificate = $false
            }
        }
        finally { $old.Dispose() }
    }
    if ($writeCertificate) {
        [System.IO.File]::WriteAllBytes($path, $certificate.Export(
            [System.Security.Cryptography.X509Certificates.X509ContentType]::Cert))
    }
    Write-Host "SUCCESS - PUBLIC certificate exported: $path"
    Write-Host "Thumbprint: $($certificate.Thumbprint)"
    Write-Host 'Private key: TPM-backed, non-exportable. Send only the .cer file to the BRBL operator.'
}
catch {
    Write-Error -ErrorRecord $_ -ErrorAction Continue
    exit 1
}
finally {
    $store.Dispose()
    [void](Read-Host 'Press Enter to close this window')
}
