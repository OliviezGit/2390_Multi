"""Offline regression tests for TRACE32 RCL adapter, no hardware writes."""
import json
import unittest
from unittest.mock import patch, Mock
from pathlib import Path
import tempfile
import RunDatasetTests as runner
from CanEvidence import CanEvidence

class Trace32RunnerTest(unittest.TestCase):
    def test_setup_can_reopen_closes_before_connecting(self):
        events=[]
        previous=Mock()
        previous.close.side_effect=lambda:events.append("close")
        fresh=Mock()
        def connect():
            events.append("connect")
            return fresh
        record={}
        self.assertIs(runner.reopen_setup_can(previous,connect,record),fresh)
        self.assertEqual(events,["close","connect"])
        self.assertEqual(record,dict(reason="setup_reset",closed=True,opened=True))

    def test_setup_can_reopen_fails_closed(self):
        previous=Mock()
        connect=Mock(side_effect=RuntimeError("Vector unavailable"))
        record={}
        with self.assertRaisesRegex(RuntimeError,"Vector unavailable"):
            runner.reopen_setup_can(previous,connect,record)
        previous.close.assert_called_once()
        self.assertTrue(record["closed"])
        self.assertFalse(record["opened"])

    def test_runs_sparse(self):
        self.assertEqual(list(runner.runs({10:1,11:2,13:3})),[(10,12),(13,14)])
        self.assertEqual(list(runner.runs({})),[])

    def test_short_read_rejected(self):
        class Debugger:
            class address:
                @staticmethod
                def from_string(value):
                    return value
            class memory:
                @staticmethod
                def read(address,length):
                    return bytes(length-1)
        with self.assertRaises(RuntimeError):
            runner.read_bytes(Debugger(),0x801fc000,0x801fc010)


    def test_msw_sectors_never_include_fds_or_brbl(self):
        self.assertEqual(runner.msw_sectors({0x80060000:1,0x801fbfff:2,0x80300000:3}),
                         [0x80060000,0x801f8000,0x80300000])
        for address in (0x80000000,0x801fc000,0x804fc000,0xAF000000):
            with self.assertRaises(ValueError):
                runner.msw_sectors({address:1})

    def test_final_erase_rejects_non_fds_before_setup(self):
        with patch.object(runner,"prepare_fds_flash") as setup:
            for indices in ((),(2,),(0,0),(-1,)):
                with self.assertRaises(ValueError):
                    runner.erase_fds(object(),indices,Path("."))
            setup.assert_not_called()

    def test_final_erase_exact_ranges(self):
        with tempfile.TemporaryDirectory() as tmp:
            dbg=Mock()
            dbg.fnc.side_effect=["FDS_ERASE_PREFLIGHT","OK","OK_USER"]
            commands=[]
            dbg.cmm.side_effect=lambda path,timeout: commands.append(
                Path(path.strip('"')).read_text(encoding="ascii"))
            with patch.object(runner,"prepare_fds_flash"):
                runner.erase_fds(dbg,(0,1),Path(tmp))
            self.assertEqual(commands,[
                "FLASH.Erase C:0xA01FC000--0xA01FFFFF\nENDDO\n",
                "FLASH.Erase C:0xA04FC000--0xA04FFFFF\nENDDO\n"])


    def test_battery_startup_error_limit_is_scoped_and_evidence_preserved(self):
        """255 received error frames close the startup port, not the 8th."""
        error=Mock(arbitration_id=0,data=b"",timestamp=1.0,
                   is_extended_id=False,is_error_frame=True,is_remote_frame=False)
        good=Mock(arbitration_id=0x18FECA1A,data=bytes(8),timestamp=2.0,
                  is_extended_id=True,is_error_frame=False,is_remote_frame=False)
        for count in (254,255):
            with self.subTest(count=count):
                bus=Mock()
                bus.recv.side_effect=[None]+[error]*count+[good]
                can=CanEvidence(bus,Mock(),max_errors=runner.CAN_MAX_ERRORS)
                record={}
                if count==255:
                    with self.assertRaisesRegex(RuntimeError,"CAN error limit reached"):
                        runner.wait_battery_dm1(can,record)
                    bus.shutdown.assert_called_once()
                    self.assertTrue(can.closed)
                else:
                    self.assertTrue(runner.wait_battery_dm1(can,record))
                    bus.shutdown.assert_not_called()
                    self.assertFalse(can.closed)
                self.assertEqual(can.max_errors,8)
                self.assertEqual(record["dm1_after"]["error_limit"],255)
                self.assertEqual(record["dm1_after"]["error_frames"],count)
                self.assertEqual(sum(f["error"] for f in record["dm1_after"]["frames"]),count)

    def test_battery_restart_requires_live_nominal_readback_and_clean_can(self):
        record=dict(off=[dict(power=False,confirmed=True)],off_state=dict(power=False),
                    on=[dict(power=True,confirmed=True)],on_state=dict(power=True),
                    final_state=dict(power=True),dm1_after=dict(dm1=[[]],error_frames=7))
        sample=dict(power=True,apps={a:dict(phase=8,ready=1) for a in runner.APPS})
        post=dict(fast_debugger_preflight=dict(phase_sample=sample),
                  ram_flash=dict(setup_reset=False,msw_match=True,fds_match=True,
                                 checks=[dict(expected=1,actual=1)]),
                  can=dict(status="PASS",dm1=[[]],frames=[dict(error=False)]),
                  final_state={"power":True,"STATE.TARGET()":"running"})
        def qualified():
            return all(runner.battery_restart_checks(record,post).values())
        # No MATCH shutdown phase is required for an abrupt power cut.
        # The recorded startup errors do not replace the clean final window.
        self.assertTrue(qualified())
        for obj,key,bad in (
                (record["off"][0],"confirmed",False),
                (record["on_state"],"power",False),
                (record["dm1_after"],"dm1",[]),
                (sample["apps"]["App01"],"ready",0),
                (sample["apps"]["App02"],"phase",7),
                (post["ram_flash"],"setup_reset",True),
                (post["ram_flash"],"msw_match",False),
                (post["ram_flash"],"fds_match",False),
                (post["ram_flash"]["checks"][0],"actual",0),
                (post["can"]["frames"][0],"error",True),
                (post["can"],"dm1",[]),
                (post["final_state"],"STATE.TARGET()","stopped")):
            with self.subTest(key=key):
                original=obj[key]
                obj[key]=bad
                self.assertFalse(qualified())
                obj[key]=original
        self.assertTrue(qualified())

    def test_pending_battery_requires_new_no_reset_evidence_only_for_battery(self):
        ref={"MSW":"same"}
        battery={"status":"PASS"}
        report=dict(references=ref,evidence_version=runner.FINAL_EVIDENCE_VERSION,
                    restoration="PASS",results={"battery_cut_restart":battery,
                                                "vehicle_mode_restart":{"status":"PASS"}})
        self.assertIn("battery_cut_restart",runner.select_final_cases("pending",ref,[report]))
        self.assertNotIn("vehicle_mode_restart",runner.select_final_cases("pending",ref,[report]))
        battery["transition"]={"battery_restart_evidence":{
            k:True for k in runner.BATTERY_RESTART_REQUIRED}}
        self.assertNotIn("battery_cut_restart",runner.select_final_cases("pending",ref,[report]))
        battery["transition"]["battery_restart_evidence"]["live_readback"]=False
        self.assertIn("battery_cut_restart",runner.select_final_cases("pending",ref,[report]))

    def test_target_power_strict_boolean(self):
        dbg=Mock()
        for raw,expected in ((True,True),(False,False),(1,True),(0,False),
                             ("TRUE",True),("FALSE",False)):
            dbg.fnc.return_value=raw
            self.assertIs(runner.target_power(dbg),expected)
        dbg.fnc.return_value="debug port fail"
        with self.assertRaises(RuntimeError):
            runner.target_power(dbg)

    def test_fast_preflight_hot_attach_and_symbols_without_reset(self):
        dbg=Mock()
        down={"power":True,"STATE.TARGET()":"system down"}
        running={"power":True,"STATE.TARGET()":"running"}
        record={}
        elf=Path("TTC2038.elf")
        with patch.object(runner,"target_state",side_effect=[down,running,running]), \
             patch.object(runner,"hot_attach_diagnostic",return_value={"port":"DAP2","errors":[]}) as attach:
            runner.prepare_fast_debugger(dbg,elf,record)
        attach.assert_called_once_with(dbg)
        self.assertEqual([x.args[0] for x in dbg.cmd.call_args_list],[
            "CORE.select 0.","SYStem.Option.DUALPORT ON",
            "Data.LOAD.auto "+runner.quote(elf)+" /NoCODE"])
        self.assertEqual(record["after_symbols"],running)

    def test_fast_preflight_reuses_running_session_and_reloads_symbols(self):
        dbg=Mock()
        running={"power":True,"STATE.TARGET()":"running"}
        with patch.object(runner,"target_state",return_value=running), \
             patch.object(runner,"hot_attach_diagnostic") as attach:
            runner.prepare_fast_debugger(dbg,Path("TTC2038.elf"),{})
        attach.assert_not_called()
        self.assertTrue(dbg.cmd.call_args.args[0].endswith(" /NoCODE"))

    def test_fast_preflight_rejects_power_loss_or_halted_target(self):
        for state in ({"power":False,"STATE.TARGET()":"system down"},
                      {"power":True,"STATE.TARGET()":"stopped"}):
            dbg=Mock()
            with patch.object(runner,"target_state",return_value=state), \
                 patch.object(runner,"hot_attach_diagnostic") as attach:
                with self.assertRaises(RuntimeError):
                    runner.prepare_fast_debugger(dbg,Path("TTC2038.elf"),{})
            attach.assert_not_called()
            dbg.cmd.assert_not_called()

    def test_fast_preflight_attach_failure_never_loads_symbols(self):
        dbg=Mock()
        record={}
        with patch.object(runner,"target_state",return_value={"power":True,"STATE.TARGET()":"system down"}), \
             patch.object(runner,"hot_attach_diagnostic",return_value={"port":None,"errors":["attach failed"]}):
            with self.assertRaises(RuntimeError):
                runner.prepare_fast_debugger(dbg,Path("TTC2038.elf"),record)
        self.assertIsNone(record["attach"]["port"])
        dbg.cmd.assert_not_called()

    def test_fast_confirmation_finishes_even_when_all_samples_run(self):
        running={"power":True,"reset":{"value":"False"},
                 "apps":{a:{"phase":8,"ready":1} for a in runner.APPS}}
        record={"phases":[]}
        confirm=Mock(side_effect=[False,True])
        with patch.object(runner,"phase_sample",return_value=running), \
             patch.object(runner.time,"sleep"):
            runner.observe_fast_cycle(Mock(),{},record,confirmed=confirm)
        self.assertTrue(record["operator_confirmed"])
        self.assertEqual(len(record["phases"]),2)
        self.assertEqual(runner.fast_phase_verdict(record),"REVIEW")

    def test_fast_confirmation_does_not_require_observed_power_off(self):
        def sample(phase,ready,power=True):
            return {"power":power,"reset":{"value":"False"},
                    "apps":{a:{"phase":phase,"ready":ready} for a in runner.APPS}}
        sequence=[sample(8,1),sample(9,0),sample(5,0),sample(8,1)]
        record={"phases":sequence,"operator_confirmed":True,
                "on_prompt":{"reason":"shutdown"}}
        self.assertEqual(runner.fast_phase_verdict(record),"PASS")
        record["on_prompt"]={"reason":"power_lost"}
        self.assertEqual(runner.fast_phase_verdict(record),"REVIEW")
        record["on_prompt"]={"reason":"shutdown"}
        for power in (False,None):
            record["phases"]=[*sequence[:2],sample(5,0,power),sequence[-1]]
            self.assertEqual(runner.fast_phase_verdict(record),"REVIEW")
        record["phases"]=sequence
        record["on"]=[{"power":False},{"power":True}]
        self.assertEqual(runner.fast_phase_verdict(record),"REVIEW")
        record["on"]=[{"power":True}]
        record["final_debugger"]={"attach":{"port":"DAP2"}}
        self.assertEqual(runner.fast_phase_verdict(record),"REVIEW")

    def test_fast_prompt_waits_for_shutdown_or_power_loss(self):
        def sample(power,a=None,b=None):
            return {"power":power,"apps":{"App01":{"phase":a},"App02":{"phase":b}}}
        for trigger,reason in ((sample(True,10,8),"shutdown"),(sample(False),"power_lost")):
            with self.subTest(reason=reason):
                record={"phases":[]}
                with patch.object(runner,"phase_sample",side_effect=[
                        sample(True,8,8),trigger,sample(True,8,8)]), \
                     patch.object(runner.time,"sleep"):
                    runner.observe_fast_cycle(Mock(),{},record,
                                              confirmed=Mock(side_effect=[False,False,True]))
                self.assertEqual(record["on_prompt"]["reason"],reason)
                self.assertEqual(record["on_prompt"]["phases"],{
                    a:trigger["apps"][a]["phase"] for a in runner.APPS})
                self.assertTrue(record["operator_confirmed"])

    def test_cold_shutdown_accepts_missed_phase9_only_with_power_and_live_checks(self):
        def sample(a,b,power=True):
            return {"power":power,"apps":{"App01":{"phase":a},"App02":{"phase":b}}}
        record=dict(phases=[sample(8,8),sample(10,9),sample(11,11),
                            {"power":False,"apps":{}}],
                    off=[{"power":False,"confirmed":True}],off_state={"power":False},
                    on=[{"power":True,"confirmed":True}],on_state={"power":True},
                    final_state={"power":True},dm1_after={"dm1":[[]],"frames":[]})
        post=dict(fast_debugger_preflight={"phase_sample":sample(8,8)},
                  ram_flash=dict(setup_reset=False,msw_match=True,fds_match=True,
                                 checks=[{"expected":1,"actual":1}]),
                  can=dict(status="PASS",frames=[]))
        self.assertEqual(runner.cold_shutdown_verdict(record,post),"PASS")
        self.assertFalse(record["cold_shutdown_evidence"]["app_shutdown_captured"]["App01"])
        self.assertTrue(record["cold_shutdown_evidence"]["app_shutdown_captured"]["App02"])
        # A RUN-to-RUN sequence is not an observed shutdown.
        sequence=record["phases"]
        record["phases"]=[sample(8,8),sample(8,10),{"power":False,"apps":{}}]
        self.assertEqual(runner.cold_shutdown_verdict(record,post),"REVIEW")
        record["phases"]=sequence
        record["off"][0]["confirmed"]=False
        self.assertEqual(runner.cold_shutdown_verdict(record,post),"REVIEW")
        record["off"][0]["confirmed"]=True
        post["ram_flash"]["setup_reset"]=True
        self.assertEqual(runner.cold_shutdown_verdict(record,post),"REVIEW")
        post["ram_flash"]["setup_reset"]=False
        post["ram_flash"]["fds_match"]=False
        self.assertEqual(runner.cold_shutdown_verdict(record,post),"REVIEW")

    def test_fast_observation_timeout_not_dataset_failure(self):
        record={"phases":[]}
        with self.assertRaises(runner.FastObservationIncomplete) as ctx:
            runner.observe_fast_cycle(Mock(),{},record,confirmed=lambda:False,timeout=0)
        report={"results":{}}
        runner.record_campaign_abort(report,"fast_kl15_restart",ctx.exception)
        self.assertEqual(report["results"]["fast_kl15_restart"]["status"],"REVIEW")
        self.assertEqual(report["status"],"ABORTED")

    def test_fast_ctrl_c_is_review_not_fail(self):
        report={"results":{}}
        runner.record_campaign_abort(report,"fast_kl15_restart",KeyboardInterrupt())
        self.assertEqual(report["results"]["fast_kl15_restart"]["status"],"REVIEW")

    def test_vehicle_timing_uses_only_expected_extended_cyclic_message(self):
        frames=[dict(direction="RX",id="18FF001A",extended=True,error=False,remote=False,time=i*0.05)
                for i in range(101)]
        frames.append(dict(direction="RX",id="18FF0003",extended=True,time=99.0))
        result=runner.vehicle_can_timing(frames,5.0)
        self.assertTrue(result["coverage_ok"])
        self.assertEqual(result["count"],101)
        self.assertEqual(result["excessive_gaps"],0)
        self.assertAlmostEqual(result["max_gap_ms"],50.0)
        del frames[50]
        result=runner.vehicle_can_timing(frames,5.0)
        self.assertEqual(result["excessive_gaps"],1)
        self.assertAlmostEqual(result["max_gap_ms"],100.0)
        self.assertFalse(runner.vehicle_can_timing(frames,20.0)["coverage_ok"])

    def test_vehicle_verdict_requires_both_off_on_observations_and_continuous_ready(self):
        def sample(count):
            return dict(power=True,reset={"value":"False"},
                        apps={a:dict(phase=8,ready=1,off_cycles=count) for a in runner.APPS})
        record=dict(phases=[sample(0),sample(100),sample(0)],operator_confirmed=True,
                    cyclic_can=dict(coverage_ok=True,excessive_gaps=0,error_frames=0),dm1=[[]])
        self.assertEqual(runner.vehicle_verdict(record),"PASS")
        record["phases"][1]["apps"]["App02"]["off_cycles"]=0
        self.assertEqual(runner.vehicle_verdict(record),"REVIEW")
        record["phases"][1]["apps"]["App02"]["off_cycles"]=100
        record["phases"][1]["apps"]["App02"]["phase"]=9
        self.assertEqual(runner.vehicle_verdict(record),"FAIL")
        record["phases"][1]["apps"]["App02"]["phase"]=8
        record["phases"][1]["apps"]["App01"]["ready"]=0
        self.assertEqual(runner.vehicle_verdict(record),"FAIL")
        record["phases"][1]["apps"]["App01"]["ready"]=1
        record["cyclic_can"]["excessive_gaps"]=1
        self.assertEqual(runner.vehicle_verdict(record),"FAIL")
        record["cyclic_can"]["excessive_gaps"]=0
        record["dm1"]=[[(9016,31)]]
        self.assertEqual(runner.vehicle_verdict(record),"FAIL")
        record["dm1"]=[[]]
        del record["phases"][1]["apps"]["App01"]["ready"]
        self.assertEqual(runner.vehicle_verdict(record),"REVIEW")

    def test_vehicle_selection_and_operator_abort(self):
        self.assertEqual(runner.select_final_cases("vehicle_mode_restart",{},[]),["vehicle_mode_restart"])
        report={"results":{}}
        runner.record_campaign_abort(report,"vehicle_mode_restart",runner.FastObservationIncomplete("timeout"))
        self.assertEqual(report["results"]["vehicle_mode_restart"]["status"],"REVIEW")
        self.assertEqual(report["status"],"ABORTED")
        report={"results":{"vehicle_mode_restart":{"vehicle_mode":{
            "observation_started":True,"violations":["App02 phase changed"]}}}}
        runner.record_campaign_abort(report,"vehicle_mode_restart",KeyboardInterrupt())
        self.assertEqual(report["results"]["vehicle_mode_restart"]["status"],"FAIL")

    def test_phase_sample_preserves_phase_when_ready_read_fails(self):
        dbg=Mock()
        with patch.object(runner,"target_power",return_value=True), \
             patch.object(runner,"optional_fnc",return_value={"value":"False"}), \
             patch.object(runner,"read_value",side_effect=[9,RuntimeError("read"),8,1]):
            sample=runner.phase_sample(dbg,{})
        self.assertEqual(sample["apps"]["App01"]["phase"],9)
        self.assertIn("ready_error",sample["apps"]["App01"])
        self.assertEqual(sample["apps"]["App02"]["ready"],1)

    def test_power_transition_requires_two_matching_observations(self):
        dbg=Mock()
        dbg.fnc.side_effect=[True,False,True,False,False]
        samples=[]
        with patch.object(runner.time,"sleep"):
            runner.wait_target_power(dbg,False,samples)
        self.assertEqual(dbg.fnc.call_count,5)
        self.assertEqual(samples[-1]["power"],False)
        self.assertTrue(samples[-1]["confirmed"])
        self.assertEqual(dbg.cmd.call_count,0)

    def test_power_timeout_never_confirms_state(self):
        dbg=Mock()
        dbg.fnc.return_value=True
        samples=[]
        with patch.object(runner.time,"sleep"), \
             patch.object(runner.time,"monotonic",side_effect=[0,0,1,2]):
            with self.assertRaises(TimeoutError):
                runner.wait_target_power(dbg,False,samples,timeout=2)
        self.assertFalse(any(x.get("confirmed") for x in samples))
        self.assertEqual(dbg.cmd.call_count,0)


    def test_select_final_cases_preserves_old_content_evidence(self):
        ref={"MSW":"same"}
        reports=[{"references":ref,"restoration":"PASS","results":{
            "dst_only_preservation":{"status":"PASS"},
            "kl15_shutdown_restart":{"status":"PASS"}}},
            {"references":{"MSW":"different"},"evidence_version":3,"results":{
            "erased_FDS0":{"status":"PASS"}}}]
        selected=runner.select_final_cases("pending",ref,reports)
        self.assertNotIn("dst_only_preservation",selected)
        self.assertIn("kl15_shutdown_restart",selected)
        self.assertNotIn("erased_FDS0",selected)
        self.assertIn("warm_reset_nominal",selected)

    def test_routine_selection_excludes_experimental_and_direct_reset(self):
        for selection in (None, "all", "pending"):
            with self.subTest(selection=selection):
                selected = runner.select_final_cases(selection, {}, [])
                self.assertEqual(selected, list(runner.STANDARD_FINAL_CASES))
                self.assertFalse(set(selected) & runner.EXPERIMENTAL_CASES)
        for name in runner.UNSUPPORTED_RESET_CASES:
            with self.assertRaisesRegex(ValueError, "native MATCH"):
                runner.select_final_cases(name, {}, [])
        self.assertEqual(runner.select_final_cases("interrupted_DST_active_write", {}, []),
                         ["interrupted_DST_active_write"])

    def test_selection_latest_verdict_and_names(self):
        ref={"MSW":"same"}
        reports=[dict(references=ref,evidence_version=3,restoration="PASS",results={
            "warm_reset_nominal":{"status":status}}) for status in ("PASS","FAIL")]
        self.assertIn("warm_reset_nominal",runner.select_final_cases("pending",ref,reports))
        self.assertEqual(runner.select_final_cases("erased",ref,[]),list(runner.ERASED_CASES))
        self.assertEqual(runner.select_final_cases("erased_FDS1,erased_FDS1",ref,[]),["erased_FDS1"])
        with self.assertRaises(ValueError):
            runner.select_final_cases("nonsense",ref,[])

    def test_lifecycle_requires_both_applications_and_restart(self):
        samples=[{"apps":{"App01":{"phase":a},"App02":{"phase":b}}}
                 for a,b in ((8,8),(9,8),(10,9),(7,7),(8,8))]
        self.assertTrue(runner.shutdown_observed(samples))
        self.assertTrue(runner.restart_observed(samples))
        self.assertFalse(runner.restart_observed(samples[:-2]+samples[-1:]))
        self.assertFalse(runner.shutdown_observed([samples[0],samples[-1]]))

    def test_reset_response_requires_matching_ecu_and_subfunction(self):
        self.assertEqual(runner.reset_response((1,b"\x02\x51\x03"),1),"5103")
        self.assertEqual(runner.reset_response((1,b"\x03\x7f\x11\x33"),1),"7f1133")
        for data in (b"\x02\x51\x01",b"\x03\x7f\x11\x78",b"\x03\x7f\x22\x33"):
            self.assertIsNone(runner.reset_response((1,data),1))
        self.assertIsNone(runner.reset_response((2,b"\x02\x51\x03"),1))

    def test_kernel_reset_exact_registers_and_mapping_guard(self):
        self.assertEqual(runner.core_reset_registers(0),(0xF880D000,0xF880D004))
        self.assertEqual(runner.core_reset_registers(1),(0xF882D000,0xF882D004))
        with self.assertRaises(ValueError):
            runner.core_reset_registers(2)
        for returns in ((2,), (1,1), (1,RuntimeError("CORE_ID inaccessible"))):
            dbg=Mock()
            dbg.fnc.side_effect=returns
            with self.assertRaises(ValueError):
                runner.independent_reset(dbg,"App01",{})
            self.assertEqual([x.args[0] for x in dbg.cmd.call_args_list],["CORE.select 0."])


    def test_pending_requires_restoration_proof(self):
        ref={"MSW":"same"}
        reports=[dict(references=ref,evidence_version=runner.FINAL_EVIDENCE_VERSION,restoration="BLOCKED",
                      results={"blank_FDS0":{"status":"PASS"}})]
        self.assertIn("blank_FDS0",runner.select_final_cases("pending",ref,reports))
        reports[0]["results"]["blank_FDS0_restoration"]={"status":"PASS"}
        self.assertNotIn("blank_FDS0",runner.select_final_cases("pending",ref,reports))

    def test_trap_address_evidence_never_assumes_class(self):
        snap={"cores":{"App01":{"DEADD":{"value":"0xA01FC000"},
                               "PC":{"value":"0x80000000"},"BTV":{"value":"0x80000100"},
                               "D15":{"value":"2"}}}}
        evidence=runner.trap_fds_evidence(snap,(0,))
        self.assertEqual(len(evidence),1)
        self.assertEqual(evidence[0]["erased_FDS"],0)
        self.assertIsNone(evidence[0]["trap_class"])
        self.assertEqual(runner.trap_fds_evidence(snap,(1,)),[])
        snap["cores"]["App01"]["PC"]={"value":"0x80000180"}
        self.assertEqual(runner.trap_fds_evidence(snap,(0,))[0]["trap_class"],4)

    def test_kernel_reset_status_must_change_on_selected_cpu_only(self):
        dbg=Mock()
        dbg.fnc.side_effect=[2,1]  # TRACE32 physical 2; silicon CPU1
        before={"scu":8,"cpu0":0,"cpu1":0}
        after={"scu":8,"cpu0":0,"cpu1":4}
        with patch.object(runner,"reset_status",side_effect=[before,after]), \
             patch.object(runner,"read_sfr",side_effect=[0,1]):
            self.assertTrue(runner.independent_reset(dbg,"App02",{}))
        self.assertEqual([x.args[0] for x in dbg.cmd.call_args_list],
                         ["CORE.select 1.","PER.Set.simple D:0xF882D004 %Long 0x1",
                          "PER.Set.simple D:0xF882D000 %Long 0x1"])
        self.assertEqual([x.args[0] for x in dbg.fnc.call_args_list],
                         ["CORE.LOGICALTOPHYSICAL(CORE())","Data.Long(D:0xF883FE1C)"])


    def test_kernel_reset_rejects_nonsoftware_or_nontarget_reset(self):
        before={"scu":0,"cpu0":0,"cpu1":0}
        for after in ({"scu":0,"cpu0":0,"cpu1":0},
                      {"scu":0,"cpu0":0,"cpu1":2},
                      {"scu":0,"cpu0":0,"cpu1":6},
                      {"scu":0,"cpu0":0,"cpu1":5},
                      {"scu":0,"cpu0":4,"cpu1":4},
                      {"scu":16,"cpu0":0,"cpu1":4}):
            with self.subTest(after=after):
                dbg=Mock()
                dbg.fnc.side_effect=[2,1]
                with patch.object(runner,"reset_status",side_effect=[before,after]), \
                     patch.object(runner,"read_sfr",side_effect=[0,1]):
                    self.assertFalse(runner.independent_reset(dbg,"App02",{}))

    def test_kernel_reset_blocks_any_latched_status_or_request(self):
        for status in (1,2,4,6):
            with self.subTest(status=status):
                dbg=Mock()
                dbg.fnc.side_effect=[2,1]
                with patch.object(runner,"reset_status",return_value={"scu":0,"cpu0":0,"cpu1":status}):
                    with self.assertRaises(ValueError):
                        runner.independent_reset(dbg,"App02",{})
                dbg.cmd.assert_called_once_with("CORE.select 1.")


    def test_warm_reset_retains_response_and_post_restart_dm1(self):
        dbg,can=Mock(),Mock()
        can.tx,can.rx=0x18DA1AF4,0x18DAF41A
        can.dm1,can.frames=[],[]
        def sample(a,b,power=True):
            return dict(power=power,apps={"App01":{"phase":a},"App02":{"phase":b}})
        states=iter([sample(9,8),sample(7,9),sample(8,1),sample(8,8),sample(8,8)])
        calls=[0]
        def receive(timeout):
            calls[0]+=1
            if calls[0]==1:
                return can.rx,b"\x02\x51\x03"
            if calls[0]==6:
                can.dm1.append(set())
            return None
        can.receive.side_effect=receive
        record=dict(phases=[sample(8,8)],response=None)
        with patch.object(runner,"phase_sample",side_effect=lambda *a: next(states)), \
             patch.object(runner.time,"sleep"):
            status,reason=runner.observe_warm_reset(dbg,can,{},record)
        self.assertEqual(status,"PASS")
        self.assertEqual(record["response"],"5103")
        self.assertEqual(record["reset_scope"],"App01+App02")
        self.assertEqual(record["history"],{"App01":[8,9,7,8],"App02":[8,9,1,8]})
        self.assertEqual(record["dm1"],[[]])
        self.assertEqual(can.start_window.call_count,1)
        can.send.assert_called_once_with([2,0x11,0x03])

    def test_warm_reset_distinguishes_power_loss_and_refusal(self):
        dbg,can=Mock(),Mock()
        can.tx,can.rx=1,2
        can.dm1,can.frames=[],[{"id":"test"}]
        can.receive.return_value=None
        record=dict(phases=[],response=None)
        with patch.object(runner,"phase_sample",return_value={"power":False,"apps":{}}):
            status,reason=runner.observe_warm_reset(dbg,can,{},record)
        self.assertEqual(status,"FAIL")
        self.assertIn("POWER OFF",reason)
        self.assertEqual(record["frames"],[{"id":"test"}])
        can.receive.return_value=(2,b"\x03\x7f\x11\x33")
        record=dict(phases=[],response=None)
        status,reason=runner.observe_warm_reset(dbg,can,{},record)
        self.assertEqual(status,"BLOCKED")
        self.assertIn("7f1133",reason)

    def test_warm_reset_timeout_without_dm1(self):
        dbg,can=Mock(),Mock()
        can.tx,can.rx=1,2
        can.dm1,can.frames=[],[]
        can.receive.return_value=None
        record=dict(phases=[],response=None)
        with patch.object(runner.time,"monotonic",side_effect=[0,46]):
            status,reason=runner.observe_warm_reset(dbg,can,{},record)
        self.assertEqual(status,"FAIL")
        self.assertIn("Aucun DM1",reason)
        self.assertEqual(can.start_window.call_count,1)


    def test_init_diagnostic_reads_existing_symbols_without_target_commands(self):
        dbg=Mock()
        dbg.fnc.return_value=True
        dbg.variable.read.return_value=Mock(value="R_OKAY")
        def aliases(dbg,elf,keys):
            return {key:"qualified."+key for key in keys}
        with patch.object(runner,"resolve",side_effect=aliases):
            data=runner.capture_init_diagnostic(dbg,Path("TTC2038.elf"))
        self.assertEqual(data["apps"]["App01"]["m_eLinCreateResult"]["value"],"R_OKAY")
        self.assertEqual(data["apps"]["App02"]["m_eSyncState"]["value"],"R_OKAY")
        self.assertTrue(all(call.args[0] in ("CORE.select 0.","CORE.select 1.")
                            for call in dbg.cmd.call_args_list))
        dbg.cmm.assert_not_called()
        dbg.variable.write.assert_not_called()

    def test_init_diagnostic_no_ram_access_when_power_off(self):
        dbg=Mock()
        dbg.fnc.return_value=False
        with patch.object(runner,"resolve") as resolver:
            result=runner.capture_init_diagnostic(dbg,Path("TTC2038.elf"))
        self.assertIn("error",result)
        resolver.assert_not_called()
        dbg.variable.read.assert_not_called()
        dbg.cmd.assert_not_called()


    def test_warm_reset_requires_coordinated_restart_of_both_apps(self):
        def samples(sequence):
            return [dict(power=True,apps={"App01":{"phase":a},"App02":{"phase":b}})
                    for a,b in sequence]
        # App01 announces the restart; App02 runs its own native shutdown (phase 9).
        coordinated=samples(((8,8),(9,8),(11,9),(3,9),(7,2),(8,7),(8,8)))
        self.assertTrue(runner.warm_restart_observed(coordinated))
        self.assertTrue(runner.warm_restart_observed(samples(((8,8),(9,9),(7,7),(8,8)))))
        # The defect observed on the bench: App02 stays in RUN, latch retained.
        self.assertFalse(runner.warm_restart_observed(samples(((8,8),(9,8),(7,8),(8,8)))))
        # The rejected ECU reset: App02 restarts from RUN without its shutdown phase.
        self.assertFalse(runner.warm_restart_observed(samples(((8,8),(9,8),(3,2),(7,7),(8,8)))))
        # App02 shutdown preceding the App01 shutdown is not caused by 11 03.
        self.assertFalse(runner.warm_restart_observed(samples(((8,8),(8,9),(9,3),(7,8),(8,8)))))
        # Incomplete restarts, unread App02 phases and power loss are not proof.
        self.assertFalse(runner.warm_restart_observed(coordinated[:-1]))
        self.assertFalse(runner.warm_restart_observed([coordinated[0],coordinated[-1]]))
        unread=samples(((8,8),(9,8),(7,8),(8,8)))
        unread[2]["apps"]["App02"]={"phase_error":"read failed"}
        self.assertFalse(runner.warm_restart_observed(unread))
        coordinated[2]["power"]=False
        self.assertFalse(runner.warm_restart_observed(coordinated))
        self.assertFalse(runner.warm_restart_observed([]))

    def test_warm_reset_state_requires_both_latches_cleared(self):
        checks=[(a,s,v) for a in runner.APPS for s,v in (
            ("m_boReady",1),("m_boRevoked",0),("m_tDataset.eStatus",0))]
        checks.append(("App02","m_tDataset.tBlock.u32Revision",7))
        values={(a,s):v for a,s,v in checks}
        dbg=Mock()
        with patch.object(runner,"read_value",side_effect=lambda d,a,s,al: values[a,s]):
            results=runner.warm_reset_state_checks(dbg,checks,{})
        # Only the restart state fields are read; no write or reset command.
        self.assertEqual(len(results),6)
        self.assertTrue(runner.warm_reset_state_ok(results))
        dbg.variable.write.assert_not_called()
        # A retained App02 revocation latch must not pass.
        values["App02","m_boRevoked"]=1
        with patch.object(runner,"read_value",side_effect=lambda d,a,s,al: values[a,s]):
            self.assertFalse(runner.warm_reset_state_ok(runner.warm_reset_state_checks(dbg,checks,{})))
        # An unreadable latch or a missing expectation is not proof either.
        with patch.object(runner,"read_value",side_effect=RuntimeError("read failed")):
            self.assertFalse(runner.warm_reset_state_ok(runner.warm_reset_state_checks(dbg,checks,{})))
        values["App02","m_boRevoked"]=0
        partial=[c for c in checks if c[:2]!=("App02","m_boRevoked")]
        with patch.object(runner,"read_value",side_effect=lambda d,a,s,al: values[a,s]):
            self.assertFalse(runner.warm_reset_state_ok(runner.warm_reset_state_checks(dbg,partial,{})))

    def test_old_warm_reset_pass_does_not_skip_new_contract(self):
        ref={"MSW":"same"}
        report=dict(references=ref,evidence_version=runner.FINAL_EVIDENCE_VERSION,restoration="PASS",results={
            "warm_reset_nominal":{"status":"PASS"},
            # Keep the battery result qualified under its own current contract
            # while checking that old warm-reset evidence remains insufficient.
            "battery_cut_restart":{"status":"PASS","transition":{
                "battery_restart_evidence":{k:True for k in runner.BATTERY_RESTART_REQUIRED}}}})
        pending=runner.select_final_cases("pending",ref,[report])
        self.assertIn("warm_reset_nominal",pending)
        self.assertNotIn("battery_cut_restart",pending)
        # A PASS obtained under the App01-only contract (App02 kept RUN) stays insufficient.
        report["results"]["warm_reset_nominal"]["warm_reset"]={"reset_scope":"App01"}
        self.assertIn("warm_reset_nominal",runner.select_final_cases("pending",ref,[report]))
        report["results"]["warm_reset_nominal"]["warm_reset"]={"reset_scope":"App01+App02"}
        self.assertNotIn("warm_reset_nominal",runner.select_final_cases("pending",ref,[report]))


    def test_load_msw_requires_explicit_final_program_authorization(self):
        for args in (["--load-msw"],["--final-hw","--load-msw"],
                     ["--program","--load-msw"],["--diagnose-init","--load-msw"]):
            with patch.object(runner.sys,"argv",["runner",*args]), \
                 self.assertRaises(SystemExit) as error:
                runner.main()
            self.assertEqual(error.exception.code,2)

    def test_core_pc_uses_typed_program_address(self):
        dbg=Mock()
        dbg.fnc.side_effect=[1,0,0x800BBC64]
        dbg.fnc.symbol_name.return_value=r"\TTC2038\Global\IoDrvTrapHandler"
        value=runner.core_pc_evidence(dbg,"App01")
        self.assertEqual(value["pc_hex"],"0x800BBC64")
        self.assertEqual([x.args[0] for x in dbg.fnc.call_args_list],
                         ["CORE.LOGICALTOPHYSICAL(CORE())","Data.Long(D:0xF881FE1C)",
                          "Data.Long(D:0xF881FE08)"])
        self.assertTrue(value["symbol"].endswith("IoDrvTrapHandler"))
        dbg.address.from_string.assert_called_once_with("P:0x800BBC64")
        dbg.fnc.symbol_name.assert_called_once_with(dbg.address.from_string.return_value)
        dbg.cmd.assert_not_called()
        dbg.variable.write.assert_not_called()


    def test_programmed_blank_selection_is_separate_from_erasure(self):
        names=["blank_FDS0","blank_FDS1","blank_FDS0_FDS1"]
        self.assertEqual(runner.select_final_cases("blank",{},[]),names)
        self.assertEqual(runner.select_final_cases("blank_FDS0",{},[]),names[:1])
        self.assertFalse(set(names)&set(runner.select_final_cases("erased",{},[])))
        self.assertTrue(set(names)<=set(runner.select_final_cases("pending",{},[])))

    def test_core_sfr_snapshot_uses_verified_cpu1_bank(self):
        dbg=Mock()
        dbg.fnc.side_effect=["2","1","2148252360","65539","1612447872"]
        values=runner.core_sfr_snapshot(dbg,"App02",("PC","PIETR","PIEAR"))
        self.assertEqual(values["CORE_ID"],{"value":"1"})
        self.assertEqual(values["PC"],{"value":"2148252360"})
        self.assertEqual(values["PIETR"],{"value":"65539"})
        self.assertEqual([x.args[0] for x in dbg.fnc.call_args_list],
                         ["CORE.LOGICALTOPHYSICAL(CORE())","Data.Long(D:0xF883FE1C)",
                          "Data.Long(D:0xF883FE08)","Data.Long(D:0xF8839214)",
                          "Data.Long(D:0xF8839210)"])
        dbg.cmd.assert_not_called()

    def test_core_sfr_snapshot_rejects_unverified_bank(self):
        for returns,count in ((["2"],1),(["1","1"],2),
                              (["1",RuntimeError("unreadable")],2)):
            with self.subTest(returns=returns):
                dbg=Mock()
                dbg.fnc.side_effect=returns
                values=runner.core_sfr_snapshot(dbg,"App01",("PC","PIETR"))
                self.assertIn("mapping_error",values)
                self.assertIn("error",values["PC"])
                self.assertIn("error",values["PIETR"])
                self.assertEqual(dbg.fnc.call_count,count)
                dbg.cmd.assert_not_called()

    def test_trap_snapshot_no_register_reads_when_power_off(self):
        dbg=Mock()
        with patch.object(runner,"target_state",return_value={"power":False}):
            values=runner.trap_snapshot(dbg)
        self.assertIn("error",values)
        self.assertEqual(values["cores"],{})
        dbg.fnc.assert_not_called()
        dbg.cmd.assert_not_called()

    def test_preflight_silent_old_msw_recovers_before_identity(self):
        can=Mock()
        can.frames=[]
        can.read_did.return_value=b"\x62\xf1\x80"+bytes(16)
        silent={"dm1":[],"frames":[]}
        healthy={"dm1":[[]],"frames":[]}
        def recover():
            can.read_did.assert_not_called()
            return healthy
        recovery=Mock(side_effect=recover)
        self.assertEqual(runner.preflight_boot(can,silent,recovery),can.read_did.return_value)
        recovery.assert_called_once_with()
        can.read_did.assert_called_once_with(0xF180)

    def test_preflight_healthy_does_not_cycle(self):
        can=Mock()
        can.frames=[]
        can.read_did.return_value=b"\x62\xf1\x80"+bytes(16)
        recover=Mock()
        runner.preflight_boot(can,{"dm1":[[]],"frames":[]},recover)
        recover.assert_not_called()

    def test_preflight_refuses_silence_without_recovery_or_after_recovery(self):
        can=Mock()
        silent={"dm1":[],"frames":[]}
        for recover in (None,Mock(return_value=silent)):
            with self.assertRaisesRegex(RuntimeError,"BMS absent"):
                runner.preflight_boot(can,silent,recover)
        can.read_did.assert_not_called()

    def test_preflight_can_error_never_triggers_recovery(self):
        can,recover=Mock(),Mock()
        with self.assertRaisesRegex(RuntimeError,"Erreurs CAN0"):
            runner.preflight_boot(can,{"dm1":[],"frames":[{"error":True}]},recover)
        recover.assert_not_called()
        can.read_did.assert_not_called()

    def test_preflight_invalid_identity_after_recovery_is_rejected(self):
        can=Mock()
        can.frames=[]
        can.read_did.return_value=b"\x7f\x22\x22"
        recover=Mock(return_value={"dm1":[[]],"frames":[]})
        with self.assertRaisesRegex(RuntimeError,"BRBL invalide"):
            runner.preflight_boot(can,{"dm1":[],"frames":[]},recover)
        recover.assert_called_once_with()

    def test_preflight_can_errors_during_recovery_or_f180_are_rejected(self):
        can=Mock()
        can.read_did.return_value=b"\x62\xf1\x80"+bytes(16)
        recover=Mock(return_value={"dm1":[[]],"frames":[{"error":True}]})
        with self.assertRaisesRegex(RuntimeError,"Erreurs CAN0"):
            runner.preflight_boot(can,{"dm1":[],"frames":[]},recover)
        can.read_did.assert_not_called()
        can.frames=[{"error":True}]
        with self.assertRaisesRegex(RuntimeError,"pendant F180"):
            runner.preflight_boot(can,{"dm1":[[]],"frames":[]})


    def test_evidence_retries_temporary_windows_replace_lock(self):
        with tempfile.TemporaryDirectory() as tmp:
            path=Path(tmp)/"HW-test.json"
            path.write_text('{"status":"RUNNING"}',encoding="utf-8")
            replace=Path.replace
            attempts=[]
            def locked_then_ok(source,destination):
                attempts.append(source)
                self.assertEqual(json.loads(path.read_text(encoding="utf-8"))["status"],"RUNNING")
                if len(attempts)<3:
                    raise PermissionError("Simulated Windows sharing violation")
                return replace(source,destination)
            with patch.object(Path,"replace",new=locked_then_ok), \
                 patch.object(runner.time,"sleep") as pause:
                runner.write_evidence(path,{"status":"COMPLETED"})
            self.assertEqual(len(attempts),3)
            self.assertEqual(pause.call_count,2)
            self.assertEqual(json.loads(path.read_text(encoding="utf-8")),{"status":"COMPLETED"})
            self.assertEqual(list(path.parent.glob(path.stem+".*.tmp")),[])

    def test_evidence_persistent_lock_preserves_previous_and_new_snapshot(self):
        with tempfile.TemporaryDirectory() as tmp:
            path=Path(tmp)/"HW-test.json"
            path.write_text('{"status":"RUNNING"}',encoding="utf-8")
            with patch.object(Path,"replace",side_effect=PermissionError("locked")) as replace, \
                 patch.object(runner.time,"sleep") as pause:
                with self.assertRaises(runner.EvidenceWriteError) as caught:
                    runner.write_evidence(path,{"status":"ABORTED"})
            self.assertEqual(replace.call_count,41)
            self.assertEqual(pause.call_count,40)
            self.assertEqual(json.loads(path.read_text(encoding="utf-8")),{"status":"RUNNING"})
            snapshot=caught.exception.snapshot
            self.assertNotEqual(snapshot,path.with_suffix(".tmp"))
            self.assertEqual(snapshot.parent,path.parent)
            self.assertEqual(json.loads(snapshot.read_text(encoding="utf-8")),
                             {"status":"ABORTED"})

    def test_evidence_retries_temporary_write_lock(self):
        with tempfile.TemporaryDirectory() as tmp:
            path=Path(tmp)/"HW-test.json"
            write=Path.write_text
            attempts=[]
            def locked_then_ok(source,*args,**kwargs):
                attempts.append(source)
                if len(attempts)==1:
                    raise PermissionError("Temporary file locked")
                return write(source,*args,**kwargs)
            with patch.object(Path,"write_text",new=locked_then_ok), \
                 patch.object(runner.time,"sleep") as pause:
                runner.write_evidence(path,{"status":"PASS"})
            self.assertEqual(len(attempts),2)
            self.assertEqual(pause.call_count,1)
            self.assertEqual(json.loads(path.read_text(encoding="utf-8")),{"status":"PASS"})



    def test_locked_campaign_report_switches_to_unique_recovery_json(self):
        with tempfile.TemporaryDirectory() as tmp:
            path=Path(tmp)/"HW-test.json"
            path.write_text('{"status":"RUNNING"}',encoding="utf-8")
            replace=Path.replace
            def locked_primary(source,destination):
                if destination==path:
                    raise PermissionError("locked primary")
                return replace(source,destination)
            report={"status":"COMPLETED","results":{"case":{"status":"PASS"}}}
            with patch.object(Path,"replace",new=locked_primary), patch.object(runner.time,"sleep"):
                recovery=runner.save_campaign_report(path,report)
            self.assertNotEqual(recovery,path)
            self.assertEqual(recovery.suffix,".json")
            self.assertEqual(sorted([recovery,path]),[path,recovery])
            self.assertEqual(json.loads(path.read_text(encoding="utf-8"))["status"],"RUNNING")
            saved=json.loads(recovery.read_text(encoding="utf-8"))
            self.assertEqual(saved,report)
            self.assertEqual(saved["results"]["case"]["status"],"PASS")
            self.assertEqual(saved["report_io_events"][0]["original"],str(path))
            # The next save uses the new path, with no overwrite of the locked original.
            self.assertEqual(runner.save_campaign_report(recovery,report),recovery)

    def test_unique_snapshots_never_overwrite_another_failed_snapshot(self):
        with tempfile.TemporaryDirectory() as tmp:
            path=Path(tmp)/"HW-test.json"
            paths=[]
            with patch.object(Path,"replace",side_effect=PermissionError("locked")), patch.object(runner.time,"sleep"):
                for number in (1,2):
                    with self.assertRaises(runner.EvidenceWriteError) as caught:
                        runner.write_evidence(path,{"number":number})
                    paths.append(caught.exception.snapshot)
            self.assertNotEqual(paths[0],paths[1])
            self.assertEqual([json.loads(p.read_text(encoding="utf-8"))["number"] for p in paths],[1,2])

    def test_campaign_report_io_error_does_not_create_functional_failure(self):
        for status,expected in (("RUNNING","BLOCKED"),("PASS","PASS"),("FAIL","FAIL"),("REVIEW","REVIEW")):
            with self.subTest(status=status):
                report={"results":{"case":{"status":status,"raw":"retained"}}}
                runner.record_campaign_abort(report,"case",runner.CampaignReportError(Path("test.json"),"locked"))
                self.assertEqual(report["results"]["case"]["status"],expected)
                self.assertEqual(report["results"]["case"]["raw"],"retained")
                self.assertEqual(report["status"],"ABORTED")
                self.assertEqual(report["error_kind"],"REPORT_IO")
                self.assertEqual(report["restoration"],"BLOCKED")

    def test_case_evidence_empty_baseline_scope_does_not_contaminate_case(self):
        baseline={}
        active={"status":"RUNNING","baseline":baseline}
        runner.store_case_evidence(active,"ram_flash",{"status":"nominal"},baseline)
        runner.store_case_evidence(active,"can",{"dm1":[]},baseline)
        self.assertNotIn("ram_flash",active)
        self.assertNotIn("can",active)
        self.assertEqual(baseline["ram_flash"],{"status":"nominal"})
        runner.store_case_evidence(active,"can",None)
        self.assertIsNone(active["can"])
        self.assertEqual(baseline["can"],{"dm1":[]})

    def test_recovery_report_failure_preserves_completed_snapshot(self):
        with tempfile.TemporaryDirectory() as tmp:
            path=Path(tmp)/"HW-test.json"
            path.write_text('{"status":"RUNNING"}',encoding="utf-8")
            with patch.object(Path,"replace",side_effect=PermissionError("locked")), patch.object(runner.time,"sleep"):
                with self.assertRaises(runner.CampaignReportError) as caught:
                    runner.save_campaign_report(path,{"status":"PASS"})
            self.assertNotEqual(caught.exception.path,path)
            self.assertEqual(json.loads(caught.exception.path.read_text(encoding="utf-8"))["status"],"PASS")
            self.assertEqual(json.loads(path.read_text(encoding="utf-8"))["status"],"RUNNING")

    def test_evidence_other_io_errors_not_retried(self):
        with tempfile.TemporaryDirectory() as tmp:
            path=Path(tmp)/"HW-test.json"
            with patch.object(Path,"replace",side_effect=OSError("I/O error")) as replace, \
                 patch.object(runner.time,"sleep") as pause:
                with self.assertRaises(OSError):
                    runner.write_evidence(path,{"status":"PASS"})
            replace.assert_called_once()
            pause.assert_not_called()


