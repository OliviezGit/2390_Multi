"""Build a draft coverage matrix without assuming App01 or App02."""


def plan(manifest):
    """List candidate scenarios; applicability beyond synchronization is unverified."""
    rows = []
    for app in manifest['applications']:
        for case in ('valid_dataset', 'invalid_crc', 'erased_fds', 'nvm_persistence'):
            rows.append({'case': case, 'application': app['name'], 'status': 'NOT_TESTED'})
    for case in ('dst_interruption', 'msw_interruption', 'uds_recovery', 'ecc_trap'):
        rows.append({'case': case, 'application': None, 'status': 'NOT_TESTED'})
    rows.append({'case': 'inter_app_sync', 'application': None,
                 'status': 'NOT_TESTED' if manifest['synchronization'] else 'NOT_APPLICABLE'})
    return rows
