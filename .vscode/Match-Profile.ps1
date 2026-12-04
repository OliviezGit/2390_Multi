<#
.SYNOPSIS
    Partage la lecture du profil Make entre selection, analyses et commandes CLI.
.DESCRIPTION
    Charger ce fichier par dot-sourcing depuis Match.ps1 ou Analyze.ps1.
    Les Makefiles fournisseur restent la source des includes, macros et outils.
    Seule Update-MatchEditorProfile ecrit les configurations de l'editeur ;
    aucune fonction ne lance de generation PDT, de compilation ou de nettoyage.
#>
function Get-MatchMakeArguments {
    <#
    .SYNOPSIS
        Retourne un tableau d'arguments Make pour TTC2390 et le profil demande.
    .PARAMETER Mode
        PC pour la simulation MinGW ; HW pour le firmware HighTec TriCore.
    .PARAMETER Configuration
        Debug utilise RELEASE=NO et Release utilise RELEASE=YES.
        Les options DEBUG_INFO et COMP_OPT_LEVEL pilotent le Makefile HW.
    #>
    param([string]$Mode, [string]$Configuration)
    $flavour = if ($Mode -eq 'HW') { 'Hw' } else { 'Pc' }
    $arguments = @('-f', "env/cenTtc2xxx/$flavour/main_cen_ttc2xxx_$($Mode.ToLower()).mk",
        'ECU_TYPE=TTC2390', "RELEASE=$(if ($Configuration -eq 'Release') {'YES'} else {'NO'})")
    if ($Mode -eq 'HW') {
        $arguments += @("DEBUG_INFO=$(if ($Configuration -eq 'Debug') {'YES'} else {'NO'})",
            "COMP_OPT_LEVEL=$(if ($Configuration -eq 'Debug') {'O0'} else {'O3'})")
    }
    return $arguments
}

function Get-MatchProfile {
    <#
    .SYNOPSIS
        Lit les variables du vrai Makefile via la cible vscode-analysis.
    .PARAMETER FirmwareRoot
        Chemin absolu du dossier C0_C ; les includes Make lui sont relatifs.
    .OUTPUTS
        Profil contenant Includes (-I), Defines (-D/-U), Flags, LintRules, Compiler et ForcedInclude.
        Les options gardent leur prefixe pour etre reutilisees par les analyseurs.
    #>
    param([string]$FirmwareRoot, [string]$Mode, [string]$Configuration, [switch]$EnableLintRules)
    Push-Location -LiteralPath $FirmwareRoot
    try {
        $arguments = @(Get-MatchMakeArguments $Mode $Configuration) + @('-s', '-f', '../.vscode/analysis.mk', 'vscode-analysis')
        if ($EnableLintRules) { $arguments += 'LINT_CHECK=YES' }
        $output = @(& ./env/_com/make.exe @arguments)
        if ($LASTEXITCODE -ne 0) { throw 'Lecture du profil MATCH impossible.' }
        function Read-Export([string]$Name) {
            # Une valeur absente ou dupliquee indique un export Make inexploitable.
            $prefix = "MATCH_$Name="
            $lines = @($output | Where-Object { $_.StartsWith($prefix) })
            if ($lines.Count -ne 1) { throw "Profil MATCH incomplet : $Name" }
            return $lines[0].Substring($prefix.Length)
        }
        $flavour = if ($Mode -eq 'HW') { 'Hw' } else { 'Pc' }
        $compiler = (Read-Export 'COMPILER').Trim('"')
        # Make peut omettre le suffixe Windows ; Test-Path exige le vrai nom du fichier.
        if (!$compiler.EndsWith('.exe')) { $compiler += '.exe' }
        [PSCustomObject]@{
            Includes = @([regex]::Matches((Read-Export 'INCLUDES'), '-I(?:"[^"]+"|\S+)') | ForEach-Object { $_.Value })
            Defines = @([regex]::Matches((Read-Export 'FLAGS'), '-[DU](?:"[^"]+"|\S+)') | ForEach-Object { $_.Value })
            Flags = Read-Export 'FLAGS'
            LintRules = @([regex]::Matches((Read-Export 'LINT_RULE'), '(?:[^\s"]|"[^"]*")+') | ForEach-Object { $_.Value })
            LintProgram = Read-Export 'LINT_PROGRAM'
            LintPlus = Read-Export 'LINT_PLUS'
            Compiler = $compiler
            # Preinclure le .ach cible evite de dependre du dernier autoconfig.h genere.
            ForcedInclude = Join-Path $FirmwareRoot "env/cenTtc2xxx/$flavour/_setting/cen_ttc2390_$($Mode.ToLower())_autoconfig.ach"
        }
    } finally { Pop-Location }
}

