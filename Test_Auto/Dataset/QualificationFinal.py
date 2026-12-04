"""Resume the final TTC2038 bench qualification; never infer a Safety PASS.

Offline by default. Explicit --execute-uds authorizes sacrificial bench
interruption tests. TRACE32 cases are a separate phase because a probe must
be disconnected during autonomous boot tests.
"""
import argparse
import json
from pathlib import Path
import subprocess
import os
import re
import sys
import time
from datetime import datetime
import BenchImage as image
import RunDatasetTests as runner
from CanEvidence import open_can
from UsbRelay import BenchPower
from UdsBenchSecurity import BRBL_JSON_DIR, select_key_json
from UdsDstRecovery import (BRBL,FDR_RANGE,select_fdr,complete_image,load_boot_profile,
                            require_outputs)
from UdsInterruption import CUTS,IntentionalCut,InterruptProgrammer,msw_plan
from QualificationProgress import (boot_observation, update_points, phase_status,
                                   dst_boot_expectation, reviewed_dst_resume,
                                   dst_incomplete_owner, evaluate_dst_boot, dst_trial_pass,
                                   msw_boot_expectation, evaluate_msw_boot, msw_trial_pass)

HERE=Path(__file__).resolve().parent
RESULTS=runner.FINAL_RESULTS


MSW_REVIEWED_SHA256 = 'e7560fd0f6ce5b06a579893bb4b54fd0cc2c0c95c5396f0500494cfbaf4cfde3'


def reviewed_msw_resume(previous, binding, plan):
    """Re-evaluate the exact reviewed MSW erase stop, retaining native evidence."""
    old = previous['binding']
    changed = {'QualificationFinal.py', 'QualificationProgress.py', 'tests/test_qualification_progress.py'}
    if (any(old.get(k) != v for k, v in binding.items() if k != 'criteria_sha256')
            or set(old['criteria_sha256']) != set(binding['criteria_sha256'])
            or any(old['criteria_sha256'][k] != v for k, v in binding['criteria_sha256'].items()
                   if k not in changed)):
        raise ValueError('Reviewed MSW resume: reference or unaffected criteria changed')
    cases = previous['cases']
    keep = {'DST_' + cut for cut in CUTS} | {'MSW_fdr'}
    if (previous.get('classification') != 'BENCH_ONLY' or previous.get('status') != 'ABORTED'
            or previous.get('error') != 'Post-cut functional CAN/UDS anomaly; nominal restoration confirmed'
            or set(cases) != keep | {'MSW_erase_request'}
            or not all((dst_trial_pass(cases[n]) if n.startswith('DST_') else msw_trial_pass(cases[n])) for n in keep)
            or set(previous['steps']) != {'python', 'cunit'}
            or phase_status(previous['steps'], ('python', 'cunit')) != 'PASS'):
        raise ValueError('Reviewed MSW resume: unexpected predecessor evidence')
    import copy
    restored = dict(cases)
    case = copy.deepcopy(cases['MSW_erase_request'])
    boot = case['boot_after_cut']
    cut = case['injection']['cut']
    expectation = msw_boot_expectation('erase_request', cut, sum(len(data) for _, data in plan[0]), len(plan[1]))
    early, data = boot['can'], boot['settled_can']
    uds = binding['reference']['expected_uds']
    if (case.get('status') != 'FAIL' or case.get('functional_status') != 'FAIL'
            or cut.get('status') != 'RELAY_OFF_CONFIRMED' or expectation != 'NOMINAL_OR_INHIBIT'
            or data['uds'] != dict(F180=uds['F180'], F181='7f2231', F182='7f2231', FD10='7f2231')
            or early['dm1'] or data['dm1'] or early['error_count'] != 0
            or any(f.get('error') for f in early['frames'] + data['frames'])
            or runner.business_can_observed(early['frames']) or runner.business_can_observed(data['frames'])):
        raise ValueError('Reviewed MSW resume: unexpected boot observation')
    result = evaluate_msw_boot(early, data, uds, expectation, False, False)
    case['reviewed_previous_verdict'] = dict(status=case['status'], functional_status=case['functional_status'],
                                              error=case.get('error'), msw_verdict=boot['msw_verdict'])
    boot.update(msw_verdict=result, functional_status=result['status'])
    case.update(status=result['status'], functional_status=result['status'])
    case.pop('error', None)
    if not msw_trial_pass(case):
        raise ValueError('Reviewed MSW resume: corrected verdict or restoration failed')
    restored['MSW_erase_request'] = case
    return restored, {'cunit': previous['steps']['cunit']}


