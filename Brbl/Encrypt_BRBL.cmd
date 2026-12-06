@echo off
REM Encrypt_BRBL.cmd
REM Chiffre les JSON existants avec Encrypt-BrblJson.ps1.
REM Entrees : Output\customjson\*.json et PersonCertif\*.cer.
REM Sorties : un fichier CMS .enc par JSON et certificat valide, dans Output par destinataire.
setlocal EnableExtensions
set "BASE=%~dp0"
set "OUTPUT_DIR=%BASE%Output"
set "JSON_DIR=%OUTPUT_DIR%\customjson"
set "CERT_DIR=%BASE%PersonCertif"
set "ENCRYPT_SCRIPT=%BASE%Scripts\Encrypt-BrblJson.ps1"

if not exist "%ENCRYPT_SCRIPT%" (
    echo ERROR: Script de chiffrement introuvable.
    goto fail
)
if not exist "%JSON_DIR%\*.json" (
    echo ERROR: Aucun JSON dans "%JSON_DIR%".
    goto fail
)
if not exist "%CERT_DIR%\*.cer" (
    echo ERROR: Aucun certificat .cer dans "%CERT_DIR%".
    goto fail
)

REM Continue avec les autres profils si le chiffrement de l'un echoue.
set /a SUCCESS=0,FAIL=0
for %%F in ("%JSON_DIR%\*.json") do (
    echo.
    echo Chiffrement de %%~nxF
    powershell.exe -NoProfile -NonInteractive -ExecutionPolicy Bypass -File "%ENCRYPT_SCRIPT%" -JsonPath "%%~fF" -CertDir "%CERT_DIR%" -OutputDir "%OUTPUT_DIR%"
    if errorlevel 1 (
        set /a FAIL+=1
    ) else (
        set /a SUCCESS+=1
    )
)
echo.
echo JSON chiffres : %SUCCESS%   Echecs : %FAIL%
echo Sortie : %OUTPUT_DIR%
if not "%FAIL%"=="0" goto fail
pause
exit /b 0

:fail
echo Chiffrement incomplet. Consultez les erreurs ci-dessus.
pause
exit /b 1
