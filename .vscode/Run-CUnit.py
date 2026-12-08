"""Build and verify the native TTC2390 PC CUnit campaign."""

import argparse
import json
import os
from pathlib import Path
import re
import subprocess
import sys
import tempfile
import xml.etree.ElementTree as ET


ROOT = Path(__file__).resolve().parent.parent
FIRMWARE = ROOT / "C0_C"
OUTPUT = FIRMWARE / "_debug" / "cen_pc" / "TTC2390"
REPORTS = ROOT / "Output" / "CUnit"
TEST_OBJECTS = (
    "src/_UnitTests/App01/TestMngt_App01.o",
    "src/_UnitTests/App01/TestMngt_Bms.o",
    "src/_UnitTests/App01/TestMngt_DatasetWrite.o",
    "src/_UnitTests/App01/CAN/TestMngt_WriteCanData.o",
    "src/_UnitTests/App01/Lin/TestMngt_Lin.o",
    "src/_UnitTests/App01/Lin/TestMngt_LinTransport.o",
)
MINGW = Path("C:/Match/Tools/MinGW/bin")
PHASES = ("AppStartUp", "AppInit", "AppRun")
ROLLBACK_CASES = (
    "store_succeeded",
    "store_busy_rollback_succeeded",
    "store_failed_rollback_failed",
    "store_busy_rollback_failed",
    "store_result_ambiguous",
    "ram_write_failed_rollback_failed",
    "store_failed_rollback_succeeded",
    "typed_signed_enum",
    "typed_unsigned_enum",
    "typed_bit2",
    "typed_array_rollback",
    "typed_failed_store",
    "typed_length_access_busy",
    "typed_array_success",
    "typed_deferred_rollback",
    "typed_ipc_transport",
)
OWNER_ROLLBACK_CASES = {
    "App01": ("remote_write_readback", "remote_write_readback_timeout"),
    "App02": ("typed_enum_domain", "typed_deferred_ambiguous_store"),
}
EXPECTED_TESTS = {
    "AppStartUp": {"TransportCreate", "AppLinCreate"},
    "AppInit": {"ScheduleThreeBranches", "ScheduleInvalidConfiguration",
                "TransportInit", "AppLinInit", "Dataset after BRBL",
                "Dataset keeps stored values", "Dataset pair identity",
                "Dataset loss latch"},
    "AppRun": {"MasterScalarLimits",
               "MasterWakeupLimits", "MasterPayloads", "E2eConfiguration", "E2eSequence",
               "DeferredMasterParameters", "DecodeIbsFamilies", "TransportTx", "TransportRx",
               "TransportFailures", "TransportFreshness", "TransportShutdown", "AppLinTransportAlarm",
               "Dataset local DID stored", "Dataset local native access", "Dataset local DID rejected",
               "Dataset local DID shutdown", "Dataset local DID timeout",
               "Dataset DID stored by App02", "Dataset DID rejected or rolled back", "Dataset DID shutdown",
               "CAN transmission permission",
               "Lifecycle accept", "Lifecycle timer context", "Lifecycle open and track",
               "Lifecycle bounded wait", "Dataset pair nominal", "Warm reset nominal",
               "Warm reset CRC App01", "Warm reset CRC App02", "T01 shutdown App01 first",
               "T02 shutdown App02 first", "T03 Fast K15 during REQUEST", "T04 shutdown during CLOSING",
               "T05 Fast T15 both apps", "T06 latch kept by Fast T15", "T07 warm reset clears latch",
               "T08 missing acknowledgement", "T09 partial copies", "T10 successive warm resets",
               "T11 warm reset refused outside IDLE", "T12 Fast K15 in CORE_SHUT_DOWN",
               "Warm reset then K15 OFF", "Dataset sync failures",
               "Trap record empty", "Trap DIE CPU0 locks FDS0", "Trap DIE CPU1 locks FDS1",
               "Trap without FDS lock", "Trap lock kept until power-on", "Trap DID FD10 format"},
}
def check_reports(output):
    """Require one fresh listing and one passing, nonempty result per phase."""
    for phase in PHASES:
        prefix = output / f"CUnit-App01-{phase}"
        listing = ET.parse(f"{prefix}-Listing.xml").getroot()
        result = ET.parse(f"{prefix}-Results.xml").getroot()
        if listing.tag != "CUNIT_TEST_LIST_REPORT" or result.tag != "CUNIT_TEST_RUN_REPORT":
            raise ValueError(f"{phase}: format XML CUnit inattendu")
        records = result.findall(".//CUNIT_RUN_SUMMARY_RECORD")
        tests = next((record for record in records
                      if record.findtext("TYPE", "").strip() == "Test Cases"), None)
        if tests is None:
            raise ValueError(f"{phase}: bilan CUnit absent")
        total, run, passed, failed = (int(tests.findtext(field) or "-1")
                                      for field in ("TOTAL", "RUN", "SUCCEEDED", "FAILED"))
        print(f"{phase}: {run}/{total} tests executes, {passed} reussis, {failed} echecs", flush=True)
        if not (total > 0 and total == run == passed and failed == 0):
            raise ValueError(f"{phase}: campagne CUnit vide, incomplete ou en echec")
        # Require the LIN cases by name; a passing aggregate can hide an unregistered suite.
        succeeded = {n.text.strip() for n in result.findall(".//CUNIT_RUN_TEST_SUCCESS/TEST_NAME") if n.text}
        missing_tests = EXPECTED_TESTS[phase] - succeeded
        if missing_tests:
            raise ValueError(f"{phase}: tests attendus absents ou non reussis : {sorted(missing_tests)}")


