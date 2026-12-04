"""Verifie l'orchestration VS Code/MATCH et le cycle d'arret LIN avec un pilote simule.

Usage : python .vscode/Test-Toolchain.py

Prerequis : Python, Windows PowerShell, Make et MinGW du SDK MATCH.
HighTec n'est pas necessaire : les profils HW sont lus sans compiler pour TriCore.
Les sondes temporaires restent sous .vscode/.cache/toolchain-tests. La suite lit
le profil selectionne sans changer la cible ni regenerer les fichiers fournisseur.
Un outil facultatif absent peut produire un test ignore ; ce n'est pas une
validation de cet outil. Les erreurs de commande sont conservees dans les assertions.
"""
import json
import os
import re
from pathlib import Path
import shutil
import subprocess
import tempfile
import unittest

ROOT = Path(__file__).resolve().parents[1]
# Les chemins partent du fichier, pour permettre un lancement depuis tout dossier.
CACHE = ROOT / ".vscode/.cache/toolchain-tests"
CACHE.mkdir(parents=True, exist_ok=True)


def run(command, **kwargs):
    """Execute sans shell, capture les sorties et limite chaque commande a 60 s.

    Le code de retour reste a examiner par l'appelant : plusieurs tests ajoutent
    leurs propres messages d'erreur. cwd peut remplacer la racine du depot.
    """
    return subprocess.run([str(arg) for arg in command], cwd=kwargs.pop('cwd', ROOT), capture_output=True,
                          encoding="utf-8", errors="replace", timeout=60, **kwargs)


def powershell(script, *args):
    """Lance une sonde sans profil utilisateur ni changement de strategie persistant."""
    return run(["powershell.exe", "-NoProfile", "-ExecutionPolicy", "Bypass", "-File", script, *args])