class SyncInjectionObservationTest(unittest.TestCase):
    def test_owner_write_without_receiver_effect_is_blocked(self):
        from RunDatasetTests import sync_injection_observation
        samples=[dict(owner_valid=0,consumer_valid=1,consumer_revoked=0,
                      phase={"apps":{"App01":{"ready":1}}})]
        result=sync_injection_observation(samples,"App01")
        self.assertTrue(result["owner_invalidated"])
        self.assertEqual(result["status"],"BLOCKED")

    def test_transient_owner_write_can_be_missed_but_receiver_latch_observed(self):
        from RunDatasetTests import sync_injection_observation
        samples=[dict(owner_valid=1,consumer_valid=1,consumer_revoked=1,
                      phase={"apps":{"App01":{"ready":0}}})]
        result=sync_injection_observation(samples,"App01")
        self.assertFalse(result["owner_invalidated"])
        self.assertTrue(result["consumer_revocation_observed"])
        self.assertEqual(result["status"],"REVIEW")

    def test_no_observed_invalidation_is_blocked_not_fail(self):
        from RunDatasetTests import sync_injection_observation
        samples=[dict(owner_valid=1,consumer_valid=1,consumer_revoked=0,
                      phase={"apps":{"App02":{"ready":1}}})]
        self.assertEqual(sync_injection_observation(samples,"App02")["status"],"BLOCKED")

    def test_receiver_copy_invalidation_is_review_not_pass(self):
        from RunDatasetTests import sync_injection_observation
        samples=[dict(owner_valid=1,consumer_valid=0,consumer_revoked=0,
                      phase={"apps":{"App02":{"ready":1}}})]
        self.assertEqual(sync_injection_observation(samples,"App02")["status"],"REVIEW")