def valid_readback(report):
    x=report.get("flash_readback",{})
    return (report.get("classification")=="BENCH_ONLY"
            and report.get("scope")=="uds_dst_readback"
            and report.get("status")=="COMPLETED" and report.get("restoration")=="PASS"
            and report.get("verification_status")=="PASS" and x.get("status")=="PASS"
            and x.get("bytes_read")==32768
            and [(r.get("address"),r.get("bytes_read")) for r in x.get("sectors",[])]
                ==[("801FC000",16384),("804FC000",16384)]
            and all(r.get("status")=="PASS" and r.get("mismatches")==0
                    and isinstance(r.get("expected_sha256"),str)
                    and len(r["expected_sha256"])==64
                    and r.get("expected_sha256")==r.get("actual_sha256")
                    for r in x["sectors"]))


def nominal(can,ref,args):
    data=runner.capture_did_window(can,args.dm1_seconds,(0xFD10,),True)
    result=runner.nominal_ecc_sample(data,ref["expected_uds"])
    if result["status"]!="PASS":
        raise RuntimeError("Nominal CAN check failed: "+str(result["errors"]))
    return dict(can=data,verdict=result)


def capture_dst_restart(can, ref, args, boot_after, cut, cut_record, sector_sizes):
    """Capture and evaluate the live application after a confirmed DST cut.

    can is the already armed CAN connection; ref supplies the nominal UDS
    identities; args provides the native observation duration. boot_after is
    updated with the early and settled evidence before the caller recovers the
    image. A diagnostic acquisition failure is a functional FAIL, not a reason
    to skip the already authorized nominal recovery.
    """
    expectation = dst_boot_expectation(cut, cut_record, sector_sizes, image.BLOCK_SIZE)
    owner = (dst_incomplete_owner(cut_record, sector_sizes, image.BLOCK_SIZE)
             if expectation == 'INHIBIT' else None)
    boot_after.update(application_expectation=expectation,
                      expected_inhibit=expectation == 'INHIBIT',
                      useful_bytes_per_sector=image.BLOCK_SIZE)

    def snapshot():
        """Retain the current complete DM1, raw CAN frames and error count."""
        return dict(dm1=[sorted(x) for x in can.dm1], frames=list(can.frames),
                    error_count=can.error_count)

    try:
        # Preserve early traffic before the native diagnostic helper clears the
        # capture. An invalid Dataset must not have released the business gate.
        can.pump(5.0)
        early = boot_after['can'] = snapshot()
        boot_after['business_observed'] = runner.business_can_observed(early['frames'])
        early_business = boot_after['business_observed']
        early_errors = early['error_count']
        if not early['dm1']:
            boot_after['dm1_seen_during_wait'] = runner.wait_dm1(
                can, True, timeout=runner.RESTART_DM1_TIMEOUT)
            waiting = boot_after['dm1_wait_can'] = snapshot()
            early_business = early_business or runner.business_can_observed(waiting['frames'])
            early_errors += waiting['error_count']

        # The same acquisition is used for every cut, including erase request.
        # UDS must answer even when business CAN is inhibited. The native
        # observation duration allows complete (including BAM) DM1 reception.
        data = runner.capture_did_window(
            can, max(args.dm1_seconds, runner.DM1_SECONDS), (0xFD10,), True)
        boot_after['settled_can'] = data
        result = evaluate_dst_boot(data, ref['expected_uds'],
            runner.business_can_observed(data['frames']), expectation,
            incomplete_owner=owner, early_business=early_business,
            early_can_errors=early_errors)
        if expectation == 'UNKNOWN' and cut != 'erase_request':
            result['errors'].append('Missing or inconsistent acknowledged transfer evidence')
            result['status'] = 'FAIL'
    except Exception as exc:
        # A known, restored-capable cut must still be recovered. Preserve the
        # actual acquisition exception; never convert it into a passing result.
        boot_after.setdefault('can', snapshot())
        result = dict(status='FAIL', mode='UNDETERMINED',
                      errors=[type(exc).__name__ + ': ' + str(exc)])
    boot_after['capture_finished_at'] = time.time()
    boot_after['dst_verdict'] = result
    boot_after['functional_status'] = result['status']