class ToolchainTests(unittest.TestCase):
    """Compare l'orchestration VS Code aux profils exportes par les vrais Makefiles."""

    @classmethod
    def setUpClass(cls):
        """Lit une fois les quatre profils et partage les sondes temporaires entre tests."""
        cls.temp = tempfile.TemporaryDirectory(dir=CACHE)
        cls.work = Path(cls.temp.name)
        probe = cls.work / "profiles.ps1"
        # La cible analysis.mk exporte les variables Make sans appeler all ou clean.
        probe.write_text(r'''
param([string]$RepositoryRoot)
$ErrorActionPreference = 'Stop'
. (Join-Path $RepositoryRoot '.vscode/Match-Profile.ps1')
$profiles = foreach ($mode in @('PC','HW')) {
    foreach ($configuration in @('Debug','Release')) {
        $profile = Get-MatchProfile (Join-Path $RepositoryRoot 'C0_C') $mode $configuration
        @{Mode=$mode; Configuration=$configuration; Profile=$profile}
    }
}
$profiles | ConvertTo-Json -Depth 6
''', encoding="ascii")
        result = powershell(probe, ROOT)
        if result.returncode:
            raise RuntimeError(result.stdout + result.stderr)
        cls.profiles = json.loads(result.stdout)

    @classmethod
    def tearDownClass(cls):
        """Supprime seulement le repertoire temporaire cree pour cette execution."""
        cls.temp.cleanup()

    def test_powershell_syntax(self):
        """Fait analyser les scripts par PowerShell sans executer leur contenu."""
        probe = self.work / "syntax.ps1"
        probe.write_text(r'''
param([string]$RepositoryRoot)
$failed = $false
Get-ChildItem (Join-Path $RepositoryRoot '.vscode') -Filter '*.ps1' | ForEach-Object {
    $parseErrors = $null
    [void][System.Management.Automation.Language.Parser]::ParseFile($_.FullName, [ref]$null, [ref]$parseErrors)
    if ($parseErrors) { $parseErrors; $failed = $true }
}
if ($failed) { exit 1 }
''', encoding="ascii")
        result = powershell(probe, ROOT)
        self.assertEqual(result.returncode, 0, result.stdout + result.stderr)

    def test_tasks_and_debug_profile(self):
        """Verifie les references de taches et le raccordement du debug PC a GDB."""
        tasks = json.loads((ROOT / ".vscode/tasks.json").read_text(encoding="utf-8-sig"))["tasks"]
        labels = [task["label"] for task in tasks]
        self.assertEqual(len(labels), len(set(labels)))
        for task in tasks:
            args = task.get("args", [])
            for arg in args:
                if isinstance(arg, str) and arg.startswith("${workspaceFolder}/"):
                    self.assertTrue((ROOT / arg.removeprefix("${workspaceFolder}/")).is_file(), arg)
            if task["label"] == "TTC: Debug HW":
                self.assertIn("HW", args)
        launch = json.loads((ROOT / ".vscode/launch.json").read_text())["configurations"][0]
        self.assertEqual(launch["MIMode"], "gdb")
        self.assertTrue(Path(launch["miDebuggerPath"]).is_file())
        self.assertTrue(launch["program"].endswith("TTC2390/TTC2390.exe"))
        self.assertEqual(launch["preLaunchTask"], "TTC: Build PC Debug")
        self.assertIn(launch["preLaunchTask"], labels)
        for task in tasks:
            if task["label"].startswith(("TTC: Build ", "TTC: Clean ")):
                self.assertIn("ECU_TYPE=TTC2390", task.get("args", []), task["label"])
        simulation = next(task for task in tasks if task["label"] == "TTC: Run Simulation")
        self.assertTrue(simulation["command"].endswith("TTC2390/TTC2390.exe"))

    def test_all_native_make_profiles(self):
        """Controle l'optimisation et la presence du fichier .ach pour chaque profil."""
        self.assertEqual(len(self.profiles), 4)
        for entry in self.profiles:
            with self.subTest(mode=entry["Mode"], configuration=entry["Configuration"]):
                flags = entry["Profile"]["Flags"].split()
                expected = "-O0"
                if entry["Mode"] == "HW":
                    expected = "-Og" if entry["Configuration"] == "Debug" else "-O3"
                self.assertEqual([flag for flag in flags if flag.startswith("-O")], [expected])
                self.assertTrue(Path(entry["Profile"]["ForcedInclude"]).is_file())

    def test_editor_profile_matches_selection(self):
        """Detecte un profil IntelliSense obsolete apres un changement de cible."""
        selection = json.loads((ROOT / '.vscode/match-selection.json').read_text(encoding='utf-8-sig'))
        entry = next(entry for entry in self.profiles
                     if entry['Mode'] == selection['Mode'] and entry['Configuration'] == selection['Configuration'])
        profile = entry['Profile']
        configurations = json.loads((ROOT / '.vscode/c_cpp_properties.json').read_text(encoding='utf-8-sig'))['configurations']
        self.assertEqual(len(configurations), 2)
        compiler = Path(profile['Compiler'])
        # Un compilateur absent impose le repli explicite, pas un chemin invalide.
        expected_compiler = compiler.as_posix() if compiler.is_file() else ''
        expected_includes = []
        # Reconstituer les includes depuis Make, en conservant leur ordre de recherche.
        for include in profile['Includes']:
            directory = include[2:].strip('"').replace('\\', '/')
            if not Path(directory).is_absolute():
                directory = '${workspaceFolder}/C0_C/' + directory.removeprefix('./')
            resolved = directory.replace('${workspaceFolder}', ROOT.as_posix())
            if Path(resolved).is_dir() and directory not in expected_includes:
                expected_includes.append(directory)
        profile_defines = [define[2:].strip('"') for define in profile['Defines']
                           if define.startswith('-D') and not define.startswith('-D_TTC_BUILD_DATE_')]
        forced = '${workspaceFolder}/' + Path(profile['ForcedInclude']).relative_to(ROOT).as_posix()
        for editor, app, other in zip(configurations, ('App01', 'App02'), ('App02', 'App01')):
            with self.subTest(app=app):
                self.assertEqual(editor['name'], f"MATCH {entry['Mode']} / {entry['Configuration']} / {app}")
                self.assertEqual(os.path.normcase(editor['compilerPath']), os.path.normcase(expected_compiler))
                self.assertEqual(editor['includePath'], [
                    directory for directory in expected_includes
                    if not directory.endswith(f"/src/apps/{other}") and f"/src/apps/{other}/" not in directory
                ])
                self.assertIn(f'${{workspaceFolder}}/C0_C/src/apps/{app}/AUTO_CEN_TTC2390', editor['includePath'])
                editor_defines = [define for define in editor['defines']
                                  if not define.startswith('_TTC_BUILD_DATE_')]
                self.assertEqual(editor_defines, profile_defines)
                self.assertEqual(editor['forcedInclude'], [forced])
                if entry['Mode'] == 'PC':
                    self.assertEqual(editor['compilerArgs'], ['-fshort-enums'])
                else:
                    self.assertNotIn('compilerArgs', editor)

    def test_cppcheck_removed_from_configuration(self):
        """Bloque Cppcheck dans la configuration de dossier disponible."""
        name = '.vscode/settings.json'
        settings = json.loads((ROOT / name).read_text(encoding='utf-8-sig'))
        self.assertIs(settings.pop('cppcheck-official.enable', None), False, name)
        self.assertNotIn('cppcheck', json.dumps(settings).lower())
        for name in ('.vscode/tasks.json', '.vscode/extensions.json'):
            self.assertNotIn('cppcheck', (ROOT / name).read_text(encoding='utf-8-sig').lower())

    def test_target_macros_do_not_depend_on_generated_autoconfig(self):
        """Pretraite chaque .ach et verifie que PC et HW restent mutuellement exclusifs.

        MinGW sert ici uniquement de preprocesseur pour lire les macros du .ach HW ;
        ce controle ne valide ni la compilation TriCore ni son ABI.
        """
        gcc = next(entry["Profile"]["Compiler"] for entry in self.profiles if entry["Mode"] == "PC")
        for entry in self.profiles:
            with self.subTest(mode=entry["Mode"], configuration=entry["Configuration"]):
                result = run([gcc, "-dM", "-E", "-x", "c", "-include", entry["Profile"]["ForcedInclude"], "NUL"])
                self.assertEqual(result.returncode, 0, result.stderr)
                other = "PC" if entry["Mode"] == "HW" else "HW"
                self.assertIn("#define COMPILER_SWITCH_TAR_" + entry["Mode"], result.stdout)
                self.assertNotIn("#define COMPILER_SWITCH_TAR_" + other, result.stdout)

    def test_plans_leave_generated_files_unchanged(self):
        """Compare les fichiers generes octet par octet apres les commandes -Plan."""
        files = [ROOT / "C0_C" / name for name in (
            "src/autoconfig.h", "env/cenTtc2xxx/Pc/sub_cen_ttc2xxx_pc.mk",
            "env/cenTtc2xxx/Pc/sub_cen_ttc2xxx_obj_pc.txt")]
        before = [(file.exists(), file.read_bytes() if file.exists() else None) for file in files]
        for entry in self.profiles:
            result = powershell(ROOT / ".vscode/Match.ps1", "-Action", "Build", "-Mode", entry["Mode"],
                                "-Configuration", entry["Configuration"], "-Plan")
            self.assertEqual(result.returncode, 0, result.stderr)
            self.assertNotIn(" clean", result.stdout)
            self.assertIn(" all", result.stdout)
            self.assertIn("ECU_TYPE=TTC2390", result.stdout.split())
            release = "YES" if entry["Configuration"] == "Release" else "NO"
            self.assertIn(f"RELEASE={release}", result.stdout.split())
        after = [(file.exists(), file.read_bytes() if file.exists() else None) for file in files]
        self.assertEqual(before, after)

    def test_lint_plans_follow_both_targets(self):
        """Compare la commande VS Code aux appels lint_app/lint_core natifs MultiC."""
        files = [ROOT / 'C0_C' / name for name in (
            'env/project.mk', 'src/autoconfig.h',
            'env/cenTtc2xxx/Pc/sub_cen_ttc2xxx_pc.mk',
            'env/cenTtc2xxx/Hw/sub_cen_ttc2xxx_hw.mk',
            '_debug/analysis/PC-lint.txt')]
        before = [(file.exists(), file.read_bytes() if file.exists() else None) for file in files]
        for entry in self.profiles:
            mode, configuration = entry['Mode'], entry['Configuration']
            with self.subTest(mode=mode, configuration=configuration):
                main = f'env/cenTtc2xxx/{mode.title()}/main_cen_ttc2xxx_{mode.lower()}.mk'
                content = (ROOT / 'C0_C' / main).read_text()
                block = re.search(r'^ifeq \(\$\(LINT_CHECK\),YES\)[^\n]*\n(.*?)^else[ \t]*$',
                                  content, re.MULTILINE | re.DOTALL)
                self.assertIsNotNone(block)
                probe = self.work / 'native-multic-lint.mk'
                probe.write_text('.PHONY: native-lint-probe\nnative-lint-probe:\n' + block[1], encoding='ascii')
                native = run([ROOT / 'C0_C/env/_com/make.exe', '-n', '-f', main,
                              '-f', probe.as_posix(), 'ECU_TYPE=TTC2390', 'LINT_CHECK=YES',
                              'native-lint-probe'], cwd=ROOT / 'C0_C')
                self.assertEqual(native.returncode, 0, native.stdout + native.stderr)
                result = powershell(ROOT / '.vscode/Match.ps1', '-Action', 'Lint',
                                    '-Mode', mode, '-Configuration', configuration, '-Plan')
                self.assertEqual(result.returncode, 0, result.stdout + result.stderr)
                self.assertIn('Profil ' + mode + ' / ' + configuration, result.stdout)
                self.assertEqual(result.stdout.splitlines()[1:], native.stdout.splitlines())
                for expected in ('hy_co-gcc.lnt', 'App01', 'App02', 'SysCode.c'):
                    self.assertIn(expected, result.stdout)
                for removed in ('au-misra', 'gcc-macros.h', 'pclint-project.lnt'):
                    self.assertNotIn(removed, result.stdout)
        after = [(file.exists(), file.read_bytes() if file.exists() else None) for file in files]
        self.assertEqual(before, after)

    def test_lint_keeps_one_report_and_native_exit_code(self):
        """Un rapport unique garde stdout/stderr et remplace le resultat precedent."""
        fixture = self.work / 'report-fixture'
        scripts = fixture / '.vscode'
        make_dir = fixture / 'C0_C/env/_com'
        scripts.mkdir(parents=True)
        make_dir.mkdir(parents=True)
        shutil.copyfile(ROOT / '.vscode/Analyze.ps1', scripts / 'Analyze.ps1')
        (scripts / 'Match-Profile.ps1').write_text(
            'function Get-MatchMakeArguments { param($Mode, $Configuration) @($Mode, $Configuration) }',
            encoding='ascii')
        mock = fixture / 'make.c'
        # PowerShell ne garantit aucun ordre entre stdout et stderr. Le marqueur
        # et le diagnostic doivent partager le flux du scenario d'echec.
        mock.write_text(r'''
#include <stdio.h>
#include <string.h>

int main(int argc, char **argv)
{
    if (argc < 3) {
        return 99;
    }

    const int release = strcmp(argv[2], "Release") == 0;
    fputs("Run lint/hyparser for App App01\n", release ? stderr : stdout);
    puts("PC-lint for C/C++ (NT) Vers. 9.00L, Copyright Gimpel");
    if (release) {
        fputs("src/apps/App01/AppCode.c  15  Error 10: native error\n", stderr);
        fputs("native diagnostic detail\n", stderr);
        return 7;
    }
    if (strcmp(argv[1], "PC") == 0) {
        puts("src/apps/App01/AppCode.c  16  Warning 534: native warning");
    }
    puts("Run lint/hyparser for App App02");
    puts("PC-lint for C/C++ (NT) Vers. 9.00L, Copyright Gimpel");
    puts("Run lint for system files");
    puts("PC-lint for C/C++ (NT) Vers. 9.00L, Copyright Gimpel");
    return 0;
}
''', encoding='ascii')
        gcc = next(entry['Profile']['Compiler'] for entry in self.profiles if entry['Mode'] == 'PC')
        built = run([gcc, '-std=c99', '-Wall', '-Wextra', '-Werror', mock, '-o', make_dir / 'make.exe'])
        self.assertEqual(built.returncode, 0, built.stdout + built.stderr)
        report_dir = fixture / 'C0_C/_debug/analysis'
        report_path = report_dir / 'PC-lint.txt'
        planned = powershell(scripts / 'Analyze.ps1', '-Mode', 'HW', '-Configuration', 'Debug', '-Plan')
        self.assertEqual(planned.returncode, 0, planned.stdout + planned.stderr)
        self.assertFalse(report_dir.exists())
        for mode, configuration, code in (('HW', 'Release', 7), ('PC', 'Debug', 0), ('HW', 'Debug', 0)):
            result = powershell(scripts / 'Analyze.ps1', '-Mode', mode, '-Configuration', configuration)
            self.assertEqual(result.returncode, code, result.stdout + result.stderr)
            content = report_path.read_text(encoding='utf-8-sig')
            self.assertIn(f'Profil : {mode} / {configuration}', content)
            self.assertIn('(Paris)', content)
            self.assertNotIn('Copyright', content)
            self.assertNotIn('Run lint', content)
            self.assertIn('PC-lint for C/C++', result.stdout)
            self.assertEqual(list(report_dir.iterdir()), [report_path])
            if code:
                self.assertIn("Echec de l'analyse (code Make 7)", content)
                self.assertIn('1 erreur(s), 0 avertissement(s)', content)
                self.assertIn('[App01]', content)
                self.assertIn('native error', content)
                self.assertIn('native diagnostic detail', content)
                self.assertNotIn('App02', content)
                self.assertNotIn('aucun diagnostic', content)
            elif mode == 'PC':
                self.assertIn('Avertissements signales', content)
                self.assertIn('0 erreur(s), 1 avertissement(s)', content)
                self.assertIn('native warning', content)
                self.assertNotIn('native error', content)
            else:
                self.assertIn('Analyse terminee, aucun diagnostic signale', content)
                self.assertIn('App01, App02, systeme', content)
                self.assertNotIn('Messages :', content)
                self.assertNotIn('Release', content)
                self.assertNotIn('native warning', content)
                self.assertNotIn('Code Make : 0', content)

    def test_lint_native_diagnostic_matcher(self):
        """Les diagnostics natifs de PC-lint restent visibles dans VS Code."""
        tasks = json.loads((ROOT / '.vscode/tasks.json').read_text())['tasks']
        matcher = next(task for task in tasks if task['label'] == 'TTC: Lint')['problemMatcher']
        for severity in ('Error', 'Warning', 'Info', 'Note'):
            line = rf'src\apps\App01\AppCode.c  15  {severity} 10: Native diagnostic'
            match = re.fullmatch(matcher['pattern']['regexp'], line)
            self.assertIsNotNone(match)
            self.assertEqual(match.group(matcher['pattern']['file']), r'src\apps\App01\AppCode.c')
            self.assertEqual(match.group(matcher['pattern']['severity']), severity)

    def test_lint_defaults_to_match_selection(self):
        """Un appel direct conserve la selection, y compris avec Scope All historique."""
        selection = json.loads((ROOT / '.vscode/match-selection.json').read_text(encoding='utf-8-sig'))
        expected = powershell(ROOT / '.vscode/Match.ps1', '-Action', 'Lint',
                              '-Mode', selection['Mode'], '-Configuration', selection['Configuration'], '-Plan')
        for args in ((), ('-Scope', 'All')):
            result = powershell(ROOT / '.vscode/Analyze.ps1', *args, '-Plan')
            self.assertEqual(result.returncode, 0, result.stdout + result.stderr)
            self.assertEqual(result.stdout, expected.stdout)

    def test_native_build_and_clean_tasks(self):
        """Compare les commandes des taches au plan CLI, sans lancer de compilation."""
        tasks = {task['label']: task for task in json.loads((ROOT / '.vscode/tasks.json').read_text())['tasks']}
        # Lire la valeur effective apres inclusion de project.mk, sans lancer all.
        probe = self.work / 'release-mode.mk'
        probe.write_text('.PHONY: vscode-release-mode\nvscode-release-mode:\n'
                         '\t$(info MATCH_RELEASE=$(RELEASE))\n'
                         '\t@echo MATCH_RELEASE_READY\n', encoding='ascii')
        for mode in ('PC', 'HW'):
            for configuration in ('Debug', 'Release'):
                task = tasks[f'TTC: Build {mode} {configuration}']
                self.assertEqual(task['type'], 'process')
                self.assertEqual(task['command'], '${workspaceFolder}/C0_C/env/_com/make.exe')
                self.assertEqual(task['options']['cwd'], '${workspaceFolder}/C0_C')
                self.assertEqual(task['args'][-1], 'all')
                self.assertNotIn('clean', task['args'])
                release = 'YES' if configuration == 'Release' else 'NO'
                self.assertEqual([arg for arg in task['args'] if arg.startswith('RELEASE=')],
                                 [f'RELEASE={release}'])
                native = run([ROOT / 'C0_C/env/_com/make.exe', *task['args'][:-1],
                              '-s', '-f', probe.as_posix(), 'vscode-release-mode'], cwd=ROOT / 'C0_C')
                self.assertEqual(native.returncode, 0, native.stdout + native.stderr)
                self.assertIn(f'MATCH_RELEASE={release}', native.stdout.splitlines())
                expected = powershell(ROOT / '.vscode/Match.ps1', '-Action', 'Build', '-Mode', mode,
                                      '-Configuration', configuration, '-Plan')
                self.assertEqual(expected.returncode, 0, expected.stderr)
                for arg in task['args']:
                    self.assertIn(arg, expected.stdout)
                if mode == 'PC':
                    for override in ('CFLAGS=', 'CC_FLAGS=', 'COMP_OPT_LEVEL=', 'DEBUG_INFO='):
                        self.assertFalse(any(arg.startswith(override) for arg in task['args']))
                        self.assertNotIn(override, expected.stdout)
            task = tasks[f'TTC: Clean {mode}']
            self.assertEqual(task['args'][-3:], ['-f', '../.vscode/clean.mk', 'vscode-clean'])
            expected = powershell(ROOT / '.vscode/Match.ps1', '-Action', 'Clean', '-Mode', mode, '-Plan')
            self.assertEqual(expected.returncode, 0, expected.stderr)
            self.assertNotIn(' all', expected.stdout)
            self.assertIn('../.vscode/clean.mk', expected.stdout)
            self.assertIn('vscode-clean', expected.stdout)

    def test_clean_removes_lint_report(self):
        """Le complement VS Code efface le rapport seulement apres le clean natif."""
        report = self.work / '_debug/analysis/PC-lint.txt'
        report.parent.mkdir(parents=True)
        report.write_text('diagnostic obsolete', encoding='utf-8')
        makefile = self.work / 'clean-probe.mk'
        makefile.write_text('.PHONY: clean\nclean:\n\t@echo CLEAN_NATIVE_OK\n', encoding='ascii')
        command = [ROOT / 'C0_C/env/_com/make.exe', '-f', makefile,
                   '-f', ROOT / '.vscode/clean.mk',
                   f'ROOT_PATH={self.work.as_posix()}', 'vscode-clean']
        for report_exists in (True, False):
            with self.subTest(report_exists=report_exists):
                self.assertEqual(report.exists(), report_exists)
                result = run(command, cwd=ROOT / 'C0_C')
                self.assertEqual(result.returncode, 0, result.stdout + result.stderr)
                self.assertIn('CLEAN_NATIVE_OK', result.stdout)
                self.assertFalse(report.exists())

    def test_extension(self):
        """Execute les regressions Node avec un hote VS Code simule, hors interface."""
        node = shutil.which("node")
        env = os.environ.copy()
        if not node:
            # Code.exe peut servir d'interpreteur Node sans ouvrir de fenetre VS Code.
            code = shutil.which("code.cmd")
            if code:
                candidate = Path(code).resolve().parent.parent / "Code.exe"
                if candidate.is_file():
                    node = candidate
                    env["ELECTRON_RUN_AS_NODE"] = "1"
        if not node:
            self.skipTest("Node absent; installer Node ou rendre code.cmd accessible")
        tests = sorted((ROOT / ".vscode/match-ttc-2xxxx/test").glob("*.test.js"))
        self.assertTrue(tests)
        result = run([node, "--test", *tests], env=env, cwd=CACHE)
        self.assertEqual(result.returncode, 0, result.stdout + result.stderr)

    def test_lin_shutdown(self):
        """Compile les sources LIN d'App01 avec les doublures MATCH, puis execute les scenarios."""
        profile = next(entry["Profile"] for entry in self.profiles
                       if entry["Mode"] == "PC" and entry["Configuration"] == "Debug")
        includes = [option for option in profile["Includes"] if "/src/apps/App02" not in option]
        lin_sources = sorted((ROOT / "C0_C/src/apps/App01/Lin").glob("*.c"))
        self.assertTrue(lin_sources)
        executable = self.work / "LinShutdownTest.exe"
        compiled = run([profile["Compiler"], "-std=c11", "-Wall", "-Wextra", "-Werror",
                        "-fshort-enums", "-Wno-attributes", "-DMODE_CUNIT_TESTS",
                        *profile["Defines"], *includes, "-include", profile["ForcedInclude"],
                        ROOT / "tests/LinShutdownTest.c", *lin_sources, "-o", executable],
                       cwd=ROOT / "C0_C")
        self.assertEqual(compiled.returncode, 0, compiled.stdout + compiled.stderr)
        result = run([executable], cwd=self.work)
        self.assertEqual(result.returncode, 0, result.stdout + result.stderr)
        self.assertIn("LIN App01 shutdown regressions passed", result.stdout)

if __name__ == "__main__":
    unittest.main(verbosity=2)