class RemainingQualificationTest(unittest.TestCase):
    def test_exact_remaining_scope(self):
        from RunDatasetTests import select_final_cases
        self.assertEqual(select_final_cases("remaining",{},[]),[
            "uds_nvm_persistence","sync_loss_after_ack","interrupted_DST_active_write",
            "interrupted_MSW_active_write","erased_FDS0","erased_FDS1","erased_FDS0_FDS1"])

    def test_persistence_not_implicit_in_standard(self):
        from RunDatasetTests import select_final_cases
        self.assertNotIn("uds_nvm_persistence",select_final_cases("all",{},[]))


class UdsRecoveryGuardTest(unittest.TestCase):
    def test_only_two_known_u8_mismatches_may_enter_recovery(self):
        from RunDatasetTests import UDS_NVM_ITEMS,uds_recovery_mismatches
        checks=[dict(app=app,symbol=symbol,expected=1,actual=2)
                for app,_,symbol in UDS_NVM_ITEMS]
        self.assertEqual(uds_recovery_mismatches(checks),[])
        other=dict(app="App01",symbol="m_boReady",expected=1,actual=0)
        self.assertEqual(uds_recovery_mismatches(checks+[other]),[other])
        invalid=dict(checks[0],actual=256)
        self.assertEqual(uds_recovery_mismatches([invalid]),[invalid])