def capture_msw_restart(can, ref, args, boot_after, cut, cut_record, total, pages):
    """Observe the native startup window and evaluate MSW behavior before recovery.

    Keep application absence distinct from an acquisition error. Reuse the
    native read-only diagnostic capture without requiring DM1 from a bootloader.
    A failure is retained, and the caller still attempts authorized restoration.
    """
    expectation = msw_boot_expectation(cut, cut_record, total, pages)
    boot_after.update(application_expectation=expectation,
                      expected_inhibit=expectation == 'INHIBIT')
    try:
        can.pump(runner.RESTART_DM1_TIMEOUT)
        early = boot_after['can'] = dict(dm1=[sorted(x) for x in can.dm1],
                                        frames=list(can.frames), error_count=can.error_count)
        early_business = runner.business_can_observed(early['frames'])
        boot_after['business_observed'] = early_business
        data = runner.capture_did_window(
            can, max(args.dm1_seconds, runner.DM1_SECONDS), (0xFD10,), True)
        boot_after['settled_can'] = data
        result = evaluate_msw_boot(early, data, ref['expected_uds'], expectation,
                                   early_business, runner.business_can_observed(data['frames']))
    except Exception as exc:
        boot_after.setdefault('can', dict(dm1=[sorted(x) for x in can.dm1],
                                          frames=list(can.frames), error_count=can.error_count))
        result = dict(status='FAIL', mode='UNDETERMINED',
                      errors=[type(exc).__name__ + ': ' + str(exc)])
    boot_after['capture_finished_at'] = time.time()
    boot_after['msw_verdict'] = result
    boot_after['functional_status'] = result['status']


