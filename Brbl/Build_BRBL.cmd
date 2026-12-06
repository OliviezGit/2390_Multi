@echo off
REM Build_BRBL.cmd
REM Propose de creer un JSON depuis le modele fournisseur, puis lance GenBRBL.
REM Entrees : template fournisseur, JSON de Output\customjson, cible et version du bootloader.
REM Sorties : JSON personnalise, fichiers HEX et rapport GenBRBL dans Output.
setlocal EnableExtensions EnableDelayedExpansion
REM BRBL build: interactive custom JSON creation + HEX generation.
REM Custom JSONs are stored in Output\customjson, HEX files in Output.
set "BASE=%~dp0"
set "BRBL_DIR=%BASE%brbl_Source\Bin\BrandingBlock"
set "TOOLS_DIR=%BRBL_DIR%\Tools"
set "TEMPLATE=%BRBL_DIR%\Template\Brbl.json"
set "OUTPUT_DIR=%BASE%Output"
set "JSON_DIR=%OUTPUT_DIR%\customjson"
set "SCRIPTS_DIR=%BASE%Scripts"

for %%F in ("%TOOLS_DIR%\GenBRBL.exe" "%TOOLS_DIR%\targets.xml" "%TOOLS_DIR%\public.key" "%TEMPLATE%" "%SCRIPTS_DIR%\New-BrblCustomJson.ps1" "%SCRIPTS_DIR%\Get-BrblPn.ps1") do (
    if not exist "%%~fF" (
        echo ERROR: Missing %%~fF
        goto fail
    )
)
if not exist "%OUTPUT_DIR%" mkdir "%OUTPUT_DIR%"
if not exist "%JSON_DIR%" mkdir "%JSON_DIR%"

echo ==========================================
echo              BRBL BUILD TOOL
echo ==========================================

echo.
set "CREATE_CHOICE=O"
set /p "CREATE_CHOICE=Creer un nouveau JSON personnalise ? (O/N) [O]: "
if /I "!CREATE_CHOICE!"=="N" goto check_json
powershell.exe -NoProfile -ExecutionPolicy Bypass -File "%SCRIPTS_DIR%\New-BrblCustomJson.ps1" -TemplatePath "%TEMPLATE%" -OutputDir "%JSON_DIR%"
if errorlevel 1 (
    echo ERROR: Creation du JSON echouee.
    goto fail
)

:check_json
if not exist "%JSON_DIR%\*.json" (
    echo ERROR: No JSON files in "%JSON_DIR%"
    goto fail
)

:choose_ecu
echo.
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

echo.
set "BL_VERSION=5.0.0"
set /p "BL_VERSION=Version du bootloader (x.y.z, max supporte par GenBRBL: 5.0.0) [5.0.0]: "

set /a SUCCESS=0,FAIL=0
REM GenBRBL ecrit son journal GenBRBL.html dans le repertoire courant.
pushd "%OUTPUT_DIR%"
for %%F in ("%JSON_DIR%\*.json") do (
    set "INPUT_JSON=%%~fF"
    echo.
    echo Processing %%~nxF
    REM Utilise le DID 0xFE02 pour nommer le HEX quand le PN est disponible.
    set "PN="
    for /f "usebackq delims=" %%P in (`powershell.exe -NoProfile -ExecutionPolicy Bypass -File "%SCRIPTS_DIR%\Get-BrblPn.ps1" -JsonPath "!INPUT_JSON!"`) do set "PN=%%P"
    if defined PN (
        set "OUTPUT_HEX=%OUTPUT_DIR%\BRBL.!PN!.hex"
    ) else (
        echo WARNING: DID PN 0xFE02 absent de %%~nxF, nom de repli utilise.
        set "OUTPUT_HEX=%OUTPUT_DIR%\%%~nF_!ECU_NAME!.hex"
    )
    "%TOOLS_DIR%\GenBRBL.exe" -h !HEADER! -v !BL_VERSION! -t "%TOOLS_DIR%\targets.xml" -k "%TOOLS_DIR%\public.key" -o "!OUTPUT_HEX!" -i "!INPUT_JSON!"
    if errorlevel 1 (
        echo ERROR: HEX generation failed for %%~nxF
        set /a FAIL+=1
    ) else (
        echo HEX OK: !OUTPUT_HEX!
        set /a SUCCESS+=1
    )
)
popd
echo.
echo ==========================================
echo Success: !SUCCESS!   Failed: !FAIL!
echo JSON   : %JSON_DIR%
echo HEX    : %OUTPUT_DIR%
echo ==========================================
if not "!FAIL!"=="0" goto fail
pause
exit /b 0

:fail
echo Build failed. Read errors above.
pause
exit /b 1
