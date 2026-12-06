#!/usr/bin/env python3
"""Read-only initial entry point for the portable Dataset qualification framework."""
import argparse
import json
from pathlib import Path
from Core.Configuration import load_manifest
from MATCH.ProjectDiscovery import discover_project
from Dataset.DatasetCases import plan
from Dataset.DatasetAudit import audit_dataset
from Dataset.BenchScenarios import plan_bench_scenarios


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__)
    modes = parser.add_mutually_exclusive_group(required=True)
    for flag in ('discover', 'audit-dataset', 'plan-bench', 'preflight', 'dry-run', 'execute', 'resume'):
        modes.add_argument('--' + flag, action='store_true')
    parser.add_argument('--project', type=Path, default=Path.cwd())
    parser.add_argument('--manifest', type=Path)
    parser.add_argument('--dst', type=Path, help='Dataset HEX for --audit-dataset or --plan-bench')
    args = parser.parse_args(argv)
    if (args.audit_dataset or args.plan_bench) != (args.dst is not None):
        parser.error('--dst is required and only accepted for --audit-dataset or --plan-bench')
    if args.execute or args.resume:
        print(json.dumps({'status': 'BLOCKED', 'reason': 'Hardware engine not ported or qualified', 'hardware_allowed': False}))
        return 2
    try:
        if args.discover:
            report = discover_project(args.project)
        elif args.audit_dataset:
            report = audit_dataset(args.dst, discover_project(args.project))
        elif args.plan_bench:
            report = plan_bench_scenarios(args.dst, discover_project(args.project))
        else:
            if args.manifest is None:
                raise ValueError('A resolved manifest is required for offline checks')
            manifest = load_manifest(args.manifest, args.project)
            report = {'status': 'OFFLINE_CHECK_ONLY', 'target': manifest['target'], 'hardware_allowed': False}
            if args.dry_run:
                report['draft_cases'] = plan(manifest)
        print(json.dumps(report, indent=2))
        return {'BLOCKED': 2, 'REVIEW': 3}.get(report['status'], 0)
    except (OSError, ValueError, KeyError, TypeError) as exc:
        print(json.dumps({'status': 'BLOCKED', 'reason': str(exc), 'hardware_allowed': False}))
        return 2


if __name__ == '__main__':
    raise SystemExit(main())