def run_interruptions(args,ref,source,save,report):
    """Run authorized cut trials, check live behavior, and restore each image.

    args selects the bench, image kinds and cut points; ref and source bind
    the native HEX and boot identity. save persists report after each phase.
    No unconfirmed restoration may be followed by another trial.
    """
    if not args.relay_id:
        raise ValueError("--execute-uds requires --relay-id and disconnected TRACE32")
    key_path=select_key_json(BRBL_JSON_DIR,BRBL_JSON_DIR/source["profile"])
    profile=load_boot_profile(key_path)
    fdr_path=select_fdr(BRBL,args.fdr)
    fdr=complete_image(fdr_path,(FDR_RANGE,),"FDR")
    dst=complete_image(ref["dst"],image.FDS,"DST")
    if runner.sha(Path(ref["dst"]))!=ref["dst_sha256"]:
        raise ValueError("DST changed during preflight")
    msw_path=runner.ROOT/"C0_C/_debug/cen_hw/TTC2038/TTC2038.hex"
    if runner.sha(msw_path)!=ref["references"]["MSW.BMS_MultiC.hex"]:
        raise ValueError("Native MSW differs from recovered reference; no power action")
    msw=msw_plan(msw_path)
    serial=source["boot_identity"]["serial"]
    report["fdr_sha256"]=runner.sha(fdr_path)
    if report["fdr_sha256"]!=report["binding"]["fdr_sha256"]:
        raise ValueError("Current FDR changed; no power action")
    def connect():
        return open_can(args.can_channel,profile["tx"],profile["rx"],runner.DM1_SOURCE,args.vector_dll_dir,
                        global_index=args.can_global_index,bitrate=runner.CAN_BITRATE,
                        shared=args.can_shared,allow_quiet=True)
    def app_can():
        c=connect()
        c.tx,c.rx=runner.UDS_TX_ID,runner.UDS_RX_ID
        return c
    def verify_app():
        c=app_can()
        try:
            if not runner.wait_dm1(c,True,timeout=runner.RESTART_DM1_TIMEOUT):
                raise RuntimeError("No nominal application DM1")
            return nominal(c,ref,args)
        finally:
            c.close()
    def check_off(c,record):
        c.start_window()
        c.pump(1.0)
        # Relay readback plus absence of source traffic; not proof of VTref.
        unexpected=[f for f in c.frames if f.get("direction")=="RX" and
                    (f.get("id")==f"{profile['rx']:08X}" or
                     (f.get("extended") and f.get("id","").endswith("1A") and
                      len(f.get("id",""))==8))]
        record["off_can"]=dict(target_frames=len(unexpected),physical_voltage="NOT_MEASURED")
        if unexpected:
            raise RuntimeError("Target traffic while supplies commanded OFF")
    for kind in args.kind:
        for cut in args.cut:
            name=kind+"_"+cut
            previous=report["cases"].get(name,{})
            # Historical REVIEW records cannot satisfy either binary contract.
            if (dst_trial_pass(previous) if kind=="DST" else msw_trial_pass(previous)):
                continue
            rec=report["cases"][name]=dict(status="RUNNING",restoration="NOT_RUN")
            save()
            c=None
            try:
                relay=BenchPower(args.relay_id)
                if relay.initial!={"K30":True,"K15":True}:
                    raise RuntimeError("Start each trial from nominal K30/K15 ON")
                c=app_can()
                rec["before"]=nominal(c,ref,args)
                shut=rec["shutdown"]={}
                relay.set("K15",False,shut)
                require_outputs(shut,True,False)
                if not runner.wait_dm1(c,False,timeout=runner.RELAY_SHUTDOWN_TIMEOUT,quiet=3):
                    raise RuntimeError("No DM1 silence after K15 OFF")
                # First verify both original images via the bootloader before
                # allowing an erase. Boot identity must match the recovery log.
                boot=rec["injection"]={}
                p=InterruptProgrammer(c,profile,fdr,dst,msw,boot,save,serial,relay,kind,cut)
                p.connect(relay)
                p.identify_and_unlock()
                rec["baseline_msw"]=p.compare_segments(msw[0])
                rec["baseline_dst"]=p.compare_segments(dst)
                if any(rec[x]["status"]!="PASS" for x in ("baseline_msw","baseline_dst")):
                    raise RuntimeError("Baseline FLASH mismatch; no erase")
                # Already authenticated, avoid requesting a second fresh seed.
                p.identify_and_unlock=lambda:None
                try:
                    p.program()
                except IntentionalCut:
                    if boot["cut"]["status"]!="RELAY_OFF_CONFIRMED":
                        raise RuntimeError("Cut not confirmed")
                else:
                    raise RuntimeError("Expected cut did not occur")
                check_off(c,rec)
                save()
                # Keep the already open CAN receiver armed before K30/K15 ON.
                # Reopening/flushing after power ON discards the earliest frames.
                c.tx,c.rx=runner.UDS_TX_ID,runner.UDS_RX_ID
                c.start_window()
                boot_after=rec.setdefault("boot_after_cut",{})
                boot_after["capture_armed_at"]=time.time()
                relay.set("K30",True,boot_after)
                relay.set("K15",True,boot_after)
                require_outputs(boot_after,True,True)
                if kind=="DST":
                    capture_dst_restart(c,ref,args,boot_after,cut,boot["cut"],
                        tuple(len(data) for _,data in dst))
                else:
                    capture_msw_restart(c,ref,args,boot_after,cut,boot["cut"],
                        sum(len(data) for _,data in msw[0]),len(msw[1]))
                save()
                # Known sacrificial test cut: no FLASH read of the damaged
                # image. Start boot connection again and recover exactly the
                # interrupted image; all other uncertainty stops the campaign.
                c.close()
                c=None
                relay=BenchPower(args.relay_id)
                c=connect()
                recovery=rec["recovery"]={}
                p=InterruptProgrammer(c,profile,fdr,dst,msw,recovery,save,serial,relay,kind)
                p.connect(relay)
                if cut=="fdr":
                    # No FLASH erase was requested: verify preservation
                    # directly instead of programming a healthy image again.
                    p.identify_and_unlock()
                    recovery["image_validation"]="NOT_NEEDED"
                else:
                    p.program()
                rec["after_msw"]=p.compare_segments(msw[0])
                rec["after_dst"]=p.compare_segments(dst)
                if any(rec[x]["status"]!="PASS" for x in ("after_msw","after_dst")):
                    raise RuntimeError("Post-recovery FLASH mismatch")
                p.reset()
                c.close()
                c=None
                rec["after"]=verify_app()
                observed=rec["boot_after_cut"]["functional_status"]
                # Both functional contracts require successful restoration.
                bad=observed!="PASS"
                rec.update(status="FAIL" if bad else "PASS",
                           functional_status=observed,
                           recovery_status="PASS",restoration="PASS",
                           limitation="Physical FLASH BUSY/VTref not measured")
                if not bad and not (dst_trial_pass(rec) if kind=="DST" else msw_trial_pass(rec)):
                    bad=True
                    rec.update(status="FAIL",functional_status="FAIL",
                               error="Incomplete binary trial evidence")
                save()
                if bad:
                    # Restore first, then stop on a functional anomaly.
                    raise RuntimeError("Post-cut functional CAN/UDS anomaly; nominal restoration confirmed")
            except BaseException as exc:
                if rec.get("restoration")=="PASS":
                    rec.update(status="FAIL",error=str(exc))
                else:
                    rec.update(status="FAIL",error=str(exc),restoration="UNKNOWN")
                    rec.setdefault("functional_status","FAIL")
                    rec.setdefault("recovery_status","FAIL")
                save()
                raise
            finally:
                if c is not None:
                    c.close()