class ImmediatePersistenceOrderTest(unittest.TestCase):
    def test_no_warm_reset_or_kl15_shutdown_before_direct_k30(self):
        # Guard the orchestration ordering as well as native CUnit behavior.
        import inspect
        from RunDatasetTests import run_final_hw
        source=inspect.getsource(run_final_hw)
        body=source.split("    def uds_nvm_persistence(",1)[1].split("    def interrupted_write(",1)[0]
        self.assertLess(body.index('power_cycle("+BAT",require_live=False)'),
                        body.index("observe_warm_reset("))
        self.assertNotIn('power_cycle("KL15"',body)
        self.assertEqual(body.count('power_cycle("+BAT",require_live=False)'),2)
        self.assertIn("restore_battery_cycle",body)
        self.assertIn("restart=False",body)


class InitialRelayPowerTest(unittest.TestCase):
    def test_initial_state_does_not_require_outputs_on(self):
        for initial in ({"K30":False,"K15":False},{"K30":True,"K15":True},
                        {"K30":True,"K15":False},{"K30":False,"K15":True}):
            with self.subTest(initial=initial):
                states=dict(initial)
                events=[]
                relay=Mock(initial=dict(initial))
                def set_output(name,on,record):
                    events.append((name,on))
                    states[name]=on
                    record.setdefault("relay",[]).append({"relay_readback":dict(states)})
                relay.set.side_effect=set_output
                dbg=Mock()
                with patch.object(runner,"target_state",side_effect=lambda d:{"power":all(states.values())}), \
                     patch.object(runner,"target_power",side_effect=lambda d:all(states.values())), \
                     patch.object(runner,"wait_target_power") as wait, \
                     patch.object(runner.time,"sleep"),patch("builtins.print"):
                    record={}
                    runner.initialise_relay_power(dbg,relay,record,3)
                self.assertEqual(events,[("K15",False),("K30",False),("K30",True),("K15",True)])
                self.assertEqual([c.args[1] for c in wait.call_args_list],[False,True])
                self.assertEqual(record["status"],"PASS")
                self.assertEqual(record["initial_outputs"],initial)

    def test_off_not_confirmed_prevents_reenergizing(self):
        relay=Mock(initial={"K30":True,"K15":True})
        states=dict(relay.initial)
        def set_output(name,on,record):
            states[name]=on
            record.setdefault("relay",[]).append({"relay_readback":dict(states)})
        relay.set.side_effect=set_output
        with patch.object(runner,"target_state",return_value={"power":True}), \
             patch.object(runner,"wait_target_power",side_effect=TimeoutError("OFF not confirmed")), \
             patch("builtins.print"):
            with self.assertRaises(TimeoutError):
                runner.initialise_relay_power(Mock(),relay,{},3)
        self.assertEqual([c.args[:2] for c in relay.set.call_args_list],
                         [("K15",False),("K30",False)])