def execute(options):
    """Execute build, CUnit, and the requested host verification steps."""
    gcc = MINGW / "gcc.exe"
    gcov = MINGW / "gcov.exe"
    required = [gcc, gcov] if options.coverage else [gcc]
    for tool in required:
        if not tool.is_file():
            raise FileNotFoundError(f"Outil MATCH introuvable : {tool}")
    if options.coverage:
        subprocess.run([sys.executable, "-B", "-m", "gcovr", "--version"],
                       cwd=FIRMWARE, check=True)

    make = [str(FIRMWARE / "env/_com/make.exe"), "-f",
            "env/cenTtc2xxx/Pc/main_cen_ttc2xxx_pc.mk", "ECU_TYPE=TTC2390",
            "RELEASE=NO", "LINT_CHECK=NO"]
    # Refuse an active simulator before vendor clean invokes HyTerminat.
    subprocess.run(["powershell.exe", "-NoProfile", "-Command",
                    "if (Get-Process TTC2390 -ErrorAction SilentlyContinue) { "
                    "Write-Error 'Arreter TTC2390 avant le nettoyage'; exit 1 }"],
                   cwd=FIRMWARE, check=True)
    REPORTS.mkdir(parents=True, exist_ok=True)
    for phase in PHASES:
        for kind in ("Listing", "Results"):
            (REPORTS / f"CUnit-App01-{phase}-{kind}.xml").unlink(missing_ok=True)

    # The test run uses the native PC output path. Remove the test DLL and
    # instrumented objects afterwards so a normal MATCH build starts clean.
    subprocess.run([*make, "clean"], cwd=FIRMWARE, check=True)
    try:
        run_campaign(options, gcc, gcov, make)
    finally:
        subprocess.run([*make, "clean"], cwd=FIRMWARE, check=True)


