@echo off
REM Create_User_Certificate.cmd
REM Compile et execute le programme C# integre avec .NET Framework.
REM Utilise le TPM Windows pour la cle privee RSA et exporte le certificat public .cer.
REM Un certificat valide est reutilise par defaut. Utiliser renew pour le renouveler.
setlocal EnableExtensions DisableDelayedExpansion
REM BRBL public certificate / one year / NotBefore -60 min / CMS KeyEncipherment. No PowerShell.
set "WORK="
pushd "%~dp0" || goto :failed
set "CSC=%WINDIR%\Microsoft.NET\Framework64\v4.0.30319\csc.exe"
if not exist "%CSC%" set "CSC=%WINDIR%\Microsoft.NET\Framework\v4.0.30319\csc.exe"
if not exist "%CSC%" (echo ERROR: .NET Framework C# compiler unavailable.& goto :failed)
set "WORK=%TEMP%\BRBL_Cert_%RANDOM%_%RANDOM%"
mkdir "%WORK%" || goto :failed
REM Find the embedded C# marker dynamically: no hard-coded line count.
set "START="
for /f "tokens=1 delims=:" %%N in ('findstr /n /b /c:"//__BRBL_CSHARP_START__" "%~f0"') do set "START=%%N"
if not defined START (echo ERROR: Embedded source not found.& goto :failed)
more +%START% "%~f0" > "%WORK%\Create_User_Certificate.cs"
if errorlevel 1 goto :failed
"%CSC%" /nologo /target:exe /optimize+ /out:"%WORK%\Create_User_Certificate.exe" /reference:System.Core.dll /reference:Microsoft.CSharp.dll "%WORK%\Create_User_Certificate.cs"
if errorlevel 1 goto :failed
"%WORK%\Create_User_Certificate.exe" %*
set "RESULT=%ERRORLEVEL%"
goto :finish
:failed
set "RESULT=1"
echo ERROR: Certificate creation failed.
:finish
if defined WORK (
  del /q /f "%WORK%\Create_User_Certificate.exe" 2>nul
  del /q /f "%WORK%\Create_User_Certificate.cs" 2>nul
  rmdir "%WORK%" 2>nul
)
popd
if "%RESULT%"=="0" (echo SUCCESS.) else (echo FAILED, code %RESULT%.)
echo Press any key to close this window...
pause >nul
exit /b %RESULT%
//__BRBL_CSHARP_START__
// BRBL Certificate Tool - public user-bound TPM certificate creation
// Windows .NET Framework 4.8, no PowerShell / admin rights required.
// Creates one RSA 2048 non-exportable private key with Microsoft Platform Crypto Provider.
using System;
using System.IO;
using System.Linq;
using System.Security.Cryptography;
using System.Security.Cryptography.X509Certificates;
using System.Runtime.InteropServices;
using System.Collections.Generic;

internal static class Program
{
    private const string DocumentEncryptionOid = "1.3.6.1.4.1.311.80.1";
    private const string TpmProvider = "Microsoft Platform Crypto Provider";

    [STAThread]
    private static int Main(string[] args)
    {
        int result;
        try
        {
            result = Run(args);
        }
        finally
        {
            // Keep the console visible after both success and failure.
            // The CMD wrapper keeps the window open and deletes temporary files.
        }
        return result;
    }

    private static int Run(string[] args)
    {
        try
        {
            bool renew = args.Length == 1 && args[0].Equals("renew", StringComparison.OrdinalIgnoreCase);
            if (args.Length > 0 && !renew) throw new ArgumentException("Usage: Create_User_Certificate.cmd [renew]");
            string user = Environment.UserName;
            string machine = Environment.MachineName;
            string identifier = user + "_" + machine;
            if (!identifier.All(c => char.IsLetterOrDigit(c) && c < 128 || c == '_' || c == '-'))
                throw new InvalidOperationException("Unsupported characters in Windows username or machine name.");

            string subject = "CN=BRBL-" + identifier;
            string path = Path.Combine(Environment.CurrentDirectory, identifier + ".cer");
            Console.WriteLine("BRBL - User TPM certificate");
            Console.WriteLine("Windows user : " + user);
            Console.WriteLine("Computer     : " + machine);

            using (X509Store store = new X509Store(StoreName.My, StoreLocation.CurrentUser))
            {
                store.Open(OpenFlags.ReadOnly);
                List<X509Certificate2> candidates = store.Certificates.Cast<X509Certificate2>()
                    .Where(c => c.Subject.Equals(subject, StringComparison.OrdinalIgnoreCase)
                        && c.HasPrivateKey && DateTime.Now >= c.NotBefore && DateTime.Now < c.NotAfter
                        && HasDocumentEku(c) && HasEncryptionKeyUsage(c)).ToList();
                if (candidates.Count > 1 && !renew)
                    throw new InvalidOperationException("Several valid BRBL certificates exist. Resolve manually; no key will be replaced.");
                X509Certificate2 cert = (!renew && candidates.Count == 1) ? candidates[0] : CreateCertificate(subject);
                VerifyTpmPrivateKey(cert);
                if (File.Exists(path))
                {
                    using (var old = new X509Certificate2(path))
                    {
                        if (!old.Thumbprint.Equals(cert.Thumbprint, StringComparison.OrdinalIgnoreCase))
                        {
                            if (!renew) throw new IOException("Different certificate already present at " + path + ". Use: Create_User_Certificate.cmd renew");
                            string backup = Path.Combine(Environment.CurrentDirectory, identifier + "_" + old.Thumbprint + ".cer.bak");
                            File.Copy(path, backup, false);
                            File.WriteAllBytes(path, cert.Export(X509ContentType.Cert));
                            Console.WriteLine("Previous public certificate backed up: " + backup);
                        }
                    }
                }
                else File.WriteAllBytes(path, cert.Export(X509ContentType.Cert)); // public DER only

                Console.WriteLine("SUCCESS - PUBLIC certificate exported");
                Console.WriteLine("File         : " + path);
                Console.WriteLine("Thumbprint   : " + cert.Thumbprint);
                Console.WriteLine("Private key  : TPM-backed, non-exportable");
                Console.WriteLine("Send only the .cer file to the BRBL operator.");
            }
            return 0;
        }
        catch (Exception ex)
        {
            Console.Error.WriteLine("ERROR: " + ex.Message);
            Console.Error.WriteLine("No Windows security policy has been changed.");
            return 1;
        }
    }

    private static bool HasDocumentEku(X509Certificate2 cert)
    {
        foreach (X509Extension extension in cert.Extensions)
            if (extension.Oid.Value == "2.5.29.37")
                return new X509EnhancedKeyUsageExtension(extension, extension.Critical)
                    .EnhancedKeyUsages.Cast<Oid>().Any(oid => oid.Value == DocumentEncryptionOid);
        return false;
    }

    private static bool HasEncryptionKeyUsage(X509Certificate2 cert)
    {
        foreach (X509Extension extension in cert.Extensions)
            if (extension.Oid.Value == "2.5.29.15")
            {
                var ku = new X509KeyUsageExtension(extension, extension.Critical);
                return (ku.KeyUsages & (X509KeyUsageFlags.KeyEncipherment | X509KeyUsageFlags.DataEncipherment)) != 0;
            }
        return false;
    }

    private static void VerifyTpmPrivateKey(X509Certificate2 cert)
    {
        if (!cert.HasPrivateKey || !HasDocumentEku(cert) || !HasEncryptionKeyUsage(cert))
            throw new InvalidOperationException("Certificate missing private key, document-encryption EKU, or encryption Key Usage.");
        using (RSA rsa = cert.GetRSAPrivateKey())
        {
            RSACng cng = rsa as RSACng;
            if (cng == null || cng.Key.Provider.Provider != TpmProvider)
                throw new InvalidOperationException("Certificate is not backed by Microsoft Platform Crypto Provider.");
            if (cng.Key.ExportPolicy != CngExportPolicies.None)
                throw new InvalidOperationException("Private key export policy is not locked.");
        }
    }

    private static X509Certificate2 CreateCertificate(string subject)
    {
        // CertEnroll is a built-in Windows COM API; no script interpreter is invoked.
        dynamic key = null, req = null, enrollment = null;
        try
        {
            HashSet<string> priorThumbprints;
            using (var oldStore = new X509Store(StoreName.My, StoreLocation.CurrentUser))
            {
                oldStore.Open(OpenFlags.ReadOnly);
                priorThumbprints = new HashSet<string>(oldStore.Certificates.Cast<X509Certificate2>().Select(c => c.Thumbprint), StringComparer.OrdinalIgnoreCase);
            }
            key = Activator.CreateInstance(Type.GetTypeFromProgID("X509Enrollment.CX509PrivateKey", true));
            key.ProviderName = TpmProvider;
            key.MachineContext = false;
            key.Length = 2048;
            key.KeySpec = 0;  // CNG key, not legacy CSP key spec
            key.ExportPolicy = 0; // no private-key export
            key.Create();

            dynamic dn = Activator.CreateInstance(Type.GetTypeFromProgID("X509Enrollment.CX500DistinguishedName", true));
            dn.Encode(subject, 0);
            dynamic oid = Activator.CreateInstance(Type.GetTypeFromProgID("X509Enrollment.CObjectId", true));
            oid.InitializeFromValue(DocumentEncryptionOid);
            dynamic oids = Activator.CreateInstance(Type.GetTypeFromProgID("X509Enrollment.CObjectIds", true));
            oids.Add(oid);
            dynamic eku = Activator.CreateInstance(Type.GetTypeFromProgID("X509Enrollment.CX509ExtensionEnhancedKeyUsage", true));
            eku.InitializeEncode(oids);
            // CMS requires explicit X.509 Key Usage: KeyEncipherment (0x20).
            dynamic keyUsage = Activator.CreateInstance(Type.GetTypeFromProgID("X509Enrollment.CX509ExtensionKeyUsage", true));
            keyUsage.InitializeEncode(0x20);
            keyUsage.Critical = true;

            req = Activator.CreateInstance(Type.GetTypeFromProgID("X509Enrollment.CX509CertificateRequestCertificate", true));
            req.InitializeFromPrivateKey(1, key, ""); // ContextUser
            req.Subject = dn;
            req.Issuer = dn;
            DateTime now = DateTime.Now;
            req.NotBefore = now.AddMinutes(-60); // Allow up to 60 minutes of clock difference.
            req.NotAfter = now.AddYears(1); // One-year certificate validity.
            req.X509Extensions.Add(eku);
            req.X509Extensions.Add(keyUsage);
            req.Encode();

            enrollment = Activator.CreateInstance(Type.GetTypeFromProgID("X509Enrollment.CX509Enrollment", true));
            enrollment.InitializeFromRequest(req);
            enrollment.CertificateFriendlyName = subject;
            string encoded = enrollment.CreateRequest(1); // base64
            enrollment.InstallResponse(2, encoded, 1, ""); // AllowUntrustedCertificate

            using (var store = new X509Store(StoreName.My, StoreLocation.CurrentUser))
            {
                store.Open(OpenFlags.ReadOnly);
                var matches = store.Certificates.Cast<X509Certificate2>()
                    .Where(c => c.Subject.Equals(subject, StringComparison.OrdinalIgnoreCase) &&
                                c.HasPrivateKey && HasDocumentEku(c) && HasEncryptionKeyUsage(c) && !priorThumbprints.Contains(c.Thumbprint))
                    .ToList();
                if (matches.Count != 1)
                    throw new InvalidOperationException("Expected one newly installed certificate; found " + matches.Count);
                return matches[0];
            }
        }
        finally
        {
            foreach (object item in new object[] { enrollment, req, key })
                if (item != null && Marshal.IsComObject(item)) Marshal.FinalReleaseComObject(item);
        }
    }
}