class K30DischargeTest(unittest.TestCase):
    def test_confirmed_off_hold(self):
        record = {}
        with patch.object(runner, "target_power", side_effect=[False, False]), \
             patch.object(runner.time, "sleep") as pause:
            runner.hold_confirmed_k30_off(Mock(), record)
        pause.assert_called_once_with(1.0)
        self.assertEqual(record["k30_off_hold"]["status"], "PASS")
        self.assertEqual(record["k30_off_hold"]["requested_seconds"], 1.0)

    def test_early_power_on_refused(self):
        for states in ([True], [False, True]):
            with self.subTest(states=states):
                record = {}
                with patch.object(runner, "target_power", side_effect=states), \
                     patch.object(runner.time, "sleep"):
                    with self.assertRaises(RuntimeError):
                        runner.hold_confirmed_k30_off(Mock(), record)
                self.assertEqual(record["k30_off_hold"]["status"], "FAIL")

    def test_all_cold_paths_share_hold_but_not_fast_k15(self):
        import inspect
        source = inspect.getsource(runner.run_final_hw)
        body = source.split("    def power_cycle(", 1)[1].split(
            "    def lifecycle_case(", 1)[0]
        fast, normal = body.split("        if relay is None:", 1)
        self.assertNotIn("hold_confirmed_k30_off", fast)
        self.assertIn('if supply == "K30":\n                hold_confirmed_k30_off', normal)
        self.assertLess(normal.index("wait_target_power(dbg,False"),
                        normal.index("hold_confirmed_k30_off"))
        self.assertLess(normal.index("hold_confirmed_k30_off"),
                        normal.index("relay.set(supply, True"))
        self.assertIn("hold_confirmed_k30_off", inspect.getsource(runner.initialise_relay_power))
        self.assertIn("hold_confirmed_k30_off", inspect.getsource(runner.native_commit_attempt))

    def test_flash_commit_timing_uses_same_native_command(self):
        dbg = Mock()
        commit = Path("Commit.cmm")
        with patch.object(runner.time, "monotonic", side_effect=[10.0, 10.25]), \
             patch("builtins.print") as output:
            runner.timed_flash_commit(dbg, commit, "FDS0")
        dbg.cmm.assert_called_once_with(runner.quote(commit), timeout=120)
        self.assertIn("0.250 s", output.call_args.args[0])


