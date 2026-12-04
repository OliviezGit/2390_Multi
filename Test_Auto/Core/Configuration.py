"""Validate a resolved MATCH manifest. No hardware access."""
from pathlib import Path
import hashlib
import json

SUPPORTED = {'TTC2038', 'TTC2390'}


def number(value):
    if isinstance(value, bool) or not isinstance(value, (str, int)):
        raise ValueError('Address must be an integer or hexadecimal string')
    return int(value, 0) if isinstance(value, str) else value


def load_manifest(path, root):
    """Require explicit provenance and reject ambiguous or overlapping regions."""
    root = Path(root).resolve()
    raw = json.loads(Path(path).read_text(encoding='utf-8'))
    if raw.get('schema_version') != 1 or raw.get('target') not in SUPPORTED:
        raise ValueError('Unsupported schema or target')
    if not raw.get('match_version'):
        raise ValueError('Missing MATCH version')
    evidence = raw['evidence']
    required = {'build_configuration', 'linker', 'elf'}
    if not required <= set(evidence):
        raise ValueError('Missing build/linker/ELF provenance')
    for key, entry in evidence.items():
        source = (root / entry['path']).resolve()
        if not source.is_relative_to(root) or not source.is_file():
            raise ValueError(f'Invalid evidence path: {key}')
        if hashlib.sha256(source.read_bytes()).hexdigest() != entry['sha256']:
            raise ValueError(f'Stale evidence: {key}')
    apps = raw['applications']
    if not isinstance(apps, list) or not apps:
        raise ValueError('No active application')
    seen, ranges = set(), []
    for app in apps:
        name = app['name']
        if not isinstance(name, str) or not name or name in seen:
            raise ValueError('Invalid/duplicate application name')
        seen.add(name)
        core = app['core']
        if type(core) is not int or core < 0:
            raise ValueError('Invalid core mapping')
        start, end = map(number, (app['fds']['start'], app['fds']['end']))
        if not 0 <= start < end <= 2**32:
            raise ValueError('Invalid FDS range')
        if any(start < b and a < end for a, b in ranges):
            raise ValueError('Overlapping FDS ranges')
        ranges.append((start, end))
    if type(raw.get('synchronization')) is not bool:
        raise ValueError('Synchronization contract missing')
    if raw['synchronization'] and len(apps) < 2:
        raise ValueError('Inter-app synchronization requires multiple applications')
    return raw
