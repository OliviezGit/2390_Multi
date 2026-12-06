"""Resolve the selected native VS Code MATCH hardware build, read-only."""
import json
from pathlib import Path
import re

from .ArtifactInspection import inspect_artifacts


def discover_project(path):
    """Select the configured HW build; never select by timestamp or scan Dataset."""
    path = Path(path).resolve()
    if not path.is_dir():
        raise ValueError('Project path does not exist')
    root = next((p for p in (path, *path.parents) if (p/'C0_C'/'env').is_dir()), None)
    if root is None:
        raise ValueError('No MATCH project root (C0_C/env)')
    vscode = root/'.vscode'
    selection = json.loads((vscode/'match-selection.json').read_text(encoding='utf-8-sig'))
    mode, configuration = selection.get('Mode'), selection.get('Configuration')
    if mode != 'HW' or configuration not in ('Debug','Release'):
        raise ValueError('Select native MATCH HW Debug or Release')
    tasks = json.loads((vscode/'tasks.json').read_text(encoding='utf-8-sig'))
    selected = [t for t in tasks['tasks'] if t.get('label') == 'TTC: Build HW '+configuration]
    if len(selected)!=1:
        raise ValueError('Native MATCH HW build task missing or ambiguous')
    args = selected[0].get('args',[])
    if not isinstance(args,list) or not all(isinstance(a,str) for a in args):
        raise ValueError('Unsupported native build arguments')
    targets = [a.split('=',1)[1] for a in args if a.startswith('ECU_TYPE=')]
    releases = [a.split('=',1)[1] for a in args if a.startswith('RELEASE=')]
    if len(targets)!=1 or not re.fullmatch(r'TTC\d+',targets[0]):
        raise ValueError('Native build task ECU_TYPE missing, dynamic or ambiguous')
    if releases != ['YES' if configuration=='Release' else 'NO']:
        raise ValueError('Native build task RELEASE conflicts with selection')
    if 'env/cenTtc2xxx/Hw/main_cen_ttc2xxx_hw.mk' not in [a.replace('\\','/') for a in args]:
        raise ValueError('Native HW Makefile not selected')
    if not (root/'C0_C'/'env'/'cenTtc2xxx'/'Hw'/'main_cen_ttc2xxx_hw.mk').is_file():
        raise ValueError('Native HW Makefile missing')
    target = targets[0]
    profile = vscode/'Match-Profile.ps1'
    if profile.is_file():
        profile_targets = re.findall(r"['\"]ECU_TYPE=(TTC\d+)['\"]",profile.read_text(encoding='utf-8-sig'))
        if set(profile_targets)!={target}:
            raise ValueError('Match-Profile.ps1 ECU_TYPE is unresolved or differs from build task')
    base = root/'C0_C'/('_'+configuration.lower())/'cen_hw'
    directory = base/target
    required = ('.map','.elf','.hex')
    complete = sorted(p.name for p in base.iterdir()
                      if p.is_dir() and re.fullmatch(r'TTC\d+',p.name)
                      and all((p/(p.name+ext)).is_file() for ext in required)) if base.is_dir() else []
    report = dict(project_root=str(root),mode=mode,configuration=configuration,
                  configured_target=target,build_directory=directory.relative_to(root).as_posix(),
                  available_complete_targets=complete,hardware_allowed=False)
    if target not in complete:
        return dict(report,status='BLOCKED',
                    reason='Selected MATCH build missing MAP/ELF/HEX; check ECU_TYPE and available targets',
                    target=None,applications=None)
    evidence = inspect_artifacts(directory,expected_ecu=target)
    if evidence['artifacts']['map'] != target+'.map':
        raise ValueError('MAP filename conflicts with native target')
    report.update(evidence)
    report['match_version'] = None
    report['manifest_ready'] = False
    report['unresolved'] = ['MATCH version provenance','Dataset/FDS contract','physical ECU identity']
    report['hardware_allowed'] = False
    return report