def current_reference(ref):
    """Match the exact native build and calibration before any new HW phase."""
    root=runner.ROOT
    build=root/"C0_C/_debug/cen_hw/TTC2038"
    files={"MSW.BMS_MultiC.hex":build/"TTC2038.hex",
           "TTC2038.elf":build/"TTC2038.elf",
           "Calibration.xlsm":root/"Dataset/Calibration.BMS_MultiC.xlsm",
           "C0.dbmx":root/"XML/C0.dbmx",
           "Excel-DST.hex":root/"Dataset/Output/DST.BMS_MultiC.hex"}
    for k,path in files.items():
        if not path.is_file() or runner.sha(path)!=ref["references"].get(k):
            raise ValueError("Reference changed or absent: "+str(path))


def run_logged(name,command,report,save,allow_nonzero=False):
    """Run existing tools, retain full console and actual exit status."""
    steps=report.setdefault("steps",{})
    log=RESULTS/("Qualification-"+name+"-"+datetime.now().strftime("%Y%m%d-%H%M%S-%f")+".txt")
    step=steps[name]=dict(status="RUNNING",log=str(log))
    save()
    env=os.environ.copy()
    env["PYTHONPATH"]=str(HERE)+os.pathsep+env.get("PYTHONPATH","")
    with log.open("x",encoding="utf-8") as output:
        with subprocess.Popen(command,cwd=runner.ROOT,env=env,stdout=subprocess.PIPE,
                              stderr=subprocess.STDOUT,text=True,errors="replace",bufsize=1) as proc:
            for line in proc.stdout:
                print(line,end="",flush=True)
                output.write(line)
            code=proc.wait()
    step.update(status="PASS" if code==0 else "REVIEW",returncode=code,sha256=runner.sha(log))
    # unittest returns zero even if discovery found no tests. Do not pass an
    # empty or entirely skipped suite; keep the original console as evidence.
    if name=="python" and code==0:
        output_text=log.read_text(encoding="utf-8",errors="replace")
        totals=re.findall(r"^Ran (\d+) tests? in ",output_text,re.MULTILINE)
        skipped=re.findall(r"^OK \(skipped=(\d+)\)",output_text,re.MULTILINE)
        count=int(totals[-1]) if totals else 0
        skipped_count=int(skipped[-1]) if skipped else 0
        step.update(tests_run=count,tests_skipped=skipped_count)
        if count<=skipped_count or not re.search(r"^OK(?:\s*\(|\s*$)",output_text,re.MULTILINE):
            step["status"]="FAIL"
            save()
            raise RuntimeError("Python unittest evidence missing or empty: "+str(log))
    save()
    if code and not allow_nonzero:
        step["status"]="FAIL"
        save()
        raise RuntimeError(name+" failed; see "+str(log))
    return code


def run_pc(report,save):
    # PC configuration and tools remain the user's native MATCH environment.
    if report.get("steps",{}).get("python",{}).get("status")!="PASS":
        run_logged("python",[sys.executable,"-B","-m","unittest","discover","-s",str(HERE/"tests"),
                             "-p","test_*.py","-v"],report,save)
    if report.get("steps",{}).get("cunit",{}).get("status")!="PASS":
        run_logged("cunit",[sys.executable,"-B",str(runner.ROOT/".vscode/Run-CUnit.py"),
                            "--coverage"],report,save)


