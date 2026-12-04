"""Offline tests of V5 orchestration and archive cleanup; no hardware."""
import json
from pathlib import Path
import sys
import tempfile
import unittest
from contextlib import ExitStack
from types import ModuleType
from unittest.mock import Mock, patch
import zipfile

import RunFullCampaign as v


class V5Tests(unittest.TestCase):
    def test_flash_idle_native_empty_string_and_legacy_off(self):
        for mode in ('', 'OFF'):
            with self.subTest(mode=mode):
                dbg = Mock()
                dbg.fnc.return_value = mode
                self.assertEqual(v.require_flash_idle(dbg), mode)
                dbg.fnc.assert_called_once_with('FLASH.ProgramMODE()')
                dbg.cmd.assert_not_called()

    def test_flash_idle_blocks_active_or_unknown_modes(self):
        for mode in ('AUTO', 'Program', 'ReProgram', 'unknown', None, False, 0):
            with self.subTest(mode=mode):
                dbg = Mock()
                dbg.fnc.return_value = mode
                with self.assertRaises(RuntimeError):
                    v.require_flash_idle(dbg)
                dbg.cmd.assert_not_called()

    def test_isolation_commands_and_no_physical_claim(self):
        dbg, native = Mock(), Mock()
        native.target_state.side_effect = [{'STATE.TARGET()':'running', 'power':True}, {'STATE.TARGET()':'System Down', 'power':True}]
        summary = {'isolation':{}}
        v.isolate(dbg,native,summary,'uds')
        self.assertEqual([x.args[0] for x in dbg.cmd.call_args_list], ['SYStem.Option.DOWNMODE TriState','SYStem.Down'])
        self.assertEqual(summary['isolation']['uds']['physical_disconnect'],'NOT_MEASURED')

    def test_isolation_failure_blocks(self):
        native=Mock(); native.target_state.return_value={'STATE.TARGET()':'running', 'power':True}
        with self.assertRaises(RuntimeError):
            v.isolate(Mock(),native,{'isolation':{}},'uds')
        with self.assertRaises(RuntimeError):
            v.assert_down(Mock(),native)

    def test_power_down_only_when_unpowered(self):
        dbg, native = Mock(), Mock()
        off = {'STATE.TARGET()': 'power down', 'power': False}
        native.target_state.return_value = off
        summary = {'isolation': {}}
        v.isolate(dbg, native, summary, 'off', powered=False)
        self.assertEqual(summary['isolation']['off']['status'], 'PASS')
        with self.assertRaises(RuntimeError):
            v.assert_down(dbg, native)
        self.assertFalse(v.down_state({'power': True, 'STATE.TARGET()': 'power down'}, True))
        self.assertFalse(v.down_state({'power': False, 'STATE.TARGET()': 'running'}, False))
        self.assertFalse(v.down_state({'power': False, 'STATE.TARGET()': None}, False))
        self.assertTrue(v.down_state({'power': False, 'STATE.TARGET()': 'system down'}, False))

    def test_isolate_power_mismatch_no_commands(self):
        dbg, native = Mock(), Mock()
        native.target_state.return_value = {'STATE.TARGET()': 'running', 'power': True}
        with self.assertRaises(RuntimeError):
            v.isolate(dbg, native, {'isolation': {}}, 'off', powered=False)
        dbg.cmd.assert_not_called()

    def predecessor(self, generated, results, profile='approved.json', fdr_sha='fdr'):
        folder = generated / 'Archives' / 'V5-old'
        folder.mkdir(parents=True)
        setup = results / 'Recovery-prepared.json'
        setup.write_text('{}')
        steps = {}
        for name in ('closure_tests', 'v5_tests', 'prepare_recovery'):
            log = folder / (name + '.txt')
            log.write_text(name)
            steps[name] = {'status': 'PASS', 'returncode': 0, 'log': str(log), 'log_sha256': v.c.sha(log),
                           'reports': []}
        steps['prepare_recovery']['reports'] = [{'path': str(setup), 'sha256': v.c.sha(setup)}]
        state = {'power': False, 'STATE.TARGET()': 'power down'}
        old = {'classification': 'BENCH_ONLY', 'campaign': 'V5', 'status': 'INCOMPLETE', 'hardware_started': True,
               'errors': ['TRACE32 not Down; no further UDS operation'], 'executions': steps,
               'profile': profile, 'fdr_sha256': fdr_sha,
               'isolation': {'uds_entry': {'status': 'RUNNING', 'before': state, 'after': state}}}
        path = folder / 'QualificationV5.json'
        path.write_text(json.dumps(old))
        return path, setup

    def test_prepared_resume_evidence_and_tamper(self):
        with tempfile.TemporaryDirectory() as d:
            gen = Path(d) / 'Generated'; results = gen / 'Results'; results.mkdir(parents=True)
            path, setup = self.predecessor(gen, results)
            with patch.object(v, 'GENERATED', gen), patch.object(v, 'RESULTS', results):
                self.assertEqual(v.previous_preparation(path)[1], setup)
                original = path.read_text()
                for mutation in ('recovery', 'wrong_state', 'started'):
                    old = json.loads(original)
                    if mutation == 'recovery':
                        old['executions']['recovery'] = {}
                    elif mutation == 'wrong_state':
                        old['isolation']['uds_entry']['after']['STATE.TARGET()'] = 'running'
                    else:
                        (path.parent / 'PreparedResume.started').touch()
                    path.write_text(json.dumps(old))
                    with self.assertRaises(RuntimeError):
                        v.previous_preparation(path)
                    (path.parent / 'PreparedResume.started').unlink(missing_ok=True)
                path.write_text(original)
                setup.write_text('changed')
                with self.assertRaises(RuntimeError):
                    v.previous_preparation(path)

    def test_sync_gate_preserves_blocked_and_rejects_failure(self):
        summary = {'matrix': {'a': 'PASS'},
                   'complementary': {n: {'status': 'PASS'} for n in v.c.STANDARD},
                   'sync': {'sync_loss_after_ack': {'status': 'BLOCKED', 'functional': 'BLOCKED'}}}
        self.assertFalse(v.matrix_sync_gate(summary))
        for status, functional, accepted in [('REVIEW','PASS',True), ('BLOCKED','BLOCKED',False)]:
            summary['sync']['sync_loss_after_ack'] = {'status':status,'functional':functional}
            self.assertEqual(v.matrix_sync_gate(summary), accepted)
        for status, functional in [('FAIL','FAIL'), ('REVIEW','FAIL'), ('PASS',None), ('PASS','BLOCKED')]:
            summary['sync']['sync_loss_after_ack'] = {'status':status,'functional':functional}
            with self.assertRaises(RuntimeError):
                v.matrix_sync_gate(summary)
        summary['sync']['sync_loss_after_ack'] = {'status':'BLOCKED','functional':'BLOCKED'}
        summary['complementary'][next(iter(v.c.STANDARD))]['status'] = 'FAIL'
        with self.assertRaises(RuntimeError):
            v.matrix_sync_gate(summary)

    def test_hw_resume_sources_verified_and_tamper(self):
        with tempfile.TemporaryDirectory() as d:
            gen = Path(d)/'Generated'; results = gen/'Results'; results.mkdir(parents=True)
            path, _ = self.predecessor(gen, results)
            old = json.loads(path.read_text())
            old['errors'] = ['HW matrix/sync incomplete']
            old['matrix'] = {'a': 'PASS'}
            old['complementary'] = {n: {'status':'PASS'} for n in v.c.STANDARD}
            old['sync'] = {'sync_loss_after_ack': {'status':'BLOCKED','functional':'BLOCKED'}}
            for name,prefix in [('recovery','RecoveryUDS-'),('readback','RecoveryReadback-'),
                                ('pc_uds','QualificationFinal-'),('matrix_complementary_sync','QualificationFinal-')]:
                log = path.parent/(name+'.txt'); log.write_text(name)
                report = results/(prefix+name+'.json'); report.write_text('{}')
                old['executions'][name] = {'status':'PASS','returncode':0,'log':str(log),'log_sha256':v.c.sha(log),
                                           'reports':[{'path':str(report),'sha256':v.c.sha(report)}]}
            path.write_text(json.dumps(old))
            with patch.object(v,'GENERATED',gen),patch.object(v,'RESULTS',results):
                _, reports = v.previous_hw(path)
                self.assertEqual(reports['matrix_complementary_sync'].name,'QualificationFinal-matrix_complementary_sync.json')
                # A prepared-resume campaign has no new prepare_recovery child.
                del old['executions']['prepare_recovery']
                path.write_text(json.dumps(old))
                self.assertEqual(set(v.previous_hw(path)[1]), {'recovery', 'readback', 'pc_uds', 'matrix_complementary_sync'})
                (path.parent/'HwResume.started').touch()
                with self.assertRaises(RuntimeError):
                    v.previous_hw(path)
                (path.parent/'HwResume.started').unlink()
                reports['readback'].write_text('tampered')
                with self.assertRaises(RuntimeError):
                    v.previous_hw(path)

    def test_profile_explicit(self):
        with tempfile.TemporaryDirectory() as d:
            path=Path(d)/'profile.json'; sec=Mock(BRBL_JSON_DIR=Path(d)); rec=Mock()
            sec.select_key_json.return_value=path
            self.assertEqual(v.select_profile(Mock(uds_key_json=path),sec,rec),path)
            sec.load_key.assert_called_once_with(Path(d),path,level=13)
            rec.load_boot_profile.assert_called_once_with(path)

    def test_profile_source_verified_and_tamper(self):
        with tempfile.TemporaryDirectory() as d:
            base=Path(d); source=base/v.PROFILE_SOURCE
            source.write_text(json.dumps({'profile':'approved.json'}))
            sec=Mock(BRBL_JSON_DIR=base); rec=Mock(); path=base/'approved.json'
            sec.select_key_json.return_value=path
            with patch.object(v,'RESULTS',base),patch.object(v,'PROFILE_SHA',v.c.sha(source)):
                self.assertEqual(v.select_profile(Mock(uds_key_json=None),sec,rec),path)
                source.write_text('{}')
                with self.assertRaises(RuntimeError):
                    v.select_profile(Mock(uds_key_json=None),sec,rec)
                self.assertEqual(sec.select_key_json.call_count,1)

    def test_no_console_input_and_fresh_report(self):
        with tempfile.TemporaryDirectory() as d:
            base=Path(d); results=base/'Results'; results.mkdir()
            old=results/'HW-old.json'; old.write_text('{}')
            new=results/'HW-new.json'
            script='import sys; from pathlib import Path; assert sys.stdin.read()==""; Path(sys.argv[1]).write_text("{}")'
            summary={'executions':{}}
            with patch.object(v,'RESULTS',results),patch.object(v,'ROOT',base):
                path=v.run_step(base,summary,lambda:None,'native',[sys.executable,'-c',script,str(new)],'HW-*.json')
            self.assertEqual(path,new)
            self.assertEqual(len(summary['executions']['native']['reports']),1)
            self.assertTrue(old.exists())

    def test_child_error_no_retry(self):
        with tempfile.TemporaryDirectory() as d:
            base=Path(d); summary={'executions':{}}
            with patch.object(v,'ROOT',base),self.assertRaises(RuntimeError):
                v.run_step(base,summary,lambda:None,'bad',[sys.executable,'-c','raise SystemExit(4)'])
            self.assertEqual(summary['executions']['bad']['returncode'],4)

    def test_rcl_session_released_even_on_error(self):
        native, t32 = Mock(), Mock()
        with self.assertRaises(RuntimeError):
            with v.session(native,t32) as dbg:
                raise RuntimeError('test')
        t32.connect.return_value.disconnect.assert_called_once()

    def test_fresh_campaign_sequence(self):
        self.campaign_sequence(False)

    def test_resume_prepared_campaign_no_second_erase(self):
        self.campaign_sequence(True)

    def campaign_sequence(self, resume):
        with tempfile.TemporaryDirectory() as d:
            base=Path(d); generated=base/'Generated'; results=generated/'Results'
            generated.mkdir(); results.mkdir()
            for path in ('ClosureTests/test_finish_qualification.py','V5Tests/test_full_campaign.py'):
                p=base/path; p.parent.mkdir(); p.touch()
            profile=base/'approved.json'; fdr=base/'fdr.hex'; fdr.write_bytes(b'fdr')
            native, security, recovery, qualification, t32 = (Mock() for _ in range(5))
            native.BenchPower.return_value.initial={'K30':not resume,'K15':not resume}
            old = setup = None
            if resume:
                old, setup = self.predecessor(generated, results, profile.name, v.c.sha(fdr))
                (generated/'V5.lock').write_text('12345')
            recovery.select_fdr.return_value=fdr
            qualification.valid_readback.return_value=True
            def power(_): return native.BenchPower.return_value.initial['K30']
            native.target_power.side_effect=power
            native.target_state.side_effect=lambda dbg: {'STATE.TARGET()': 'system down' if power(dbg) else 'power down', 'power': power(dbg)}
            dbg=Mock(); dbg.fnc.return_value=''
            t32.connect.return_value=dbg; native.connect_trace32.return_value=dbg
            modules={'RunDatasetTests':native,'UdsBenchSecurity':security,'UdsDstRecovery':recovery,
                     'QualificationFinal':qualification,'lauterbach':ModuleType('lauterbach'),
                     'lauterbach.trace32':ModuleType('lauterbach.trace32'),'lauterbach.trace32.rcl':t32}
            modules['lauterbach'].trace32=modules['lauterbach.trace32']
            modules['lauterbach.trace32'].rcl=t32
            calls=[]
            paths={}
            def run(out,summary,save,name,command,pattern=None,allowed=(0,)):
                calls.append((name,command,pattern))
                path=results/(name+'.json'); paths[name]=path
                data={}
                if name=='prepare_recovery': native.BenchPower.return_value.initial={'K30':False,'K15':False}
                if name=='recovery': native.BenchPower.return_value.initial={'K30':True,'K15':True}
                if name=='erased': data={'results':{n:{'ecc_recovery':{'functional_status':'PASS'}} for n in v.ERASED}}
                path.write_text(json.dumps(data)); return path
            def inspect(q,r,summary):
                summary['references']={'build':'new'}
                summary['trials']={}
                return {}
            def inspect_hw(q,summary):
                summary.update(complementary={n:{'status':'PASS','functional':'PASS','detail':''} for n in v.c.STANDARD},sync={'sync_loss_after_ack':{'status':'REVIEW','functional':'PASS','detail':'RAM'}})
            def native_hw(path,refs,names):
                return {n:{'status':'PASS','functional':'PASS','detail':''} for n in names}
            def preflight(args,summary,native,connect):
                summary['trace32_preflight']={'status':'PASS'}
            with ExitStack() as stack:
                for name,val in [('HERE',base),('ROOT',base),('RESULTS',results),('GENERATED',generated)]: stack.enter_context(patch.object(v,name,val))
                stack.enter_context(patch.dict(sys.modules,modules))
                stack.enter_context(patch('sys.argv',['RunFullCampaign.py','--execute']+(['--resume-prepared',str(old)] if resume else [])))
                stack.enter_context(patch.object(v,'stopped_owner',return_value='12345'))
                stack.enter_context(patch.object(v,'select_profile',return_value=profile))
                stack.enter_context(patch.object(v,'run_step',side_effect=run))
                for name,fn in [('inspect_qualification',inspect),('inspect_hw',inspect_hw),('native_hw',native_hw),('trace32_preflight',preflight)]:
                    stack.enter_context(patch.object(v.c,name,side_effect=fn))
                stack.enter_context(patch.object(v.c,'ready_for_hw'))
                stack.enter_context(patch.object(v.c,'hw_attempted',return_value=True))
                stack.enter_context(patch.object(v,'ecc_evidence',return_value={'fresh':{'status':'PASS'}}))
                self.assertEqual(v.main(),0)
            self.assertEqual([x[0] for x in calls],['closure_tests','v5_tests']+([] if resume else ['prepare_recovery'])+['recovery','readback','pc_uds','matrix_complementary_sync','nvm','erased','ecc_lifecycle','ecc_review'])
            by_name={name:command for name,command,_ in calls}
            self.assertNotIn('--resume',by_name['pc_uds'])
            self.assertIn(str(paths['pc_uds']),by_name['matrix_complementary_sync'])
            self.assertIn(str(paths['readback']),by_name['pc_uds'])
            self.assertIn(str(profile),by_name['nvm'])
            if resume:
                self.assertIn(str(setup), by_name['recovery'])
                self.assertTrue((old.parent/'PreparedResume.started').exists())
            self.assertFalse((generated/'V5.lock').exists())
            self.assertFalse((generated/'V5.resume.lock').exists())
            report=next(p for p in (generated/'Archives').glob('V5-*/QualificationV5.json') if p!=old)
            self.assertEqual(json.loads(report.read_text())['status'],'COMPLETE_WITH_RESERVATIONS')

    def matrix(self,base):
        folder=base/'Campaign_Final-test'; folder.mkdir()
        archives=base/'Archives'; archives.mkdir(); archive=archives/(folder.name+'.zip')
        (folder/'manifest.json').write_text(json.dumps({'classification':'BENCH_ONLY','token':'one'}))
        (folder/'run_state.json').write_text(json.dumps({'status':'COMPLETED','restoration':'PASS'}))
        (folder/'payload.bin').write_bytes(b'proof')
        prefix=folder.name+'/'
        hashes={prefix+p.name:v.c.sha(p) for p in folder.iterdir()}
        with zipfile.ZipFile(archive,'w') as z:
            for p in folder.iterdir(): z.write(p,prefix+p.name)
            z.writestr(prefix+'ARCHIVE_SHA256.json',json.dumps({'classification':'BENCH_ONLY','campaign_token':'one','restoration':'PASS','sha256':hashes}))
        archive.with_suffix('.zip.sha256').write_text(v.c.sha(archive)+'  '+archive.name+'\n')
        return folder,archive

    def test_cleanup_exact_duplicate_only(self):
        with tempfile.TemporaryDirectory() as d:
            base=Path(d); folder,archive=self.matrix(base)
            recovery=base/'Recovery-important'; recovery.mkdir(); (recovery/'DST.hex').write_text('keep')
            summary={'cleanup':[]}
            with patch.object(v,'GENERATED',base): v.cleanup(summary)
            self.assertFalse(folder.exists()); self.assertTrue(archive.exists()); self.assertTrue(recovery.exists())
            self.assertEqual(summary['cleanup'][0]['status'],'REMOVED_DUPLICATE')

    def test_cleanup_tampered_copy_preserved(self):
        with tempfile.TemporaryDirectory() as d:
            base=Path(d); folder,archive=self.matrix(base)
            (folder/'payload.bin').write_bytes(b'changed')
            summary={'cleanup':[]}
            with patch.object(v,'GENERATED',base): v.cleanup(summary)
            self.assertTrue(folder.exists()); self.assertTrue(archive.exists())
            self.assertEqual(summary['cleanup'][0]['status'],'KEPT_OR_PARTIAL')

    def test_cleanup_missing_archive_preserved(self):
        with tempfile.TemporaryDirectory() as d:
            base=Path(d); folder=base/'Campaign_Final-incomplete'; folder.mkdir()
            summary={'cleanup':[]}
            with patch.object(v,'GENERATED',base): v.cleanup(summary)
            self.assertTrue(folder.exists())


if __name__=='__main__': unittest.main()
