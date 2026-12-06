@echo off
setlocal EnableExtensions EnableDelayedExpansion
REM BRBL build: HEX generation and per-recipient CMS encryption.
set "BASE=%~dp0"
set "JSON_DIR=%BASE%Custom_Json"
set "OUTPUT_DIR=%BASE%Output"
set "CERT_DIR=%BASE%PersonCertif"

if not exist "%OUTPUT_DIR%" mkdir "%OUTPUT_DIR%"
if not exist "%JSON_DIR%\*.json" (
    echo ERROR: No JSON files in "%JSON_DIR%"
    goto fail
)
for %%F in ("%BASE%Tools\GenBRBL.exe" "%BASE%Tools\targets.xml" "%BASE%Tools\public.key" "%BASE%Encrypt_BRBL_Json.ps1") do (
    if not exist "%%~fF" (
        echo ERROR: Missing %%~fF
        goto fail
    )
)
if not exist "%CERT_DIR%\*.cer" (
    echo ERROR: No .cer certificates in "%CERT_DIR%"
    goto fail
)

:choose_ecu
cls
echo ==========================================
echo              BRBL BUILD TOOL
echo ==========================================
echo   [1] TTC-2038 ECU
 echo   [2] TTC-2390 ECU
set /p "ECU_CHOICE=Choice (1 or 2): "
if "%ECU_CHOICE%"=="1" (
    set "HEADER=0x0020040D"
    set "ECU_NAME=TTC-2038"
) else if "%ECU_CHOICE%"=="2" (
    set "HEADER=0x00200C0D"
    set "ECU_NAME=TTC-2390"
) else (
    echo Invalid choice.
    goto choose_ecu
)

set /a SUCCESS=0,FAIL=0
for %%F in ("%JSON_DIR%\*.json") do (
    set "INPUT_JSON=%%~fF"
    set "OUTPUT_HEX=%OUTPUT_DIR%\%%~nF_!ECU_NAME!.hex"
    echo.
    echo Processing %%~nxF
    if /I "!ECU_NAME!"=="TTC-2390" (
        powershell.exe -NoProfile -File "%BASE%Set-BrblCanIds.ps1" -JsonPath "!INPUT_JSON!"
        if errorlevel 1 goto fail
    )
    "%BASE%Tools\GenBRBL.exe" -h !HEADER! -v 5.4.0 -t "%BASE%Tools\targets.xml" -k "%BASE%Tools\public.key" -o "!OUTPUT_HEX!" -i "!INPUT_JSON!"
    if errorlevel 1 (
        echo ERROR: HEX generation failed for %%~nxF
        set /a FAIL+=1
    ) else (
        echo HEX OK: !OUTPUT_HEX!
        powershell.exe -NoProfile -NonInteractive -File "%BASE%Encrypt_BRBL_Json.ps1" -JsonPath "!INPUT_JSON!" -CertDir "%CERT_DIR%" -OutputDir "%OUTPUT_DIR%"
        if errorlevel 1 (
            echo ERROR: JSON encryption failed for %%~nxF
            set /a FAIL+=1
        ) else (
            set /a SUCCESS+=1
        )
    )
)
echo.
echo ==========================================
echo Success: !SUCCESS!   Failed: !FAIL!
echo Output : %OUTPUT_DIR%
echo ==========================================
if not "!FAIL!"=="0" goto fail
pause
exit /b 0

:fail
echo Build failed. Read errors above.
pause
exit /b 1