def run_campaign(options, gcc, gcov, make):
    """Compile the suites through the native object rule and link them only to the test DLL."""
    compiler = [gcc.as_posix()]
    if options.coverage:
        compiler.append("--coverage")

    test_outputs = [OUTPUT / name for name in TEST_OBJECTS]
    objects = [output.relative_to(FIRMWARE).as_posix() for output in test_outputs]
    includes = ("_COMPILE_INCLUDE=$(SUB_CC_INCLUDES_APP_App01) $(SUB_CC_INCLUDES_ITF) "
                "$(SUB_CC_INCLUDES_GLOBAL) $(SUB_CC_INCLUDES_SYSTEM)")
    subprocess.run([*make, "CC=" + " ".join(compiler), includes,
                    "CC_INCLUDES=-DBMS_CUNIT_TESTS", *objects], cwd=FIRMWARE, check=True)

    # The ordinary build still discovers these C files as global empty objects.
    # Give the compiled test variants distinct names for the App01 DLL link.
    linked_outputs = []
    for output in test_outputs:
        test_output = output.with_suffix(".test.o")
        output.replace(test_output)
        linked_outputs.append(test_output.relative_to(FIRMWARE).as_posix())

    # Compile separate copies of the real App02 endpoint and of the App02 DatasetApp harness
    # (which includes App02/Dataset/DatasetApp.c) with the App02 include set. Their coverage
    # counters must stay distinct from the ordinary App02 simulator DLL.
    receiver_output = OUTPUT / "test-app02"
    receiver = receiver_output / "src/apps/App02/Dataset/DatasetWrite.o"
    receiver.parent.mkdir(parents=True, exist_ok=True)
    receiver_path = receiver.relative_to(FIRMWARE).as_posix()
    harness02 = receiver_output / "src/_UnitTests/App01/TestMngt_DatasetApp02.o"
    harness02.parent.mkdir(parents=True, exist_ok=True)
    harness02_path = harness02.relative_to(FIRMWARE).as_posix()
    subprocess.run([*make, "CC=" + " ".join(compiler),
                    "OUT_PATH=" + receiver_output.relative_to(FIRMWARE).as_posix(),
                    includes.replace("APP_App01", "APP_App02"), "CC_INCLUDES=-DBMS_CUNIT_TESTS",
                    receiver_path, harness02_path],
                   cwd=FIRMWARE, check=True)
    linked_outputs.extend((receiver_path, harness02_path))

    # The lifecycle suite includes App01/Dataset/DatasetApp.c. Build it outside the native
    # object tree so the ordinary empty rebuild cannot replace its coverage notes.
    lifecycle_output = OUTPUT / "test-app01"
    lifecycle = lifecycle_output / "src/_UnitTests/App01/Dataset/TestMngt_DatasetLifecycle.o"
    lifecycle.parent.mkdir(parents=True, exist_ok=True)
    lifecycle_path = lifecycle.relative_to(FIRMWARE).as_posix()
    subprocess.run([*make, "CC=" + " ".join(compiler),
                    "OUT_PATH=" + lifecycle_output.relative_to(FIRMWARE).as_posix(),
                    includes, "CC_INCLUDES=-DBMS_CUNIT_TESTS", lifecycle_path],
                   cwd=FIRMWARE, check=True)
    linked_outputs.append(lifecycle_path)

    # MATCH expands CC inside build_applib with the app name as first argument.
    wrapped = ("boLinTransportEnabled", "eLinDriverInit", "eLinDriverDeInit", "eLinDriverSta",
               "eLinDriverWrHeadAndResp", "eLinDriverWrHeadAndReqResp", "eLinDriverReadResp",
               "u32EleTimerStart", "boEleTimerCalculate", "boUdsMngtBrblReady",
               "boUdsMngtWarmResetRequested", "vDatasetInit",
               "vAppTestStart", "eAppStartUp", "eAppInit", "vAppRun",
               "boDatasetAppReady", "eCoreMsgRegisterRcvCallback", "tCoreTaskHandleFromName",
               "eCoreMsgCreate", "eCoreMsgSend", "eCoreMsgGetSender", "eCoreMsgGetMetadata",
               "eCoreMsgSetMetaData", "eCoreMsgRelease", "eCoreMsgGetResponse",
               "ePtcUdsGetAccessLevel", "eCoreDbFindComIdx", "eDbListVarReadCanFormat",
               "eDbListVarWriteCanFormat", "eCoreDbStoreList", "u16CoreNvmServerReqNo",
               "eCoreNvmServerStatus", "eBloCSndChangAction",
               "eSigDelayCreate", "eSigDelayInit", "eSigDelay")
    link_inputs = " ".join([*linked_outputs, *(f"-Wl,--wrap={symbol}" for symbol in wrapped)])
    compiler.append("$(if $(filter App01,$(1)),$(BMS_CUNIT_APP01_LINK_INPUTS))")
    subprocess.run([*make, "BMS_CUNIT_APP01_LINK_INPUTS=" + link_inputs,
                    "CC=" + " ".join(compiler), "-j4", "all"], cwd=FIRMWARE, check=True)

    env = os.environ.copy()
    env["PATH"] = str(MINGW.parent.parent / "Simulator_dlls") + os.pathsep + env.get("PATH", "")
    simulator = OUTPUT / "TTC2390.exe"
    subprocess.run([str(simulator)], cwd=FIRMWARE, env=env, check=True, timeout=options.timeout)
    check_reports(REPORTS)

    if options.coverage:
        lin_objects = OUTPUT / "src/apps/App01/Lin"
        for extension in ("gcno", "gcda"):
            if not (lin_objects / f"WriteLinData.{extension}").is_file():
                raise FileNotFoundError(f"Compteurs de couverture LIN absents : WriteLinData.{extension}")
        coverage = [sys.executable, "-B", "-m", "gcovr", "--root", ".",
                    "--gcov-executable", gcov.as_posix()]
        subprocess.run([*coverage, "--filter", r"src/apps/App01/Lin/(?!TestMngt_).*\.c$",
                        "--html-details", str(REPORTS / "Coverage-LIN.html"),
                        "--cobertura", str(REPORTS / "Coverage-LIN.xml"),
                        "--print-summary", str(OUTPUT / "src")], cwd=FIRMWARE, check=True)
        subprocess.run([*coverage, "--filter", r"src/apps/App01/(Dataset/.*|UDS/UdsDatasetWrite|CAN/WriteCanData)\.c$",
                        "--filter", r"src/apps/App02/Dataset/(DatasetWrite|DatasetApp)\.c$",
                        "--json-summary", str(REPORTS / "Coverage-Dataset.json"),
                        "--print-summary", str(OUTPUT / "src"), str(receiver_output),
                        str(lifecycle_output)], cwd=FIRMWARE, check=True)