class WaitProgressTest(unittest.TestCase):
    def test_automatic_on_timeout_only(self):
        self.assertEqual(runner.power_on_timeout(Mock()), 10.0)
        self.assertEqual(runner.power_on_timeout(None), 120)
        self.assertEqual(runner.power_on_timeout(None,45), 45)

    def test_progress_rate_limit(self):
        with patch("builtins.print") as output:
            self.assertEqual(runner.wait_progress("DM1", 0, 1, 20, 2), 2)
            output.assert_not_called()
            self.assertEqual(runner.wait_progress("DM1", 0, 2, 20, 2), 4)
            self.assertIn("2.0/20 s", output.call_args.args[0])

    def test_dm1_timeout_preserved(self):
        can=Mock()
        can.dm1=[]
        with patch.object(runner.time,"monotonic",side_effect=[0,0,2,20]), \
             patch("builtins.print") as output:
            self.assertFalse(runner.wait_dm1(can,True,timeout=runner.RESTART_DM1_TIMEOUT))
        self.assertEqual(can.receive.call_count,2)
        self.assertTrue(any("TIMEOUT (20 s)" in str(call) for call in output.call_args_list))

    def test_power_confirmation_logs_success(self):
        with patch.object(runner,"target_power",return_value=True), \
             patch.object(runner.time,"monotonic",side_effect=[0,0,0.1]), \
             patch.object(runner.time,"sleep"), patch("builtins.print") as output:
            samples=[]
            runner.wait_target_power(Mock(),True,samples,timeout=10)
        self.assertTrue(samples[-1]["confirmed"])
        self.assertTrue(any("POWER ON confirme" in str(call) for call in output.call_args_list))


    def test_automatic_off_and_shutdown_budgets(self):
        relay=Mock()
        self.assertEqual(runner.power_off_timeout(relay),10)
        self.assertEqual(runner.power_off_timeout(relay,shutdown=True),20)
        self.assertEqual(runner.power_off_timeout(None),120)
        self.assertEqual(runner.power_off_timeout(None,shutdown=True),120)
        self.assertEqual(runner.RESTART_DM1_TIMEOUT,20)
        self.assertEqual(runner.WARM_RESET_TIMEOUT,20)
        self.assertEqual(runner.RELAY_FAST_RECOVERY_TIMEOUT,20)
        self.assertEqual(runner.WAIT_PROGRESS_SECONDS,2)