function Update-MatchEditorProfile {
    <#
    .SYNOPSIS
        Regenere les profils IntelliSense App01 et App02 pour la selection demandee.
    .DESCRIPTION
        Reecrit uniquement c_cpp_properties.json.
        Les autres reglages du dossier sont conserves. Les chemins absents sont omis
        de l'editeur ; un compilateur absent produit un avertissement et un chemin vide.
        Ce repli ne remplace pas le compilateur requis pour le build HW.
    #>
    param([string]$FirmwareRoot, [string]$Mode, [string]$Configuration)
    $profile = Get-MatchProfile $FirmwareRoot $Mode $Configuration
    $repositoryRoot = Split-Path -Parent $FirmwareRoot
    $compilerAvailable = Test-Path -LiteralPath $profile.Compiler -PathType Leaf
    $includes = @($profile.Includes | ForEach-Object {
        $directory = $_.Substring(2).Trim('"').Replace('\','/')
        $absolute = [IO.Path]::IsPathRooted($directory)
        $resolved = if ($absolute) { $directory } else { Join-Path $FirmwareRoot $directory }
        # HighTec peut etre absent sur un poste de simulation PC.
        # Conserver les includes Make pour le build, mais pas les chemins absents dans l'editeur.
        if (Test-Path -LiteralPath $resolved -PathType Container) {
            if ($absolute) { $directory }
            else { '${workspaceFolder}/C0_C/' + ($directory -replace '^\./', '') }
        }
    } | Select-Object -Unique)
    $defines = @($profile.Defines | Where-Object { $_.StartsWith('-D') } | ForEach-Object { $_.Substring(2).Trim('"') })
    $forced = $profile.ForcedInclude.Substring($repositoryRoot.Length + 1).Replace('\','/')
    # Le modele x86 convient au PC 32 bits ; pour TriCore il reste approximatif.
    $configurationObject = [ordered]@{
        compilerPath = $(if ($compilerAvailable) { $profile.Compiler.Replace('\','/') } else { '' })
        intelliSenseMode = 'windows-gcc-x86'
        cStandard = 'c99'
        cppStandard = 'c++14'
        defines = $defines
        forcedInclude = @('${workspaceFolder}/' + $forced)
    }
    # Les bibliotheques PC sont compilees avec des enums courtes : aligner IntelliSense.
    if ($Mode -eq 'PC') { $configurationObject.compilerArgs = @('-fshort-enums') }
    $configurations = foreach ($app in @('App01', 'App02')) {
        $editorProfile = [ordered]@{name = "MATCH $Mode / $Configuration / $app"}
        $editorProfile += $configurationObject
        # Chaque tache doit resoudre ses propres en-tetes generes, notamment App_Db.h.
        $editorProfile.includePath = @($includes | Where-Object {
            $_ -match "/src/apps/$app(/|$)" -or $_ -notmatch '/src/apps/(App01|App02)(/|$)'
        })
        $editorProfile
    }
    @{version = 4; configurations = @($configurations)} | ConvertTo-Json -Depth 6 |
        Set-Content -LiteralPath (Join-Path $repositoryRoot '.vscode/c_cpp_properties.json') -Encoding UTF8
    if (!$compilerAvailable) { Write-Warning "IntelliSense $Mode : compilateur absent ($($profile.Compiler)); modele GCC 32 bits approximatif seulement." }
}
