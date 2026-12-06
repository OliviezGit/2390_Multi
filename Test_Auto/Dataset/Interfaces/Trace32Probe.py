"""Read-only evidence from an existing local TRACE32 RCL session.

Uses the same fixed status expressions as the qualified BMS bench runner.
This is connection evidence, not proof of ECU product identity.
"""
import argparse
import json


def decode_power(raw):
    """Interpret STATE.POWER() without treating arbitrary values as true."""
    if type(raw) is bool:
        return raw
    if type(raw) is int and raw in (0, 1):
        return bool(raw)
    if isinstance(raw, str):
        value = raw.strip().upper()
        if value in ('TRUE', '1', '1.'):
            return True
        if value in ('FALSE', '0', '0.'):
            return False
    raise ValueError('Unrecognized TRACE32 power state: '+repr(raw))


def probe(dbg):
    """Query status only; never issue a command, attach, reset or read FDS."""
    report = {'status':'BLOCKED','physical_identity':'NOT_VERIFIED',
              'hardware_allowed':False,'observations':{}}
    obs = report['observations']
    try:
        obs['version_build'] = str(dbg.fnc('VERSION.BUILD()'))
        obs['power'] = decode_power(dbg.fnc('STATE.POWER()'))
        obs['target_state'] = str(dbg.fnc('STATE.TARGET()'))
        obs['vref'] = str(dbg.fnc('STATE.VREF()'))
        obs['reset_state'] = str(dbg.fnc('STATE.RESET()'))
        mode = dbg.fnc('FLASH.ProgramMODE()')
        obs['flash_program_mode'] = str(mode)
        if not isinstance(mode, str) or mode.strip().upper() not in ('','OFF'):
            raise ValueError('FLASH programming mode active or unknown')
        if not obs['power']:
            raise ValueError('TRACE32 target power not detected')
        if obs['target_state'].strip().lower() != 'running':
            raise ValueError('Target not confirmed running; no state change requested')
        if not decode_power(dbg.fnc('STATE.POWER()')):
            raise ValueError('Target power lost during observation')
        if str(dbg.fnc('STATE.TARGET()')).strip().lower() != 'running':
            raise ValueError('Target state changed during observation')
        report['status'] = 'TRACE32_STATUS_EVIDENCE_ONLY'
        report['reason'] = 'RCL status accessible; silicon/product identity not established'
    except Exception as exc:
        report['reason'] = str(exc) or type(exc).__name__
    return report


def main(argv=None):
    """Connect only to an existing local RCL endpoint."""
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--port',type=int,default=20000)
    parser.add_argument('--protocol',choices=('TCP','UDP'),default='TCP')
    args = parser.parse_args(argv)
    if not 1 <= args.port <= 65535:
        parser.error('Invalid RCL port')
    try:
        import lauterbach.trace32.rcl as t32
        dbg = t32.connect(node='127.0.0.1',port=args.port,protocol=args.protocol)
        report = probe(dbg)
    except Exception as exc:
        report = {'status':'BLOCKED','physical_identity':'NOT_VERIFIED',
                  'hardware_allowed':False,'reason':str(exc) or type(exc).__name__}
    print(json.dumps(report,indent=2))
    return 0 if report['status']=='TRACE32_STATUS_EVIDENCE_ONLY' else 2


if __name__ == '__main__':
    raise SystemExit(main())