def run_hw(args,ref,report,save):
    """TRACE32 connected for this distinct phase. Stop on unknown restoration."""
    if not args.relay_id:
        raise ValueError("--execute-hw requires --relay-id and connected TRACE32")
    current_reference(ref)
    common=[sys.executable,"-B",str(HERE/"RunDatasetTests.py"),
            "--can-global-index",str(args.can_global_index)]
    if args.can_shared:
        common.append("--can-shared")
    if args.vector_dll_dir:
        common.extend(["--vector-dll-dir",str(args.vector_dll_dir)])
    def final_case(name,selection,allow_review=False):
        before=set(RESULTS.glob("HW-*.json"))
        code=run_logged(name,common+["--final-hw","--program","--relay-id",args.relay_id,
                         "--case",selection],report,save,allow_nonzero=True)
        created=set(RESULTS.glob("HW-*.json"))-before
        if len(created)!=1:
            report["steps"][name]["status"]="BLOCKED"
            save()
            raise RuntimeError("Expected one new native HW report")
        path=created.pop()
        data=json.loads(path.read_text(encoding="utf-8"))
        step=report["steps"][name]
        step.update(report=str(path),report_sha256=runner.sha(path))
        save()
        if (data.get("references")!=ref["references"] or data.get("status")!="COMPLETED"
                or data.get("restoration")!="PASS"):
            step["status"]="BLOCKED"
            save()
            raise RuntimeError("Native HW run not safely restored")
        selected=data.get("selected",[])
        results=data.get("results",{})
        if not selected or any(n not in results for n in selected):
            step["status"]="FAIL"
            save()
            raise RuntimeError("Incomplete native HW report")
        states={r.get("status") for r in results.values()}
        if not states<= {"PASS","FAIL","REVIEW","BLOCKED"} or bool(code)!= (states!={"PASS"}):
            step["status"]="FAIL"
            save()
            raise RuntimeError("Native HW verdict and exit status inconsistent")
        step["status"]=next((v for v in ("FAIL","BLOCKED","REVIEW") if v in states),"PASS")
        step["native_selected"]=selected
        step["native_states"]=sorted(states)
        save()
        if step["status"] in ("FAIL","BLOCKED") and not allow_review:
            raise RuntimeError("Native HW cases failed or blocked; nominal restoration confirmed")
        return data
    # Reuse a completed, hash-verified archive on a same-criteria resume.
    steps=report.setdefault("steps",{})
    if phase_status(steps,("prepare_matrix","standard_matrix","archive_matrix"))!="PASS":
        campaign=HERE/"Generated"/("Campaign_Final-"+datetime.now().strftime("%Y%m%d-%H%M%S-%f"))
        run_logged("prepare_matrix",[sys.executable,"-B",str(HERE/"PrepareDatasetTests.py"),
                                    "--output",str(campaign)],report,save)
        manifest=json.loads((campaign/"manifest.json").read_text(encoding="utf-8"))
        if manifest["files"]!=ref["references"]:
            raise RuntimeError("Prepared matrix references differ; no FLASH writes")
        run_logged("standard_matrix",common+[str(campaign),"--program","--can-check"],report,save)
        archive_path=HERE/"Generated"/"Archives"/(campaign.name+".zip")
        run_logged("archive_matrix",[sys.executable,"-B",str(HERE/"ArchiveDatasetEvidence.py"),
                                     str(campaign),"--output",str(archive_path)],report,save)
        steps["archive_matrix"].update(artifact=str(archive_path),artifact_sha256=runner.sha(archive_path))
        save()
    if steps.get("complementary",{}).get("status")!="PASS":
        final_case("complementary","all")
    if (steps.get("sync",{}).get("status") in ("PASS","REVIEW")
            and report["points"].get("4",{}).get("functional_status")=="PASS"):
        return
    sync=final_case("sync","sync_loss_after_ack",True)
    result=sync["results"]["sync_loss_after_ack"]
    report["points"]["4"]=dict(status=result["status"],
        functional_status=result.get("functional_status","NOT_PROVEN"),
        evidence=report["steps"]["sync"]["report"],
        limitation="Owner publication RAM injection, not physical MATCH transport interruption")
    save()
    if result["status"]=="FAIL" or report["steps"]["sync"]["status"]=="FAIL":
        report["points"]["4"]["status"]="FAIL"
        save()
        raise RuntimeError("Functional sync failure; nominal restoration confirmed")