def run_dataset_rollback(timeout):
    """Run the AppRun rollback suites with the CUnit library supplied by MATCH."""
    gcc = MINGW / "gcc.exe"
    cunit = FIRMWARE / "env/_com/cunit/CUnit.a"
    for path in (gcc, cunit):
        if not path.is_file():
            raise FileNotFoundError(f"Outil MATCH introuvable : {path}")
    pc = FIRMWARE / "env/cenTtc2xxx/Pc"
    makefile = (pc / "sub_cen_ttc2xxx_Pc.mk").read_text(encoding="utf-8")
    sections = dict(re.findall(r"^SUB_CC_INCLUDES_(\w+) = ([^\r\n]*)",
                               re.sub(r"\\\r?\n", " ", makefile), re.M))
    flags = ["-std=c11", "-O0", "-fshort-enums", "-DDEBUG", "-D__TC162__",
             "-DPOSTPONED", "-D_MAKE_CORE_COUNT_=6", "-Wno-attributes", "-I.",
             "-DTTC2390_DATASET_ROLLBACK_TESTS",
             "-include", str(pc / "_setting/cen_ttc2390_pc_autoconfig.ach")]
    suite = FIRMWARE / "src/_UnitTests/App01/Dataset"
    sources = [suite / "TestMngt_DatasetRollback.c", suite / "TestMngt_DatasetRollbackMain.c"]
    report = dict(target="TTC2390", framework="CUnit", scope="PC_SIMULATED_ERRORS",
                  status="PASS", cases=[])
    with tempfile.TemporaryDirectory(prefix="match-dataset-rollback-") as directory:
        for app in ("App01", "App02"):
            executable = Path(directory) / f"{app}.exe"
            app_sources = sources.copy()
            if app == "App02":
                app_root = FIRMWARE / "src/apps/App02"
                app_sources.extend((app_root / "AUTO_CEN_TTC2390/App_Db.c",
                                    app_root / "Dataset/DatasetCalibration.c"))
            includes = []
            for name in (f"APP_{app}", "GLOBAL", "ITF", "SYSTEM"):
                if name not in sections:
                    raise ValueError(f"Profil PC TTC2390 incomplet : {name}")
                includes.extend(sections[name].replace("$(ROOT_PATH)", ".").split())
            compiled = subprocess.run(
                [str(gcc), *flags, *includes, f"-DOWNER_{app.upper()}",
                 *(str(source) for source in app_sources), str(cunit), "-o", str(executable)],
                cwd=FIRMWARE, timeout=timeout, capture_output=True, text=True, errors="replace")
            if compiled.returncode:
                report["status"] = "FAIL"
                report["cases"].append(dict(app=app, case="build", status="FAIL",
                                            detail=compiled.stderr.strip()))
                continue
            for name in ROLLBACK_CASES + OWNER_ROLLBACK_CASES[app]:
                result = subprocess.run(
                    [str(executable), name], cwd=FIRMWARE, timeout=timeout,
                    capture_output=True, text=True, errors="replace")
                status = "PASS" if result.returncode == 0 else "FAIL"
                detail = (result.stdout + result.stderr).strip()
                if status == "PASS":
                    detail = "\n".join(line for line in detail.splitlines()
                                       if line.startswith("result="))
                else:
                    report["status"] = "FAIL"
                report["cases"].append(dict(app=app, case=name, status=status, detail=detail))
    return report


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    modes = parser.add_mutually_exclusive_group()
    modes.add_argument("--coverage", action="store_true")
    modes.add_argument("--dataset-rollback", action="store_true",
                       help="Run the TTC2390 CUnit rollback suites on PC")
    parser.add_argument("--timeout", type=int, default=60)
    options = parser.parse_args()
    if options.timeout <= 0:
        parser.error("--timeout doit etre strictement positif")
    try:
        if options.dataset_rollback:
            report = run_dataset_rollback(options.timeout)
            print(json.dumps(report, indent=2))
            return 0 if report["status"] == "PASS" else 1
        execute(options)
    except subprocess.TimeoutExpired:
        print("TTC2390 n'a pas termine. Verifier la console MATCH, le CAN PC et la progression des phases.",
              file=sys.stderr)
        return 124
    except (OSError, ValueError, ET.ParseError, subprocess.CalledProcessError) as error:
        print(f"Verification PC interrompue : {error}", file=sys.stderr)
        return 1
    return 0


if __name__ == "__main__":
    sys.exit(main())
