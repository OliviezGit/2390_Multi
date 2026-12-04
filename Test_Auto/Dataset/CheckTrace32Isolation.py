#!/usr/bin/env python3
"""Bench-only V5 TRACE32 isolation smoke test. No FLASH programming."""
import argparse
from datetime import datetime
import json
from pathlib import Path
import time

import RunFullCampaign as v
import RunDatasetTests as native
from CanEvidence import open_can


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument('--execute', action='store_true', required=True)
    ap.add_argument('--relay-id', default='HURTM')
    ap.add_argument('--can-global-index', type=int, default=2)
    ap.add_argument('--can-shared', action='store_true')
    ap.add_argument('--vector-dll-dir', type=Path)
    args = ap.parse_args()
    import lauterbach.trace32.rcl as t32

    v.RESULTS.mkdir(parents=True, exist_ok=True)
    lock = v.GENERATED / 'V5.lock'
    with lock.open('x', encoding='ascii') as f:
        f.write('TRACE32 isolation smoke test\n')
    report = dict(classification='BENCH_ONLY', status='RUNNING', isolation={},
                  physical_disconnect='NOT_MEASURED', flash_writes_requested=False)
    path = v.RESULTS / ('TRACE32-Isolation-' + datetime.now().strftime('%Y%m%d-%H%M%S-%f') + '.json')
    changed = False

    def save():
        path.write_text(json.dumps(report, indent=2)+'\n', encoding='utf-8')

    def sample(name, expected=None):
        can = open_can(native.CAN_CHANNEL, native.UDS_TX_ID, native.UDS_RX_ID,
                       native.DM1_SOURCE, args.vector_dll_dir,
                       global_index=args.can_global_index, bitrate=native.CAN_BITRATE,
                       shared=args.can_shared)
        try:
            data = native.capture_did_window(can, native.DM1_SECONDS, (0xFD10,), True)
            if expected is None:
                expected = {k: data['uds'][k] for k in ('F180', 'F181', 'F182')}
                v.require(all(len(bytes.fromhex(value)) == 19 and value.startswith('62'+key.lower())
                              for key, value in expected.items()), 'Invalid nominal UDS identity')
            verdict = native.nominal_ecc_sample(data, expected)
            report[name] = dict(can=data, verdict=verdict)
            save()
            v.require(verdict['status']=='PASS', name + ': ' + str(verdict['errors']))
            print('PASS', name, flush=True)
            return expected
        finally:
            can.close()

    try:
        relay = native.BenchPower(args.relay_id)
        v.require(relay.initial == {'K30': True, 'K15': True}, 'Start with K30/K15 ON')
        build = v.ROOT / 'C0_C/_debug/cen_hw/TTC2038'
        msw, _ = native.p.read_hex(build/'TTC2038.hex')
        with v.session(native, t32) as dbg:
            report['before'] = native.target_state(dbg)
            v.require(report['before']['power'] is True and report['before'].get('STATE.TARGET()', '').strip().lower() == 'running', 'Start with TRACE32 running')
            report['flash_mode'] = v.require_flash_idle(dbg)
            report['cores_before'] = native.verify_hot_attach(dbg)
            native.confirm_msw(dbg, msw)
        expected = sample('before_down')
        with v.session(native, t32) as dbg:
            changed = True
            v.isolate(dbg, native, report, 'down')
            save()
        v.check_down(native, t32)
        sample('while_down', expected)
        with v.session(native, t32) as dbg:
            v.assert_down(dbg, native)
            native.initialise_relay_power(dbg, relay, report.setdefault('cold_cycle', {}), native.RUNTIME_SETTLE)
            v.assert_down(dbg, native)
            save()
        sample('cold_boot_while_down', expected)
        with v.session(native, t32) as dbg:
            v.assert_down(dbg, native)
            v.c.trace32_preflight(args, report, native, lambda **kwargs: dbg)
        sample('after_match_reattach', expected)
        report['status'] = 'PASS'
    except (Exception, KeyboardInterrupt) as exc:
        report.update(status='FAIL', error=str(exc) or type(exc).__name__)
        print('STOP:', report['error'], flush=True)
    finally:
        save()
        if report['status'] == 'PASS' or not changed:
            lock.unlink()
        else:
            print('V5.lock retained: inspect bench before further tests.', flush=True)
        print('TRACE32 isolation:', report['status'], path, flush=True)
    return 0 if report['status'] == 'PASS' else 1


if __name__ == '__main__':
    raise SystemExit(main())