class RetainedTrapEvidenceTest(unittest.TestCase):
    def capture(self, blocks, elf=None, power=True, baseline=None):
        dbg=Mock()
        dbg.memory.read.side_effect=blocks
        with patch.object(runner,"sha",return_value=elf or runner.RETAINED_TRAP_ELF_SHA256), \
             patch.object(runner,"target_power",return_value=power), patch("builtins.print"):
            report=runner.capture_retained_traps(dbg,Path("TTC2038.elf"),(0,),baseline)
        dbg.cmd.assert_not_called()
        return report,dbg

    def record(self):
        raw=bytearray(792)
        raw[0:2]=(0x1234).to_bytes(2,"little")
        raw[2:4]=(0xEDCB).to_bytes(2,"little")
        raw[4:8]=(42).to_bytes(4,"little")
        raw[12:16]=(0xA01FC000).to_bytes(4,"little")
        raw[16:20]=(4).to_bytes(4,"little")
        raw[24:26]=bytes((4,2))
        return bytes(raw)

    def test_exact_elf_guard(self):
        report,dbg=self.capture([],elf="different")
        self.assertEqual(report["status"],"SKIPPED")
        dbg.memory.read.assert_not_called()

    def test_power_guard(self):
        report,dbg=self.capture([],power=False)
        self.assertEqual(report["status"],"SKIPPED")
        dbg.memory.read.assert_not_called()

    def test_stable_records_and_candidate(self):
        raw=self.record()
        baseline={"records":{"safe":{"status":"CAPTURED","raw_hex":bytes(792).hex()}}}
        report,dbg=self.capture([raw,raw,raw,raw],baseline=baseline)
        self.assertEqual(report["status"],"CAPTURED")
        item=report["records"]["safe"]
        self.assertTrue(item["marker"]["complement_ok"])
        self.assertTrue(item["changed_from_baseline"])
        self.assertEqual(item["candidate"]["address_in_erased_FDS"],[0])
        self.assertEqual(item["candidate"]["trap_class"],4)
        self.assertEqual(item["candidate"]["tin"],2)
        self.assertEqual(item["raw_hex"],raw.hex())
        self.assertEqual(dbg.memory.read.call_count,4)
        self.assertEqual([x.args[0] for x in dbg.address.from_string.call_args_list],
                         ["D:0xB0010000","D:0xB0010320"])

    def test_unstable_and_short_reads_are_not_valid_candidates(self):
        raw=self.record()
        report,_=self.capture([raw,bytes(792),b"short"])
        self.assertEqual(report["status"],"INCOMPLETE")
        self.assertEqual(report["records"]["safe"]["status"],"UNSTABLE")
        self.assertNotIn("candidate",report["records"]["safe"])
        self.assertEqual(report["records"]["nonsafe"]["status"],"ERROR")

    def test_invalid_marker_not_interpreted(self):
        raw=bytes(792)
        report,_=self.capture([raw,raw,raw,raw])
        item=report["records"]["safe"]
        self.assertFalse(item["marker"]["complement_ok"])
        self.assertNotIn("candidate",item)


class ErasedTrapAttachTest(unittest.TestCase):
    def test_hot_attach_checks_both_cores(self):
        dbg=Mock()
        state={"power":True,"STATE.TARGET()":"running"}
        snapshots=[{"CORE_ID":{"value":"0"}},{"CORE_ID":{"value":"1"}}]
        with patch.object(runner,"target_state",return_value=state), \
             patch.object(runner,"core_sfr_snapshot",side_effect=snapshots) as sample:
            result=runner.verify_hot_attach(dbg)
        self.assertEqual(list(result["cores"]),list(runner.APPS))
        self.assertEqual([x.args[1] for x in sample.call_args_list],list(runner.APPS))
        self.assertEqual(dbg.cmd.call_args.args[0],"CORE.select 0.")

    def test_hot_attach_rejects_system_down(self):
        dbg=Mock()
        with patch.object(runner,"target_state",return_value={"power":True,"STATE.TARGET()":"system down"}):
            with self.assertRaisesRegex(RuntimeError,"not operational"):
                runner.verify_hot_attach(dbg)
        dbg.cmd.assert_not_called()

    def test_hot_attach_rejects_inaccessible_core(self):
        with patch.object(runner,"target_state",return_value={"power":True,"STATE.TARGET()":"running"}), \
             patch.object(runner,"core_sfr_snapshot",return_value={"mapping_error":"target system down"}):
            with self.assertRaisesRegex(RuntimeError,"App01"):
                runner.verify_hot_attach(Mock())

    def test_failed_attach_tries_other_port_without_reset(self):
        dbg=Mock()
        with patch.object(runner,"target_power",return_value=True), \
             patch.object(runner,"verify_hot_attach",side_effect=[RuntimeError("down"),{"cores":{}}]), \
             patch.object(runner,"HOT_ATTACH_RETRY_SECONDS",0), patch("builtins.print"):
            result=runner.hot_attach_diagnostic(dbg)
        self.assertEqual(result["port"],"JTAG")
        self.assertEqual(result["errors"][0]["port"],"DAP2")
        self.assertNotIn("SYStem.Up",[c.args[0] for c in dbg.cmd.call_args_list])

    def test_fresh_trap_requires_expected_owner(self):
        item=dict(status="CAPTURED",changed_from_baseline=True,marker={"complement_ok":True},
                  candidate={"core_idx":1,"trap_class":4,"tin":6})
        self.assertTrue(runner.fresh_retained_trap({"records":{"safe":item}},(1,)))
        self.assertFalse(runner.fresh_retained_trap({"records":{"safe":item}},(0,)))
        item["changed_from_baseline"]=False
        self.assertFalse(runner.fresh_retained_trap({"records":{"safe":item}},(1,)))

    def test_reproduction_exact_elf_guard(self):
        dbg=Mock()
        record={}
        with patch.object(runner,"sha",return_value="other"):
            runner.reproduce_erased_trap(dbg,Path("."),(1,),{},record,Mock())
        self.assertEqual(record["status"],"SKIPPED")
        dbg.cmd.assert_not_called()

    def test_reproduction_before_copy_trap_and_record_ready(self):
        dbg=Mock()
        record={}
        save=Mock()
        with patch.object(runner,"sha",return_value=runner.RETAINED_TRAP_ELF_SHA256), \
             patch.object(runner,"initialize_target") as init, \
             patch.object(runner,"stopped_core_pc",side_effect=[0x80060000,0x80301C72,0x800C8896,0x800C8D0E]), \
             patch.object(runner,"target_power",return_value=True), \
             patch.object(runner,"core_sfr_snapshot",return_value={}), \
             patch.object(runner,"capture_retained_traps",return_value={}), \
             patch.object(runner,"trap_snapshot",return_value={}), \
             patch.object(runner.time,"sleep"), patch("builtins.print"):
            runner.reproduce_erased_trap(dbg,Path("."),(1,),{},record,save)
        init.assert_called_once_with(dbg,Path("."),start=False)
        self.assertEqual(record["status"],"TRAP_OBSERVED")
        self.assertEqual([e["label"] for e in record["events"]],
                         ["before_memcpy","trap_handler_entry","trap_record_ready"])
        commands=[c.args[0] for c in dbg.cmd.call_args_list]
        self.assertEqual(sum(c.startswith("Break.Set") for c in commands),4)
        self.assertEqual(sum(c.startswith("Break.Delete") for c in commands),4)
        self.assertTrue(all("/Onchip" in c and "/CORE 1." in c for c in commands
                            if c.startswith("Break.Set") or c.startswith("Break.Delete")))
        self.assertFalse(record["cleanup_errors"])

    def test_reproduction_cleanup_failure_blocks_restoration(self):
        dbg=Mock()
        def command(cmd):
            if cmd.startswith("Break.Delete"):
                raise RuntimeError("connection lost")
        dbg.cmd.side_effect=command
        record={}
        with patch.object(runner,"sha",return_value=runner.RETAINED_TRAP_ELF_SHA256), \
             patch.object(runner,"initialize_target"), \
             patch.object(runner,"stopped_core_pc",side_effect=[0x80060000,0x80301C72]), \
             patch.object(runner,"target_power",return_value=True), \
             patch.object(runner,"core_sfr_snapshot",return_value={}), patch("builtins.print"):
            with self.assertRaisesRegex(RuntimeError,"restoration inhibited"):
                runner.reproduce_erased_trap(dbg,Path("."),(1,),{},record,Mock())
        self.assertTrue(record["cleanup_errors"])


class CanRecoveryPreparationTest(unittest.TestCase):
    def test_explicit_recovery_preparation_leaves_power_off_and_exports_dst(self):
        with tempfile.TemporaryDirectory() as tmp:
            folder=Path(tmp)/"fixtures"
            nominal=folder/"nominal_excel"
            nominal.mkdir(parents=True)
            image=nominal/"DST.hex"
            image.write_bytes(b"validated nominal fixture")
            manifest={"cases":{"nominal_excel":{"dst_sha256":runner.sha(image)}}}
            dbg=Mock()
            relay=Mock()
            record={}
            events=[]
            def erase(dbg_arg,indices,output):
                events.append(("erase",indices))
                self.assertEqual((Path(tmp)/"recovery"/"DST.BMS_MultiC.hex").read_bytes(),
                                 image.read_bytes())
                (output/"erase_native.json").write_text(json.dumps([{"status":"PASS"}]))
            def switch(supply,on,rec):
                events.append((supply,on))
                rec.setdefault("relay",[]).append({"relay_readback":{"K30":supply=="K15","K15":False}})
            relay.set.side_effect=switch
            with patch.object(runner,"target_power",return_value=True), \
                 patch.object(runner,"erase_fds",side_effect=erase), \
                 patch.object(runner,"wait_target_power") as wait, \
                 patch.object(runner,"hold_confirmed_k30_off") as hold, \
                 patch.object(runner,"target_state",return_value={"power":False}),patch("builtins.print"):
                runner.prepare_can_recovery_fault(dbg,relay,folder,manifest,(1,),Path(tmp)/"recovery",record,Mock())
            self.assertEqual(events,[("erase",(1,)),("K15",False),("K30",False)])
            self.assertEqual(record["status"],"PREPARED")
            self.assertFalse(record["automatic_restoration"])
            self.assertEqual(record["recovery_sha256"],runner.sha(image))
            wait.assert_called_once_with(dbg,False,record["off"],timeout=runner.RELAY_POWER_OFF_TIMEOUT)
            hold.assert_called_once_with(dbg,record)
            dbg.cmd.assert_not_called()

    def test_no_erase_if_recovery_image_hash_is_wrong(self):
        with tempfile.TemporaryDirectory() as tmp:
            folder=Path(tmp)
            (folder/"nominal_excel").mkdir()
            (folder/"nominal_excel"/"DST.hex").write_bytes(b"wrong")
            manifest={"cases":{"nominal_excel":{"dst_sha256":"not the hash"}}}
            with patch.object(runner,"target_power",return_value=True), \
                 patch.object(runner,"erase_fds") as erase:
                with self.assertRaisesRegex(RuntimeError,"hash mismatch"):
                    runner.prepare_can_recovery_fault(Mock(),Mock(),folder,manifest,(0,),folder/"recovery",{},Mock())
            erase.assert_not_called()

    def test_requires_relay_and_exact_sector_selection(self):
        for relay,indices in ((None,(0,)),(Mock(),(2,)),(Mock(),())):
            with patch.object(runner,"erase_fds") as erase:
                with self.assertRaises(ValueError):
                    runner.prepare_can_recovery_fault(Mock(),relay,Path("."),{},indices,Path("."),{},Mock())
            erase.assert_not_called()

    def test_recovery_preparation_rejects_multiple_cases_or_msw_load(self):
        for extra in (["--case","erased"],["--case","erased_FDS1","--load-msw"],
                      ["--case","erased_FDS0,erased_FDS1"]):
            with patch.object(runner.sys,"argv",["runner","--final-hw","--program","--relay-id","HURTM",
                                                "--prepare-can-recovery"]+extra):
                with self.assertRaises(SystemExit) as exc:
                    runner.main()
                self.assertEqual(exc.exception.code,2)



