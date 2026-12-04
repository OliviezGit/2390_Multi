"""First-stage read-only discovery; candidates are not a validated memory map."""
from pathlib import Path


def discover(root):
    root = Path(root).resolve()
    if not root.is_dir():
        raise ValueError('Project root does not exist')
    excluded = {'.git', 'test_auto', 'test_auto_results', 'test_dataset_ttcxxxx', '__pycache__', '.venv'}
    suffixes = {'.elf', '.ld', '.lsl', '.map', '.hex', '.dbmx', '.mk', '.cmm', '.xlsx', '.xlsm'}
    files = []
    import os
    for folder, dirs, names in os.walk(root, followlinks=False):
        dirs[:] = sorted(d for d in dirs if d.lower() not in excluded)
        for name in sorted(names):
            path = Path(folder) / name
            if path.suffix.lower() in suffixes:
                files.append(path.relative_to(root).as_posix())
    return {'project_root': str(root), 'status': 'CANDIDATES_ONLY', 'files': files,
            'target': None, 'applications': None, 'hardware_allowed': False}


def main(argv=None):
    """Inspect one selected build directory; no hardware commands."""
    import argparse
    import json
    from .ArtifactInspection import inspect_artifacts
    from .MapParser import ECU_TYPES
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--artifacts', type=Path, required=True)
    parser.add_argument('--ecu-type', choices=sorted(ECU_TYPES))
    args = parser.parse_args(argv)
    try:
        report = inspect_artifacts(args.artifacts, args.ecu_type)
    except (OSError, ValueError, KeyError) as exc:
        print(json.dumps({'status':'BLOCKED','reason':str(exc),'hardware_allowed':False}))
        return 2
    print(json.dumps(report, indent=2))
    return 3 if report['status'] == 'REVIEW' else 0


if __name__ == '__main__':
    raise SystemExit(main())