def main():
    ap=argparse.ArgumentParser(description=__doc__)
    ap.add_argument("--readback",type=Path,required=True)
    ap.add_argument("--execute-uds",action="store_true")
    ap.add_argument("--execute-pc",action="store_true")
    ap.add_argument("--execute-hw",action="store_true")
    ap.add_argument("--relay-id")
    ap.add_argument("--can-global-index",type=int,default=2)
    ap.add_argument("--can-channel",type=int,default=3)
    ap.add_argument("--can-shared",action="store_true")
    ap.add_argument("--vector-dll-dir",type=Path,default=runner.VECTOR_DLL_DIR)
    ap.add_argument("--dm1-seconds",type=float,default=runner.DM1_SECONDS)
    ap.add_argument("--fdr",type=Path)
    ap.add_argument("--kind",nargs="+",choices=("DST","MSW"),default=["DST","MSW"])
    ap.add_argument("--cut",nargs="+",choices=CUTS,default=list(CUTS))
    ap.add_argument("--resume",type=Path)
    ap.add_argument("--reviewed-resume-sha256",
        help="Explicit SHA256 of supported reviewed predecessor; retain validated evidence and rerun Python")
    args=ap.parse_args()
    if args.reviewed_resume_sha256 and not args.resume:
        ap.error("--reviewed-resume-sha256 requires --resume")
    if args.execute_uds and args.execute_hw:
        ap.error("Separate UDS (probe disconnected) and TRACE32 (probe connected) phases")
    readback=json.loads(args.readback.read_text(encoding="utf-8"))
    if not valid_readback(readback):
        ap.error("Successful complete FDS readback required")
    ref=runner.recovery_verification_reference(readback["reference"]["preparation"])
    if ref!=readback["reference"]:
        ap.error("Readback reference mismatch")
    source_path=Path(readback["source"]["path"])
    if runner.sha(source_path)!=readback["source"]["sha256"]:
        ap.error("Recovery source hash mismatch")
    source=json.loads(source_path.read_text(encoding="utf-8"))
    if (source.get("reference")!=ref or source.get("restoration")!="PASS"
            or source.get("status")!="COMPLETED" or source.get("functional_status")!="PASS"
            or any(source.get(k)!="PASS" for k in ("connect","security","fdr_validation","dst_validation","reset_ack"))):
        ap.error("Recovery source not nominal")
    # The report's sector digests must match the actual prepared reference,
    # not merely each other. Keep evidence bound to the exact host criteria.
    from hashlib import sha256
    dst=complete_image(ref["dst"],image.FDS,"DST")
    if any(sha256(data).hexdigest()!=sector["expected_sha256"]
           for (_,data),sector in zip(dst,readback["flash_readback"]["sectors"])):
        ap.error("Readback sector digests differ from prepared DST")
    fdr_path=select_fdr(BRBL,args.fdr)
    criteria={name:runner.sha(HERE/name) for name in
              ("QualificationFinal.py","UdsInterruption.py","UdsDstRecovery.py",
               "CanEvidence.py","RunDatasetTests.py","BenchImage.py",
               "DatasetCases.py","PrepareDatasetTests.py","VerifyDatasetResults.py",
               "ArchiveDatasetEvidence.py","QualificationProgress.py",
               "tests/test_qualification_progress.py")}
    binding=dict(readback_sha256=runner.sha(args.readback),reference=ref,
                 recovery_sha256=runner.sha(source_path),fdr_sha256=runner.sha(fdr_path),
                 criteria_sha256=criteria)
    RESULTS.mkdir(parents=True,exist_ok=True)
    path=RESULTS/("QualificationFinal-"+datetime.now().strftime("%Y%m%d-%H%M%S-%f")+".json")
    report=dict(classification="BENCH_ONLY",binding=binding,cases={},status="RUNNING")
    if args.resume:
        previous=json.loads(args.resume.read_text(encoding="utf-8"))
        if args.reviewed_resume_sha256:
            if runner.sha(args.resume)!=args.reviewed_resume_sha256.lower():
                ap.error("Reviewed report SHA256 mismatch")
            try:
                if args.reviewed_resume_sha256.lower()==MSW_REVIEWED_SHA256:
                    plan=msw_plan(runner.ROOT/"C0_C/_debug/cen_hw/TTC2038/TTC2038.hex")
                    report["cases"],report["steps"]=reviewed_msw_resume(previous,binding,plan)
                    retry="MSW_10,MSW_50,MSW_90,MSW_before_validation"
                else:
                    report["cases"],report["steps"]=reviewed_dst_resume(previous,binding)
                    retry="DST_90"
            except ValueError as exc:
                ap.error(str(exc))
            report["reviewed_resume"]=dict(path=str(args.resume.resolve()),
                sha256=args.reviewed_resume_sha256.lower(),
                carried_cases=sorted(report["cases"]),retry=retry,
                old_criteria=previous["binding"]["criteria_sha256"])
        else:
            if previous.get("binding")!=binding or previous.get("status")=="ABORTED":
                ap.error("Resume requires identical reference and non-aborted report")
            report["cases"]=previous["cases"]
            report["steps"]=previous.get("steps",{})
            if "reviewed_resume" in previous:
                reviewed=previous["reviewed_resume"]
                if runner.sha(Path(reviewed["path"]))!=reviewed["sha256"]:
                    ap.error("Reviewed source report changed")
                report["reviewed_resume"]=reviewed
        if any(c.get("restoration")!="PASS" for c in report["cases"].values()):
            ap.error("Previous trial has unconfirmed restoration; resolve manually before a fresh campaign")
        for step in previous.get("steps",{}).values():
            if step.get("log") and runner.sha(Path(step["log"]))!=step.get("sha256"):
                ap.error("Previous step log changed")
            if step.get("report") and runner.sha(Path(step["report"]))!=step.get("report_sha256"):
                ap.error("Previous HW report changed")
            if step.get("artifact") and runner.sha(Path(step["artifact"]))!=step.get("artifact_sha256"):
                ap.error("Previous archive changed")
        archive_step=report["steps"].get("archive_matrix",{})
        if archive_step.get("status")=="PASS" and not archive_step.get("artifact"):
            ap.error("Previous matrix archive not bound to evidence")
    def save():
        nonlocal path
        path=runner.save_campaign_report(path,report)
    report["points"]={"1":dict(status="PASS",evidence=str(args.readback)),
        "2":dict(status="NOT_RUN"),"3":dict(status="NOT_RUN"),
        "4":dict(status="REVIEW",reason="Run existing sync_loss_after_ack; RAM injection not physical transport outage"),
        "5":dict(status="BLOCKED",reason="No qualified continuous physical reset trace"),
        "6":dict(status="NOT_RUN",reason="PC and HW phases separate"),
        "7":dict(status="REVIEW",reason="Safety approval required; see ECC_Qualification.md")}
    save()
    try:
        if args.resume and not args.reviewed_resume_sha256:
            report["points"].update({k:v for k,v in previous.get("points",{}).items() if k in ("4","6")})
        if args.execute_pc:
            current_reference(ref)
            run_pc(report,save)
            current_reference(ref)
        if (args.execute_uds or args.execute_hw) and phase_status(report.get("steps",{}),("python","cunit"))!="PASS":
            raise RuntimeError("Complete verified Python/CUnit phase before hardware tests (--execute-pc)")
        if args.execute_uds:
            current_reference(ref)
            run_interruptions(args,ref,source,save,report)
        if args.execute_hw:
            if any(c.get("restoration")!="PASS" for c in report["cases"].values()):
                raise RuntimeError("Unrestored UDS trial; no further hardware tests")
            # Do not let an old, restored REVIEW substitute for a fresh DST
            # diagnostic verdict when entering the next hardware phase.
            if any(name.startswith("DST_") and not dst_trial_pass(case)
                   for name,case in report["cases"].items()):
                raise RuntimeError("DST interruption evidence does not meet the binary contract; no further hardware tests")
            run_hw(args,ref,report,save)
        report["status"]="COMPLETED"
        update_points(report,CUTS)
        # Execution completion and Safety/physical verdict are separate.
        return 0 if report["qualification_status"] not in ("FAIL",) else 1
    except BaseException as exc:
        report.update(status="ABORTED",error=str(exc))
        raise
    finally:
        update_points(report,CUTS)
        save()
        print("Qualification report:",path,flush=True)
        for k,v in report["points"].items():
            print(k,v["status"],v.get("reason",""),flush=True)

if __name__=="__main__":
    sys.exit(main())