class EccRecoveryVerdictTest(unittest.TestCase):
    def make_evidence(self, core):
        boot=bytes.fromhex("62f1800102")
        identity=bytes(range(16))
        payload=bytes([1<<core,2,1,1,core,4,6,27])+bytes(12)
        response=(b"\x62\xfd\x10"+payload).hex()
        dm1=[[(9001+8*core,31),(9088+core,31)]]
        raw={"uds":{"F180":boot.hex(),"F181":"62f181"+identity.hex(),
                    "F182":"7f2222","FD10":response},"dm1":dm1,"frames":[]}
        observation={"dm1":dm1,"duration":60.0,"frames":[
            {"id":"18ECFF1A","data":"200a0002ff cafe00".replace(" ",""),
             "time":float(i),"direction":"RX","extended":True}
            for i in range(60)]}
        return boot,identity,raw,observation

    def test_exact_fd10_decoder_and_dual_erase(self):
        boot,identity,raw,obs=self.make_evidence(0)
        decoded=runner.decode_ecc_trap_did(raw["uds"]["FD10"])
        self.assertEqual((decoded["mask"],decoded["core"],decoded["ttc_trap"]),(1,0,27))
        for indices in ((0,),(0,1)):
            result=runner.ecc_recovery_verdict(indices,raw,obs,raw,boot,identity)
            self.assertEqual(result["functional_status"],"PASS",result["errors"])
            self.assertFalse(result["reset_count_proven"])
            self.assertEqual(result["fds1_status"],"NOT_CHECKED")
        for invalid in ("7f2231","62fd10","62fd10"+"00"*21):
            with self.assertRaises(ValueError):
                runner.decode_ecc_trap_did(invalid)

    def test_cpu1_and_unexpected_trap_dtc(self):
        boot,identity,raw,obs=self.make_evidence(1)
        result=runner.ecc_recovery_verdict((1,),raw,obs,raw,boot,identity)
        self.assertEqual(result["functional_status"],"PASS",result["errors"])
        raw["dm1"]=[[(9009,31),(9089,31),(9088,31)]]
        self.assertEqual(runner.ecc_recovery_verdict((1,),raw,obs,raw,boot,identity)["functional_status"],"FAIL")

    def test_missing_recovery_and_diagnostic_gap_fail(self):
        boot,identity,raw,obs=self.make_evidence(0)
        self.assertEqual(runner.ecc_recovery_verdict((0,),raw,None,None,boot,identity)["functional_status"],"FAIL")
        obs["frames"]=[f for f in obs["frames"] if not 10<=f["time"]<=15]
        self.assertEqual(runner.ecc_recovery_verdict((0,),raw,obs,raw,boot,identity)["functional_status"],"FAIL")

    def test_business_can_and_changed_fd10_fail(self):
        boot,identity,raw,obs=self.make_evidence(0)
        obs["frames"].append({"direction":"RX","id":"18FF001A","extended":True})
        self.assertEqual(runner.ecc_recovery_verdict((0,),raw,obs,raw,boot,identity)["functional_status"],"FAIL")
        boot,identity,raw,obs=self.make_evidence(0)
        final=json.loads(json.dumps(raw))
        final["uds"]["FD10"]=final["uds"]["FD10"][:-2]+"01"
        self.assertEqual(runner.ecc_recovery_verdict((0,),raw,obs,final,boot,identity)["functional_status"],"FAIL")



class EccRemainingTest(unittest.TestCase):
    def make_degraded(self,core,status=2):
        boot=bytes.fromhex("62f180"+"00"*16)
        identity=bytes(range(16))
        did=bytes([1<<core,status,4,core,core,4,6,27])+bytes(12)
        data=dict(uds={"F180":boot.hex(),"F181":"62f181"+identity.hex(),
                       "F182":"7f2222","FD10":"62fd10"+did.hex()},
                  dm1=[[(9001+8*core,31),(9088+core,31)]],frames=[])
        return boot,identity,data

    def test_select_only_remaining_ecc(self):
        names=runner.select_final_cases("ecc_remaining",{},[])
        self.assertEqual(names,list(runner.ECC_REMAINING_CASES))
        self.assertFalse(set(names)&set(runner.ERASED_CASES))
        self.assertFalse(set(names)&set(runner.STANDARD_FINAL_CASES))

    def test_soft_reset_empty_retains_record_but_cold_requires_record(self):
        boot,identity,before=self.make_degraded(1)
        initial=runner.ecc_transition_sample((1,),before,boot,identity,cold=True)
        self.assertEqual(initial["status"],"PASS",initial)
        _,_,after=self.make_degraded(1,1)
        soft=runner.ecc_transition_sample((1,),after,boot,identity,initial["fd10"])
        self.assertEqual(soft["status"],"PASS",soft)
        self.assertEqual(runner.ecc_transition_sample((1,),after,boot,identity,cold=True)["status"],"FAIL")
        after["uds"]["FD10"]=after["uds"]["FD10"][:-2]+"01"
        self.assertEqual(runner.ecc_transition_sample((1,),after,boot,identity,initial["fd10"])["status"],"FAIL")

    def test_degraded_fast_t15_ready_zero(self):
        phases=[{"power":True,"reset":{"value":"FALSE"},"apps":{
            a:{"phase":p,"ready":0} for a in runner.APPS}} for p in (8,9,7,8)]
        record=dict(phases=phases,operator_confirmed=True,on_prompt={"reason":"shutdown"})
        self.assertEqual(runner.fast_phase_verdict(record,expected_ready=0),"PASS")
        self.assertEqual(runner.fast_phase_verdict(record),"REVIEW")

    def test_ro_verdict_requires_correct_nrc_and_authorization(self):
        original=b"unchanged"
        for reply,status in ((b"\x7f\x2e\x31","PASS"),(b"\x6e\xfd\x10","FAIL"),
                             (b"\x7f\x2e\x33","PASS"),(b"\x7f\x2e\x13","BLOCKED")):
            self.assertEqual(runner.ecc_ro_verdict(original,reply,original,{"status":"PASS"}),status)
        self.assertEqual(runner.ecc_ro_verdict(original,b"\x7f\x2e\x31",original,{"status":"BLOCKED"}),"BLOCKED")
        self.assertEqual(runner.ecc_ro_verdict(original,b"\x7f\x2e\x31",b"changed",{"status":"PASS"}),"FAIL")

    def test_nominal_recovery_check_requires_empty_fd10_and_business_can(self):
        expected={k:"62"+k.lower()+"00"*16 for k in ("F180","F181","F182")}
        data=dict(uds={**expected,"FD10":"62fd10"+"0001"+"00"*18},
                  frames=[dict(direction="RX",id="18FF001A",extended=True)],dm1=[[]])
        self.assertEqual(runner.nominal_ecc_sample(data,expected)["status"],"PASS")
        data["dm1"]=[[(9088,31)]]
        self.assertEqual(runner.nominal_ecc_sample(data,expected)["status"],"FAIL")

    def test_can_recovery_reference_checks_image_hash(self):
        with tempfile.TemporaryDirectory() as tmp:
            d=Path(tmp)
            image=d/"DST.BMS_MultiC.hex"
            image.write_bytes(b"fixture")
            expected={k:"62"+k.lower()+"00"*16 for k in ("F180","F181","F182")}
            report=dict(classification="BENCH_ONLY",scope="recovery_preparation",
                status="AWAITING_CAN_RECOVERY",restoration="NOT_RUN",selected=["erased_FDS0"],references={},
                results={"initialisation":{"status":"PASS","can":{"actual_uds":expected}},
                    "erased_FDS0":{"status":"PREPARED","automatic_restoration":False,
                        "recovery_image":str(image),"recovery_sha256":runner.sha(image)}})
            path=d/"Recovery.json"
            path.write_text(json.dumps(report),encoding="utf-8")
            self.assertEqual(runner.recovery_verification_reference(path)["case"],"erased_FDS0")
            image.write_bytes(b"wrong")
            with self.assertRaisesRegex(ValueError,"hash mismatch"):
                runner.recovery_verification_reference(path)



class EccFastDm1ActivationTest(unittest.TestCase):
    def evidence(self):
        def frame(identifier,payload,t):
            return dict(direction="RX",id=identifier,data=payload,time=t,extended=True,error=False,remote=False)
        frames=[frame("18FECA1A","00ff00000000ffff",101.0),
                frame("18FECA1A","00ff00000000ffff",102.0)]
        for t in (102.6,103.0):
            frames.extend((frame("1CECFF1A","200a0002ffcafe00",t),
                           frame("1CEBFF1A","0104ff29231f0380",t+.06),
                           frame("1CEBFF1A","02231f03ffffffff",t+.12)))
        return dict(frames=frames,dm1=[[],[],[[9001,31],[9088,31]],[[9001,31],[9088,31]]])

    def test_initial_empty_and_two_complete_bams(self):
        data=self.evidence()
        result=runner.ecc_fast_dm1_sample(data,{(9001,31),(9088,31)},100.0)
        self.assertEqual(result["status"],"PASS",result)
        self.assertEqual(result["initial_empty"],2)
        self.assertEqual(result["matching"],2)
        self.assertAlmostEqual(result["first_matching_seconds"],2.72)

    def test_late_missing_or_disappearing_dm1_fails(self):
        data=self.evidence()
        self.assertEqual(runner.ecc_fast_dm1_sample(data,{(9001,31),(9088,31)},97.0)["status"],"FAIL")
        data["frames"].append(dict(direction="RX",id="18FECA1A",data="00ff00000000ffff",
                                    time=104.0,extended=True))
        data["dm1"].append([])
        self.assertEqual(runner.ecc_fast_dm1_sample(data,{(9001,31),(9088,31)},100.0)["status"],"FAIL")

    def test_saved_snapshots_must_match_raw_bam(self):
        data=self.evidence()
        data["frames"].pop()
        self.assertEqual(runner.ecc_fast_dm1_sample(data,{(9001,31),(9088,31)},100.0)["status"],"FAIL")
