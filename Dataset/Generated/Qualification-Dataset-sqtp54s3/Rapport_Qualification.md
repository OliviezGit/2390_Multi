# Rapport global de qualification Dataset — TTC2038

Banc de référence V6; aucun accès ECU par ce script.

## Identification et verdict

- **UTC :** 2026-12-01T04:23:29.183170+00:00
- **archive :** C:\Match\Projects\BMS_MultiC\Dataset\Generated\Archives\TRACE32-Bench-V6.zip
- **V6 source candidate :** 8dce53b91bad7955279ead01c7ad7e3823702b68
- **production :** NOT QUALIFIED
- **Git HEAD :** 3941776d743b872b7e20dfa9dd1b01b0bea1ef4d
- **Git tracked changes before :** M C0_C/AddAPDB.html  M C0_C/env/cenTtc2xxx/Hw/sub_cen_ttc2xxx_hw.mk  M C0_C/env/cenTtc2xxx/Pc/sub_cen_ttc2xxx_Pc.mk  M C0_C/src/autoconfig.h
- **V6 relevant source diff :** C0_C/AddAPDB.html C0_C/env/cenTtc2xxx/Hw/sub_cen_ttc2xxx_hw.mk C0_C/env/cenTtc2xxx/Pc/sub_cen_ttc2xxx_Pc.mk C0_C/src/autoconfig.h
- **Archive SHA256 :** eb85272c835b4e693d6133071d76d8808fd4ae6d66507fa275b27f60fd76b2b5
- **Campaign token :** c43e0bd55ff0fd5c359983261cca8857
- **Reference hashes :** {'MSW.BMS_MultiC.hex': '27d1d9a598b24e71d849d711712232c10f4c7535bb6db34e98e160f45cf84a21', 'TTC2038.elf': 'cfd54ee800ecd633494829d888a7befeda369b2b916a96bf29b3e2cc6e31c7d6', 'Calibration.xlsx': '55a1ce28aaa512175736d5d5511697e9f461632bd5e828a40fef9aae0ce31f96', 'C0.dbmx': '3609478478826c50dceff509c8ea5abd43d1034d6ed3ad930381a8e3b6d38c06'}
- **HW counts :** {'PASS': 244, 'BLOCKED': 41}
- **PC counts :** {'NOT_RUN': 275}
- **31 PC-only counts :** {'NOT_RUN': 31}
- **Git tracked changes after :** M C0_C/AddAPDB.html  M C0_C/env/cenTtc2xxx/Hw/sub_cen_ttc2xxx_hw.mk  M C0_C/env/cenTtc2xxx/Pc/sub_cen_ttc2xxx_Pc.mk  M C0_C/src/autoconfig.h
- **Stage exit codes :** {'python_tests': 0, 'generate_mapping': 0, 'generate_dst': 0, 'cunit': 1}
- **Automated evidence verdict :** INCOMPLETE_OR_FAIL
- **Physical qualification :** OPEN: see all gates; no production approval
- **Binary provenance :** V6 archive identifies binary by SHA256; exact build commit requires original build log.

## Correspondance avec les étapes 4 à 12

| Étape | Objectif | Preuve / résultat |
|---:|---|---|
| 4 | UDS et DM1, DTC actifs | uds_f182_and_dm1, active_dtc |
| 5 | Préservation DST par mise à jour MSW seule | msw_only_preservation |
| 6 | Préservation MSW par mise à jour DST seule | dst_only_preservation |
| 7 | Absence de modification RAM en cas de rejet | rejected_import_no_write |
| 8 | Fraîcheur et débordement | stale_sync_and_counter_wrap |
| 9 | Redémarrage chaud et reset indépendant | warm_restart, independent_core_reset |
| 10 | Exécution métier | cyclic_business_execution |
| 11 | FLASH/ECC | physical_missing_short_ecc, interrupted_flash |
| 12 | Rapport et Git | Ce rapport, SHA256.json, provenance et écarts Git ci-dessus |

## Objectifs complémentaires (aucune dispense implicite)

| Objectif | Verdict | Critère / preuve restante |
|---|---|---|
| uds_f182_and_dm1 | PASS | Reassemble all archived CAN frames; F180/F181 invariant, F182 and complete DM1 match the manifest for each case. |
| active_dtc | PASS | Compare requested/internal/active bits before and after CAN in all three App01 ERR blocks; correlate complete DM1. Covers observed steady states, not all transitions. |
| msw_only_preservation | BLOCKED | Qualified MSW-only update: snapshot full readable FDS0/FDS1 before and after, compare bytewise and prove startup with unchanged calibration. Requires a distinct approved MSW and programming procedure; never FLASH.ReProgram.ALL automatically. |
| dst_only_preservation | PARTIAL | V6 verifies addressed MSW bytes after each DST programming and restoration. Independent pre/post acquisition with approved update procedure still required; never read unknown ECC holes. |
| rejected_import_no_write | BLOCKED | PC compares complete before/after mapped values on rejected imports. HW requires actual pre-import RAM snapshot for both tasks, then comparison after rejection; do not infer from a ready flag. |
| stale_sync_and_counter_wrap | BLOCKED | Inject unchanged/old update count, 255 to 0 wrap, busy/error and loss after ACK. Check masks, age and authorization against approved loss policy. Existing PC sync_request_error is not a stale/wrap test. |
| warm_restart | BLOCKED | Repeat approved warm reset with nominal and rejected dataset, capture old/new authorization, diagnostics and retained data. V6 resets between programmed cases do not isolate warm reset. |
| independent_core_reset | BLOCKED | Use only a supplier-approved independent core reset if supported; prove other core supervision, authorization and safe response, including trap behavior. |
| cyclic_business_execution | BLOCKED | PC counters prove entered > 0 when ready and zero on invalid pairs. HW requires actual task/function execution trace in nominal and fault; ready alone is insufficient. |
| interrupted_flash | BLOCKED | Approved physical fault injection and recovery plan, isolated ECU and outputs neutralized; confirm interrupted MSW/DST update cannot be accepted as valid. No automatic power interruption or erased-ECC access. |
| physical_missing_short_ecc | BLOCKED | 31 PC fixtures cover logical acquisition errors/injected sync error; real erased PFlash, ECC and physical read fault still require vendor-approved method and recovery. |

## Tous les scénarios HW (y compris BLOCKED)

Les détails complets attendu/réel de chaque symbole, UDS, DM1 et ERR figurent dans hw_cases.json. Les captures FLASH/RAM/CAN et fixtures sont dans le ZIP source, répertoire du scénario.

| N° | Scénario | Description | Verdict HW | CAN brut | ERR actifs | Détail |
|---:|---|---|---|---|---|---|
| 1 | nominal_excel | Valid calibration: nominal_excel; expected App01 VALID; App02 VALID; sync OK; revisions 3/3; ready=1 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 2 | nominal_nondefault | Valid calibration: nominal_nondefault; expected App01 VALID; App02 VALID; sync OK; revisions 3/3; ready=1 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 3 | App01_missing | Local dataset fault: App01_missing; expected App01 MISSING; App02 VALID; sync TIMEOUT; revisions 3/3; ready=0 | BLOCKED | — | — | Physical erased-sector/ECC recovery not qualified |
| 4 | App01_blank | Local dataset fault: App01_blank; expected App01 MISSING; App02 VALID; sync TIMEOUT; revisions 3/3; ready=0 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 5 | App01_short | Local dataset fault: App01_short; expected App01 READ_ERROR; App02 VALID; sync TIMEOUT; revisions 3/3; ready=0 | BLOCKED | — | — | File truncation is not a physical PFlash read error |
| 6 | App01_crc | Local dataset fault: App01_crc; expected App01 CRC_ERROR; App02 VALID; sync TIMEOUT; revisions 3/3; ready=0 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 7 | App01_schema | Local dataset fault: App01_schema; expected App01 COMPAT_ERROR; App02 VALID; sync TIMEOUT; revisions 3/3; ready=0 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 8 | App01_compat_id | Local dataset fault: App01_compat_id; expected App01 COMPAT_ERROR; App02 VALID; sync TIMEOUT; revisions 3/3; ready=0 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 9 | App01_range | Local dataset fault: App01_range; expected App01 RANGE_ERROR; App02 VALID; sync TIMEOUT; revisions 3/3; ready=0 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 10 | App02_missing | Local dataset fault: App02_missing; expected App01 VALID; App02 MISSING; sync WAIT; revisions 3/3; ready=0 | BLOCKED | — | — | Physical erased-sector/ECC recovery not qualified |
| 11 | App02_blank | Local dataset fault: App02_blank; expected App01 VALID; App02 MISSING; sync WAIT; revisions 3/3; ready=0 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 12 | App02_short | Local dataset fault: App02_short; expected App01 VALID; App02 READ_ERROR; sync WAIT; revisions 3/3; ready=0 | BLOCKED | — | — | File truncation is not a physical PFlash read error |
| 13 | App02_crc | Local dataset fault: App02_crc; expected App01 VALID; App02 CRC_ERROR; sync WAIT; revisions 3/3; ready=0 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 14 | App02_schema | Local dataset fault: App02_schema; expected App01 VALID; App02 COMPAT_ERROR; sync WAIT; revisions 3/3; ready=0 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 15 | App02_compat_id | Local dataset fault: App02_compat_id; expected App01 VALID; App02 COMPAT_ERROR; sync WAIT; revisions 3/3; ready=0 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 16 | App02_range | Local dataset fault: App02_range; expected App01 VALID; App02 RANGE_ERROR; sync WAIT; revisions 3/3; ready=0 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 17 | revision_mismatch | Two locally valid datasets, differing revisions: revision_mismatch; expected App01 VALID; App02 VALID; sync VERSION; revisions 3/4; ready=0 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 18 | pair_mismatch_same_revision | Same revision; different pair identity, last SHA256 byte changed; expected App01 VALID; App02 VALID; sync VERSION; revisions 3/3; ready=0 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 19 | sync_request_error | Inject synchronization request error in PC profile; expected App01 VALID; App02 VALID; sync INVALID; revisions 3/3; ready=0 | BLOCKED | — | — | PC-only injection; target fault injection not qualified |
| 20 | both_missing_missing | Combined local faults: App01 missing, App02 missing; expected App01 MISSING; App02 MISSING; sync WAIT; revisions 3/3; ready=0 | BLOCKED | — | — | PC-only missing/truncated/unqualified erased-sector fixture |
| 21 | both_missing_blank | Combined local faults: App01 missing, App02 blank; expected App01 MISSING; App02 MISSING; sync WAIT; revisions 3/3; ready=0 | BLOCKED | — | — | PC-only missing/truncated/unqualified erased-sector fixture |
| 22 | both_missing_short | Combined local faults: App01 missing, App02 short; expected App01 MISSING; App02 READ_ERROR; sync WAIT; revisions 3/3; ready=0 | BLOCKED | — | — | PC-only missing/truncated/unqualified erased-sector fixture |
| 23 | both_missing_crc | Combined local faults: App01 missing, App02 crc; expected App01 MISSING; App02 CRC_ERROR; sync WAIT; revisions 3/3; ready=0 | BLOCKED | — | — | PC-only missing/truncated/unqualified erased-sector fixture |
| 24 | both_missing_schema | Combined local faults: App01 missing, App02 schema; expected App01 MISSING; App02 COMPAT_ERROR; sync WAIT; revisions 3/3; ready=0 | BLOCKED | — | — | PC-only missing/truncated/unqualified erased-sector fixture |
| 25 | both_missing_compat_id | Combined local faults: App01 missing, App02 compat_id; expected App01 MISSING; App02 COMPAT_ERROR; sync WAIT; revisions 3/3; ready=0 | BLOCKED | — | — | PC-only missing/truncated/unqualified erased-sector fixture |
| 26 | both_missing_range | Combined local faults: App01 missing, App02 range; expected App01 MISSING; App02 RANGE_ERROR; sync WAIT; revisions 3/3; ready=0 | BLOCKED | — | — | PC-only missing/truncated/unqualified erased-sector fixture |
| 27 | both_blank_missing | Combined local faults: App01 blank, App02 missing; expected App01 MISSING; App02 MISSING; sync WAIT; revisions 3/3; ready=0 | BLOCKED | — | — | PC-only missing/truncated/unqualified erased-sector fixture |
| 28 | both_blank_blank | Combined local faults: App01 blank, App02 blank; expected App01 MISSING; App02 MISSING; sync WAIT; revisions 3/3; ready=0 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 29 | both_blank_short | Combined local faults: App01 blank, App02 short; expected App01 MISSING; App02 READ_ERROR; sync WAIT; revisions 3/3; ready=0 | BLOCKED | — | — | PC-only missing/truncated/unqualified erased-sector fixture |
| 30 | both_blank_crc | Combined local faults: App01 blank, App02 crc; expected App01 MISSING; App02 CRC_ERROR; sync WAIT; revisions 3/3; ready=0 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 31 | both_blank_schema | Combined local faults: App01 blank, App02 schema; expected App01 MISSING; App02 COMPAT_ERROR; sync WAIT; revisions 3/3; ready=0 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 32 | both_blank_compat_id | Combined local faults: App01 blank, App02 compat_id; expected App01 MISSING; App02 COMPAT_ERROR; sync WAIT; revisions 3/3; ready=0 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 33 | both_blank_range | Combined local faults: App01 blank, App02 range; expected App01 MISSING; App02 RANGE_ERROR; sync WAIT; revisions 3/3; ready=0 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 34 | both_short_missing | Combined local faults: App01 short, App02 missing; expected App01 READ_ERROR; App02 MISSING; sync WAIT; revisions 3/3; ready=0 | BLOCKED | — | — | PC-only missing/truncated/unqualified erased-sector fixture |
| 35 | both_short_blank | Combined local faults: App01 short, App02 blank; expected App01 READ_ERROR; App02 MISSING; sync WAIT; revisions 3/3; ready=0 | BLOCKED | — | — | PC-only missing/truncated/unqualified erased-sector fixture |
| 36 | both_short_short | Combined local faults: App01 short, App02 short; expected App01 READ_ERROR; App02 READ_ERROR; sync WAIT; revisions 3/3; ready=0 | BLOCKED | — | — | PC-only missing/truncated/unqualified erased-sector fixture |
| 37 | both_short_crc | Combined local faults: App01 short, App02 crc; expected App01 READ_ERROR; App02 CRC_ERROR; sync WAIT; revisions 3/3; ready=0 | BLOCKED | — | — | PC-only missing/truncated/unqualified erased-sector fixture |
| 38 | both_short_schema | Combined local faults: App01 short, App02 schema; expected App01 READ_ERROR; App02 COMPAT_ERROR; sync WAIT; revisions 3/3; ready=0 | BLOCKED | — | — | PC-only missing/truncated/unqualified erased-sector fixture |
| 39 | both_short_compat_id | Combined local faults: App01 short, App02 compat_id; expected App01 READ_ERROR; App02 COMPAT_ERROR; sync WAIT; revisions 3/3; ready=0 | BLOCKED | — | — | PC-only missing/truncated/unqualified erased-sector fixture |
| 40 | both_short_range | Combined local faults: App01 short, App02 range; expected App01 READ_ERROR; App02 RANGE_ERROR; sync WAIT; revisions 3/3; ready=0 | BLOCKED | — | — | PC-only missing/truncated/unqualified erased-sector fixture |
| 41 | both_crc_missing | Combined local faults: App01 crc, App02 missing; expected App01 CRC_ERROR; App02 MISSING; sync WAIT; revisions 3/3; ready=0 | BLOCKED | — | — | PC-only missing/truncated/unqualified erased-sector fixture |
| 42 | both_crc_blank | Combined local faults: App01 crc, App02 blank; expected App01 CRC_ERROR; App02 MISSING; sync WAIT; revisions 3/3; ready=0 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 43 | both_crc_short | Combined local faults: App01 crc, App02 short; expected App01 CRC_ERROR; App02 READ_ERROR; sync WAIT; revisions 3/3; ready=0 | BLOCKED | — | — | PC-only missing/truncated/unqualified erased-sector fixture |
| 44 | both_crc_crc | Combined local faults: App01 crc, App02 crc; expected App01 CRC_ERROR; App02 CRC_ERROR; sync WAIT; revisions 3/3; ready=0 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 45 | both_crc_schema | Combined local faults: App01 crc, App02 schema; expected App01 CRC_ERROR; App02 COMPAT_ERROR; sync WAIT; revisions 3/3; ready=0 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 46 | both_crc_compat_id | Combined local faults: App01 crc, App02 compat_id; expected App01 CRC_ERROR; App02 COMPAT_ERROR; sync WAIT; revisions 3/3; ready=0 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 47 | both_crc_range | Combined local faults: App01 crc, App02 range; expected App01 CRC_ERROR; App02 RANGE_ERROR; sync WAIT; revisions 3/3; ready=0 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 48 | both_schema_missing | Combined local faults: App01 schema, App02 missing; expected App01 COMPAT_ERROR; App02 MISSING; sync WAIT; revisions 3/3; ready=0 | BLOCKED | — | — | PC-only missing/truncated/unqualified erased-sector fixture |
| 49 | both_schema_blank | Combined local faults: App01 schema, App02 blank; expected App01 COMPAT_ERROR; App02 MISSING; sync WAIT; revisions 3/3; ready=0 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 50 | both_schema_short | Combined local faults: App01 schema, App02 short; expected App01 COMPAT_ERROR; App02 READ_ERROR; sync WAIT; revisions 3/3; ready=0 | BLOCKED | — | — | PC-only missing/truncated/unqualified erased-sector fixture |
| 51 | both_schema_crc | Combined local faults: App01 schema, App02 crc; expected App01 COMPAT_ERROR; App02 CRC_ERROR; sync WAIT; revisions 3/3; ready=0 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 52 | both_schema_schema | Combined local faults: App01 schema, App02 schema; expected App01 COMPAT_ERROR; App02 COMPAT_ERROR; sync WAIT; revisions 3/3; ready=0 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 53 | both_schema_compat_id | Combined local faults: App01 schema, App02 compat_id; expected App01 COMPAT_ERROR; App02 COMPAT_ERROR; sync WAIT; revisions 3/3; ready=0 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 54 | both_schema_range | Combined local faults: App01 schema, App02 range; expected App01 COMPAT_ERROR; App02 RANGE_ERROR; sync WAIT; revisions 3/3; ready=0 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 55 | both_compat_id_missing | Combined local faults: App01 compat_id, App02 missing; expected App01 COMPAT_ERROR; App02 MISSING; sync WAIT; revisions 3/3; ready=0 | BLOCKED | — | — | PC-only missing/truncated/unqualified erased-sector fixture |
| 56 | both_compat_id_blank | Combined local faults: App01 compat_id, App02 blank; expected App01 COMPAT_ERROR; App02 MISSING; sync WAIT; revisions 3/3; ready=0 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 57 | both_compat_id_short | Combined local faults: App01 compat_id, App02 short; expected App01 COMPAT_ERROR; App02 READ_ERROR; sync WAIT; revisions 3/3; ready=0 | BLOCKED | — | — | PC-only missing/truncated/unqualified erased-sector fixture |
| 58 | both_compat_id_crc | Combined local faults: App01 compat_id, App02 crc; expected App01 COMPAT_ERROR; App02 CRC_ERROR; sync WAIT; revisions 3/3; ready=0 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 59 | both_compat_id_schema | Combined local faults: App01 compat_id, App02 schema; expected App01 COMPAT_ERROR; App02 COMPAT_ERROR; sync WAIT; revisions 3/3; ready=0 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 60 | both_compat_id_compat_id | Combined local faults: App01 compat_id, App02 compat_id; expected App01 COMPAT_ERROR; App02 COMPAT_ERROR; sync WAIT; revisions 3/3; ready=0 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 61 | both_compat_id_range | Combined local faults: App01 compat_id, App02 range; expected App01 COMPAT_ERROR; App02 RANGE_ERROR; sync WAIT; revisions 3/3; ready=0 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 62 | both_range_missing | Combined local faults: App01 range, App02 missing; expected App01 RANGE_ERROR; App02 MISSING; sync WAIT; revisions 3/3; ready=0 | BLOCKED | — | — | PC-only missing/truncated/unqualified erased-sector fixture |
| 63 | both_range_blank | Combined local faults: App01 range, App02 blank; expected App01 RANGE_ERROR; App02 MISSING; sync WAIT; revisions 3/3; ready=0 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 64 | both_range_short | Combined local faults: App01 range, App02 short; expected App01 RANGE_ERROR; App02 READ_ERROR; sync WAIT; revisions 3/3; ready=0 | BLOCKED | — | — | PC-only missing/truncated/unqualified erased-sector fixture |
| 65 | both_range_crc | Combined local faults: App01 range, App02 crc; expected App01 RANGE_ERROR; App02 CRC_ERROR; sync WAIT; revisions 3/3; ready=0 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 66 | both_range_schema | Combined local faults: App01 range, App02 schema; expected App01 RANGE_ERROR; App02 COMPAT_ERROR; sync WAIT; revisions 3/3; ready=0 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 67 | both_range_compat_id | Combined local faults: App01 range, App02 compat_id; expected App01 RANGE_ERROR; App02 COMPAT_ERROR; sync WAIT; revisions 3/3; ready=0 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 68 | both_range_range | Combined local faults: App01 range, App02 range; expected App01 RANGE_ERROR; App02 RANGE_ERROR; sync WAIT; revisions 3/3; ready=0 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 69 | App01_header_magic | CRC-correct header corruption: App01_header_magic; expected App01 COMPAT_ERROR; App02 VALID; sync TIMEOUT; revisions 3/3; ready=0 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 70 | App01_header_format | CRC-correct header corruption: App01_header_format; expected App01 COMPAT_ERROR; App02 VALID; sync TIMEOUT; revisions 3/3; ready=0 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 71 | App01_header_core | CRC-correct header corruption: App01_header_core; expected App01 COMPAT_ERROR; App02 VALID; sync TIMEOUT; revisions 3/3; ready=0 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 72 | App01_header_count_zero | CRC-correct header corruption: App01_header_count_zero; expected App01 COMPAT_ERROR; App02 VALID; sync TIMEOUT; revisions 3/3; ready=0 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 73 | App01_header_count_extra | CRC-correct header corruption: App01_header_count_extra; expected App01 COMPAT_ERROR; App02 VALID; sync TIMEOUT; revisions 3/3; ready=0 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 74 | App01_header_revision_zero | CRC-correct header corruption: App01_header_revision_zero; expected App01 COMPAT_ERROR; App02 VALID; sync TIMEOUT; revisions 3/3; ready=0 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 75 | App01_header_id_zero | CRC-correct header corruption: App01_header_id_zero; expected App01 COMPAT_ERROR; App02 VALID; sync TIMEOUT; revisions 3/3; ready=0 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 76 | App01_blank_ff | Local dataset fault: App01_blank_ff; expected App01 MISSING; App02 VALID; sync TIMEOUT; revisions 3/3; ready=0 | BLOCKED | — | — | PC-only missing/truncated/unqualified erased-sector fixture |
| 77 | App02_header_magic | CRC-correct header corruption: App02_header_magic; expected App01 VALID; App02 COMPAT_ERROR; sync WAIT; revisions 3/3; ready=0 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 78 | App02_header_format | CRC-correct header corruption: App02_header_format; expected App01 VALID; App02 COMPAT_ERROR; sync WAIT; revisions 3/3; ready=0 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 79 | App02_header_core | CRC-correct header corruption: App02_header_core; expected App01 VALID; App02 COMPAT_ERROR; sync WAIT; revisions 3/3; ready=0 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 80 | App02_header_count_zero | CRC-correct header corruption: App02_header_count_zero; expected App01 VALID; App02 COMPAT_ERROR; sync WAIT; revisions 3/3; ready=0 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 81 | App02_header_count_extra | CRC-correct header corruption: App02_header_count_extra; expected App01 VALID; App02 COMPAT_ERROR; sync WAIT; revisions 3/3; ready=0 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 82 | App02_header_revision_zero | CRC-correct header corruption: App02_header_revision_zero; expected App01 VALID; App02 COMPAT_ERROR; sync WAIT; revisions 3/3; ready=0 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 83 | App02_header_id_zero | CRC-correct header corruption: App02_header_id_zero; expected App01 VALID; App02 COMPAT_ERROR; sync WAIT; revisions 3/3; ready=0 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 84 | App02_blank_ff | Local dataset fault: App02_blank_ff; expected App01 VALID; App02 MISSING; sync WAIT; revisions 3/3; ready=0 | BLOCKED | — | — | PC-only missing/truncated/unqualified erased-sector fixture |
| 85 | all_minimum | All calibration values at minimum bounds; expected App01 VALID; App02 VALID; sync OK; revisions 3/3; ready=1 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 86 | all_maximum | All calibration values at maximum bounds; expected App01 VALID; App02 VALID; sync OK; revisions 3/3; ready=1 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 87 | App01_slot0000_min | App01 parameter 0000: min; expected App01 VALID; App02 VALID; sync OK; revisions 3/3; ready=1 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 88 | App01_slot0000_max | App01 parameter 0000: max; expected App01 VALID; App02 VALID; sync OK; revisions 3/3; ready=1 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 89 | App01_slot0000_above_u8 | App01 parameter 0000: above_u8; expected App01 RANGE_ERROR; App02 VALID; sync TIMEOUT; revisions 3/3; ready=0 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 90 | App01_slot0001_min | App01 parameter 0001: min; expected App01 VALID; App02 VALID; sync OK; revisions 3/3; ready=1 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 91 | App01_slot0001_max | App01 parameter 0001: max; expected App01 VALID; App02 VALID; sync OK; revisions 3/3; ready=1 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 92 | App01_slot0001_above_u8 | App01 parameter 0001: above_u8; expected App01 RANGE_ERROR; App02 VALID; sync TIMEOUT; revisions 3/3; ready=0 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 93 | App01_slot0002_min | App01 parameter 0002: min; expected App01 VALID; App02 VALID; sync OK; revisions 3/3; ready=1 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 94 | App01_slot0002_max | App01 parameter 0002: max; expected App01 VALID; App02 VALID; sync OK; revisions 3/3; ready=1 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 95 | App01_slot0002_above_u8 | App01 parameter 0002: above_u8; expected App01 RANGE_ERROR; App02 VALID; sync TIMEOUT; revisions 3/3; ready=0 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 96 | App01_slot0003_min | App01 parameter 0003: min; expected App01 VALID; App02 VALID; sync OK; revisions 3/3; ready=1 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 97 | App01_slot0003_max | App01 parameter 0003: max; expected App01 VALID; App02 VALID; sync OK; revisions 3/3; ready=1 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 98 | App01_slot0003_above_u8 | App01 parameter 0003: above_u8; expected App01 RANGE_ERROR; App02 VALID; sync TIMEOUT; revisions 3/3; ready=0 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 99 | App01_slot0004_min | App01 parameter 0004: min; expected App01 VALID; App02 VALID; sync OK; revisions 3/3; ready=1 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 100 | App01_slot0004_max | App01 parameter 0004: max; expected App01 VALID; App02 VALID; sync OK; revisions 3/3; ready=1 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 101 | App01_slot0004_above_u8 | App01 parameter 0004: above_u8; expected App01 RANGE_ERROR; App02 VALID; sync TIMEOUT; revisions 3/3; ready=0 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 102 | App01_slot0005_min | App01 parameter 0005: min; expected App01 VALID; App02 VALID; sync OK; revisions 3/3; ready=1 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 103 | App01_slot0005_max | App01 parameter 0005: max; expected App01 VALID; App02 VALID; sync OK; revisions 3/3; ready=1 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 104 | App01_slot0005_above_u8 | App01 parameter 0005: above_u8; expected App01 RANGE_ERROR; App02 VALID; sync TIMEOUT; revisions 3/3; ready=0 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 105 | App01_slot0006_min | App01 parameter 0006: min; expected App01 VALID; App02 VALID; sync OK; revisions 3/3; ready=1 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 106 | App01_slot0006_max | App01 parameter 0006: max; expected App01 VALID; App02 VALID; sync OK; revisions 3/3; ready=1 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 107 | App01_slot0006_above_u8 | App01 parameter 0006: above_u8; expected App01 RANGE_ERROR; App02 VALID; sync TIMEOUT; revisions 3/3; ready=0 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 108 | App01_slot0007_min | App01 parameter 0007: min; expected App01 VALID; App02 VALID; sync OK; revisions 3/3; ready=1 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 109 | App01_slot0007_max | App01 parameter 0007: max; expected App01 VALID; App02 VALID; sync OK; revisions 3/3; ready=1 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 110 | App01_slot0007_above_u8 | App01 parameter 0007: above_u8; expected App01 RANGE_ERROR; App02 VALID; sync TIMEOUT; revisions 3/3; ready=0 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 111 | App01_slot0008_min | App01 parameter 0008: min; expected App01 VALID; App02 VALID; sync OK; revisions 3/3; ready=1 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 112 | App01_slot0008_max | App01 parameter 0008: max; expected App01 VALID; App02 VALID; sync OK; revisions 3/3; ready=1 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 113 | App01_slot0008_above_u8 | App01 parameter 0008: above_u8; expected App01 RANGE_ERROR; App02 VALID; sync TIMEOUT; revisions 3/3; ready=0 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 114 | App01_slot0009_min | App01 parameter 0009: min; expected App01 VALID; App02 VALID; sync OK; revisions 3/3; ready=1 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 115 | App01_slot0009_max | App01 parameter 0009: max; expected App01 VALID; App02 VALID; sync OK; revisions 3/3; ready=1 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 116 | App01_slot0009_above_u8 | App01 parameter 0009: above_u8; expected App01 RANGE_ERROR; App02 VALID; sync TIMEOUT; revisions 3/3; ready=0 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 117 | App01_slot0010_min | App01 parameter 0010: min; expected App01 VALID; App02 VALID; sync OK; revisions 3/3; ready=1 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 118 | App01_slot0010_max | App01 parameter 0010: max; expected App01 VALID; App02 VALID; sync OK; revisions 3/3; ready=1 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 119 | App01_slot0010_above_u8 | App01 parameter 0010: above_u8; expected App01 RANGE_ERROR; App02 VALID; sync TIMEOUT; revisions 3/3; ready=0 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 120 | App01_slot0011_min | App01 parameter 0011: min; expected App01 VALID; App02 VALID; sync OK; revisions 3/3; ready=1 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 121 | App01_slot0011_max | App01 parameter 0011: max; expected App01 VALID; App02 VALID; sync OK; revisions 3/3; ready=1 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 122 | App01_slot0011_above_u8 | App01 parameter 0011: above_u8; expected App01 RANGE_ERROR; App02 VALID; sync TIMEOUT; revisions 3/3; ready=0 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 123 | App01_slot0012_min | App01 parameter 0012: min; expected App01 VALID; App02 VALID; sync OK; revisions 3/3; ready=1 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 124 | App01_slot0012_max | App01 parameter 0012: max; expected App01 VALID; App02 VALID; sync OK; revisions 3/3; ready=1 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 125 | App01_slot0012_above_u8 | App01 parameter 0012: above_u8; expected App01 RANGE_ERROR; App02 VALID; sync TIMEOUT; revisions 3/3; ready=0 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 126 | App01_slot0013_min | App01 parameter 0013: min; expected App01 VALID; App02 VALID; sync OK; revisions 3/3; ready=1 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 127 | App01_slot0013_max | App01 parameter 0013: max; expected App01 VALID; App02 VALID; sync OK; revisions 3/3; ready=1 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 128 | App01_slot0013_above_u8 | App01 parameter 0013: above_u8; expected App01 RANGE_ERROR; App02 VALID; sync TIMEOUT; revisions 3/3; ready=0 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 129 | App01_slot0014_min | App01 parameter 0014: min; expected App01 VALID; App02 VALID; sync OK; revisions 3/3; ready=1 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 130 | App01_slot0014_max | App01 parameter 0014: max; expected App01 VALID; App02 VALID; sync OK; revisions 3/3; ready=1 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 131 | App01_slot0014_above_u8 | App01 parameter 0014: above_u8; expected App01 RANGE_ERROR; App02 VALID; sync TIMEOUT; revisions 3/3; ready=0 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 132 | App01_slot0015_min | App01 parameter 0015: min; expected App01 VALID; App02 VALID; sync OK; revisions 3/3; ready=1 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 133 | App01_slot0015_max | App01 parameter 0015: max; expected App01 VALID; App02 VALID; sync OK; revisions 3/3; ready=1 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 134 | App01_slot0015_above_u8 | App01 parameter 0015: above_u8; expected App01 RANGE_ERROR; App02 VALID; sync TIMEOUT; revisions 3/3; ready=0 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 135 | App01_slot0016_min | App01 parameter 0016: min; expected App01 VALID; App02 VALID; sync OK; revisions 3/3; ready=1 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 136 | App01_slot0016_max | App01 parameter 0016: max; expected App01 VALID; App02 VALID; sync OK; revisions 3/3; ready=1 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 137 | App01_slot0016_above_u8 | App01 parameter 0016: above_u8; expected App01 RANGE_ERROR; App02 VALID; sync TIMEOUT; revisions 3/3; ready=0 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 138 | App01_slot0017_min | App01 parameter 0017: min; expected App01 VALID; App02 VALID; sync OK; revisions 3/3; ready=1 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 139 | App01_slot0017_max | App01 parameter 0017: max; expected App01 VALID; App02 VALID; sync OK; revisions 3/3; ready=1 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 140 | App01_slot0017_above_u8 | App01 parameter 0017: above_u8; expected App01 RANGE_ERROR; App02 VALID; sync TIMEOUT; revisions 3/3; ready=0 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 141 | App01_slot0018_min | App01 parameter 0018: min; expected App01 VALID; App02 VALID; sync OK; revisions 3/3; ready=1 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 142 | App01_slot0018_max | App01 parameter 0018: max; expected App01 VALID; App02 VALID; sync OK; revisions 3/3; ready=1 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 143 | App01_slot0018_above_u8 | App01 parameter 0018: above_u8; expected App01 RANGE_ERROR; App02 VALID; sync TIMEOUT; revisions 3/3; ready=0 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 144 | App01_slot0019_min | App01 parameter 0019: min; expected App01 VALID; App02 VALID; sync OK; revisions 3/3; ready=1 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 145 | App01_slot0019_max | App01 parameter 0019: max; expected App01 VALID; App02 VALID; sync OK; revisions 3/3; ready=1 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 146 | App01_slot0019_above_u8 | App01 parameter 0019: above_u8; expected App01 RANGE_ERROR; App02 VALID; sync TIMEOUT; revisions 3/3; ready=0 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 147 | App01_slot0020_min | App01 parameter 0020: min; expected App01 VALID; App02 VALID; sync OK; revisions 3/3; ready=1 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 148 | App01_slot0020_max | App01 parameter 0020: max; expected App01 VALID; App02 VALID; sync OK; revisions 3/3; ready=1 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 149 | App01_slot0020_above_u8 | App01 parameter 0020: above_u8; expected App01 RANGE_ERROR; App02 VALID; sync TIMEOUT; revisions 3/3; ready=0 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 150 | App01_slot0021_min | App01 parameter 0021: min; expected App01 VALID; App02 VALID; sync OK; revisions 3/3; ready=1 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 151 | App01_slot0021_max | App01 parameter 0021: max; expected App01 VALID; App02 VALID; sync OK; revisions 3/3; ready=1 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 152 | App01_slot0021_above_u8 | App01 parameter 0021: above_u8; expected App01 RANGE_ERROR; App02 VALID; sync TIMEOUT; revisions 3/3; ready=0 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 153 | App01_slot0022_min | App01 parameter 0022: min; expected App01 VALID; App02 VALID; sync OK; revisions 3/3; ready=1 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 154 | App01_slot0022_max | App01 parameter 0022: max; expected App01 VALID; App02 VALID; sync OK; revisions 3/3; ready=1 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 155 | App01_slot0022_above_u8 | App01 parameter 0022: above_u8; expected App01 RANGE_ERROR; App02 VALID; sync TIMEOUT; revisions 3/3; ready=0 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 156 | App01_slot0023_min | App01 parameter 0023: min; expected App01 VALID; App02 VALID; sync OK; revisions 3/3; ready=1 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 157 | App01_slot0023_max | App01 parameter 0023: max; expected App01 VALID; App02 VALID; sync OK; revisions 3/3; ready=1 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 158 | App01_slot0023_above_u8 | App01 parameter 0023: above_u8; expected App01 RANGE_ERROR; App02 VALID; sync TIMEOUT; revisions 3/3; ready=0 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 159 | App01_slot0024_min | App01 parameter 0024: min; expected App01 VALID; App02 VALID; sync OK; revisions 3/3; ready=1 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 160 | App01_slot0024_max | App01 parameter 0024: max; expected App01 VALID; App02 VALID; sync OK; revisions 3/3; ready=1 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 161 | App01_slot0024_above_u8 | App01 parameter 0024: above_u8; expected App01 RANGE_ERROR; App02 VALID; sync TIMEOUT; revisions 3/3; ready=0 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 162 | App01_slot0025_min | App01 parameter 0025: min; expected App01 VALID; App02 VALID; sync OK; revisions 3/3; ready=1 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 163 | App01_slot0025_max | App01 parameter 0025: max; expected App01 VALID; App02 VALID; sync OK; revisions 3/3; ready=1 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 164 | App01_slot0025_above_u8 | App01 parameter 0025: above_u8; expected App01 RANGE_ERROR; App02 VALID; sync TIMEOUT; revisions 3/3; ready=0 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 165 | App01_slot0026_min | App01 parameter 0026: min; expected App01 VALID; App02 VALID; sync OK; revisions 3/3; ready=1 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 166 | App01_slot0026_max | App01 parameter 0026: max; expected App01 VALID; App02 VALID; sync OK; revisions 3/3; ready=1 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 167 | App01_slot0026_above_u8 | App01 parameter 0026: above_u8; expected App01 RANGE_ERROR; App02 VALID; sync TIMEOUT; revisions 3/3; ready=0 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 168 | App01_slot0027_min | App01 parameter 0027: min; expected App01 VALID; App02 VALID; sync OK; revisions 3/3; ready=1 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 169 | App01_slot0027_max | App01 parameter 0027: max; expected App01 VALID; App02 VALID; sync OK; revisions 3/3; ready=1 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 170 | App01_slot0027_above_u8 | App01 parameter 0027: above_u8; expected App01 RANGE_ERROR; App02 VALID; sync TIMEOUT; revisions 3/3; ready=0 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 171 | App02_slot0000_min | App02 parameter 0000: min; expected App01 VALID; App02 VALID; sync OK; revisions 3/3; ready=1 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 172 | App02_slot0000_max | App02 parameter 0000: max; expected App01 VALID; App02 VALID; sync OK; revisions 3/3; ready=1 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 173 | App02_slot0000_above_u8 | App02 parameter 0000: above_u8; expected App01 VALID; App02 RANGE_ERROR; sync WAIT; revisions 3/3; ready=0 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 174 | App02_slot0001_min | App02 parameter 0001: min; expected App01 VALID; App02 VALID; sync OK; revisions 3/3; ready=1 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 175 | App02_slot0001_max | App02 parameter 0001: max; expected App01 VALID; App02 VALID; sync OK; revisions 3/3; ready=1 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 176 | App02_slot0001_above_u8 | App02 parameter 0001: above_u8; expected App01 VALID; App02 RANGE_ERROR; sync WAIT; revisions 3/3; ready=0 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 177 | App02_slot0002_min | App02 parameter 0002: min; expected App01 VALID; App02 VALID; sync OK; revisions 3/3; ready=1 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 178 | App02_slot0002_max | App02 parameter 0002: max; expected App01 VALID; App02 VALID; sync OK; revisions 3/3; ready=1 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 179 | App02_slot0002_above_u8 | App02 parameter 0002: above_u8; expected App01 VALID; App02 RANGE_ERROR; sync WAIT; revisions 3/3; ready=0 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 180 | App02_slot0003_min | App02 parameter 0003: min; expected App01 VALID; App02 VALID; sync OK; revisions 3/3; ready=1 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 181 | App02_slot0003_max | App02 parameter 0003: max; expected App01 VALID; App02 VALID; sync OK; revisions 3/3; ready=1 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 182 | App02_slot0003_above_u8 | App02 parameter 0003: above_u8; expected App01 VALID; App02 RANGE_ERROR; sync WAIT; revisions 3/3; ready=0 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 183 | App02_slot0004_min | App02 parameter 0004: min; expected App01 VALID; App02 VALID; sync OK; revisions 3/3; ready=1 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 184 | App02_slot0004_max | App02 parameter 0004: max; expected App01 VALID; App02 VALID; sync OK; revisions 3/3; ready=1 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 185 | App02_slot0004_above_u8 | App02 parameter 0004: above_u8; expected App01 VALID; App02 RANGE_ERROR; sync WAIT; revisions 3/3; ready=0 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 186 | App02_slot0005_min | App02 parameter 0005: min; expected App01 VALID; App02 VALID; sync OK; revisions 3/3; ready=1 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 187 | App02_slot0005_max | App02 parameter 0005: max; expected App01 VALID; App02 VALID; sync OK; revisions 3/3; ready=1 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 188 | App02_slot0005_above_u8 | App02 parameter 0005: above_u8; expected App01 VALID; App02 RANGE_ERROR; sync WAIT; revisions 3/3; ready=0 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 189 | App02_slot0006_min | App02 parameter 0006: min; expected App01 VALID; App02 VALID; sync OK; revisions 3/3; ready=1 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 190 | App02_slot0006_max | App02 parameter 0006: max; expected App01 VALID; App02 VALID; sync OK; revisions 3/3; ready=1 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 191 | App02_slot0006_above_u8 | App02 parameter 0006: above_u8; expected App01 VALID; App02 RANGE_ERROR; sync WAIT; revisions 3/3; ready=0 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 192 | App02_slot0007_min | App02 parameter 0007: min; expected App01 VALID; App02 VALID; sync OK; revisions 3/3; ready=1 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 193 | App02_slot0007_max | App02 parameter 0007: max; expected App01 VALID; App02 VALID; sync OK; revisions 3/3; ready=1 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 194 | App02_slot0007_above_u8 | App02 parameter 0007: above_u8; expected App01 VALID; App02 RANGE_ERROR; sync WAIT; revisions 3/3; ready=0 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 195 | App02_slot0008_min | App02 parameter 0008: min; expected App01 VALID; App02 VALID; sync OK; revisions 3/3; ready=1 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 196 | App02_slot0008_max | App02 parameter 0008: max; expected App01 VALID; App02 VALID; sync OK; revisions 3/3; ready=1 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 197 | App02_slot0008_above_u8 | App02 parameter 0008: above_u8; expected App01 VALID; App02 RANGE_ERROR; sync WAIT; revisions 3/3; ready=0 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 198 | App02_slot0009_min | App02 parameter 0009: min; expected App01 VALID; App02 VALID; sync OK; revisions 3/3; ready=1 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 199 | App02_slot0009_max | App02 parameter 0009: max; expected App01 VALID; App02 VALID; sync OK; revisions 3/3; ready=1 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 200 | App02_slot0009_above_u8 | App02 parameter 0009: above_u8; expected App01 VALID; App02 RANGE_ERROR; sync WAIT; revisions 3/3; ready=0 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 201 | App02_slot0010_min | App02 parameter 0010: min; expected App01 VALID; App02 VALID; sync OK; revisions 3/3; ready=1 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 202 | App02_slot0010_max | App02 parameter 0010: max; expected App01 VALID; App02 VALID; sync OK; revisions 3/3; ready=1 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 203 | App02_slot0010_above_u8 | App02 parameter 0010: above_u8; expected App01 VALID; App02 RANGE_ERROR; sync WAIT; revisions 3/3; ready=0 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 204 | App02_slot0011_min | App02 parameter 0011: min; expected App01 VALID; App02 VALID; sync OK; revisions 3/3; ready=1 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 205 | App02_slot0011_max | App02 parameter 0011: max; expected App01 VALID; App02 VALID; sync OK; revisions 3/3; ready=1 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 206 | App02_slot0011_above_u8 | App02 parameter 0011: above_u8; expected App01 VALID; App02 RANGE_ERROR; sync WAIT; revisions 3/3; ready=0 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 207 | App02_slot0012_min | App02 parameter 0012: min; expected App01 VALID; App02 VALID; sync OK; revisions 3/3; ready=1 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 208 | App02_slot0012_max | App02 parameter 0012: max; expected App01 VALID; App02 VALID; sync OK; revisions 3/3; ready=1 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 209 | App02_slot0012_above_u8 | App02 parameter 0012: above_u8; expected App01 VALID; App02 RANGE_ERROR; sync WAIT; revisions 3/3; ready=0 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 210 | revision_mismatch_reverse | Two locally valid datasets, differing revisions: revision_mismatch_reverse; expected App01 VALID; App02 VALID; sync VERSION; revisions 4/3; ready=0 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 211 | App01_pair_byte00 | CRC-correct single SHA256 identity byte changed: App01_pair_byte00; expected App01 VALID; App02 VALID; sync VERSION; revisions 3/3; ready=0 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 212 | App01_pair_byte01 | CRC-correct single SHA256 identity byte changed: App01_pair_byte01; expected App01 VALID; App02 VALID; sync VERSION; revisions 3/3; ready=0 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 213 | App01_pair_byte02 | CRC-correct single SHA256 identity byte changed: App01_pair_byte02; expected App01 VALID; App02 VALID; sync VERSION; revisions 3/3; ready=0 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 214 | App01_pair_byte03 | CRC-correct single SHA256 identity byte changed: App01_pair_byte03; expected App01 VALID; App02 VALID; sync VERSION; revisions 3/3; ready=0 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 215 | App01_pair_byte04 | CRC-correct single SHA256 identity byte changed: App01_pair_byte04; expected App01 VALID; App02 VALID; sync VERSION; revisions 3/3; ready=0 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 216 | App01_pair_byte05 | CRC-correct single SHA256 identity byte changed: App01_pair_byte05; expected App01 VALID; App02 VALID; sync VERSION; revisions 3/3; ready=0 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 217 | App01_pair_byte06 | CRC-correct single SHA256 identity byte changed: App01_pair_byte06; expected App01 VALID; App02 VALID; sync VERSION; revisions 3/3; ready=0 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 218 | App01_pair_byte07 | CRC-correct single SHA256 identity byte changed: App01_pair_byte07; expected App01 VALID; App02 VALID; sync VERSION; revisions 3/3; ready=0 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 219 | App01_pair_byte08 | CRC-correct single SHA256 identity byte changed: App01_pair_byte08; expected App01 VALID; App02 VALID; sync VERSION; revisions 3/3; ready=0 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 220 | App01_pair_byte09 | CRC-correct single SHA256 identity byte changed: App01_pair_byte09; expected App01 VALID; App02 VALID; sync VERSION; revisions 3/3; ready=0 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 221 | App01_pair_byte10 | CRC-correct single SHA256 identity byte changed: App01_pair_byte10; expected App01 VALID; App02 VALID; sync VERSION; revisions 3/3; ready=0 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 222 | App01_pair_byte11 | CRC-correct single SHA256 identity byte changed: App01_pair_byte11; expected App01 VALID; App02 VALID; sync VERSION; revisions 3/3; ready=0 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 223 | App01_pair_byte12 | CRC-correct single SHA256 identity byte changed: App01_pair_byte12; expected App01 VALID; App02 VALID; sync VERSION; revisions 3/3; ready=0 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 224 | App01_pair_byte13 | CRC-correct single SHA256 identity byte changed: App01_pair_byte13; expected App01 VALID; App02 VALID; sync VERSION; revisions 3/3; ready=0 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 225 | App01_pair_byte14 | CRC-correct single SHA256 identity byte changed: App01_pair_byte14; expected App01 VALID; App02 VALID; sync VERSION; revisions 3/3; ready=0 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 226 | App01_pair_byte15 | CRC-correct single SHA256 identity byte changed: App01_pair_byte15; expected App01 VALID; App02 VALID; sync VERSION; revisions 3/3; ready=0 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 227 | App01_pair_byte16 | CRC-correct single SHA256 identity byte changed: App01_pair_byte16; expected App01 VALID; App02 VALID; sync VERSION; revisions 3/3; ready=0 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 228 | App01_pair_byte17 | CRC-correct single SHA256 identity byte changed: App01_pair_byte17; expected App01 VALID; App02 VALID; sync VERSION; revisions 3/3; ready=0 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 229 | App01_pair_byte18 | CRC-correct single SHA256 identity byte changed: App01_pair_byte18; expected App01 VALID; App02 VALID; sync VERSION; revisions 3/3; ready=0 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 230 | App01_pair_byte19 | CRC-correct single SHA256 identity byte changed: App01_pair_byte19; expected App01 VALID; App02 VALID; sync VERSION; revisions 3/3; ready=0 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 231 | App01_pair_byte20 | CRC-correct single SHA256 identity byte changed: App01_pair_byte20; expected App01 VALID; App02 VALID; sync VERSION; revisions 3/3; ready=0 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 232 | App01_pair_byte21 | CRC-correct single SHA256 identity byte changed: App01_pair_byte21; expected App01 VALID; App02 VALID; sync VERSION; revisions 3/3; ready=0 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 233 | App01_pair_byte22 | CRC-correct single SHA256 identity byte changed: App01_pair_byte22; expected App01 VALID; App02 VALID; sync VERSION; revisions 3/3; ready=0 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 234 | App01_pair_byte23 | CRC-correct single SHA256 identity byte changed: App01_pair_byte23; expected App01 VALID; App02 VALID; sync VERSION; revisions 3/3; ready=0 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 235 | App01_pair_byte24 | CRC-correct single SHA256 identity byte changed: App01_pair_byte24; expected App01 VALID; App02 VALID; sync VERSION; revisions 3/3; ready=0 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 236 | App01_pair_byte25 | CRC-correct single SHA256 identity byte changed: App01_pair_byte25; expected App01 VALID; App02 VALID; sync VERSION; revisions 3/3; ready=0 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 237 | App01_pair_byte26 | CRC-correct single SHA256 identity byte changed: App01_pair_byte26; expected App01 VALID; App02 VALID; sync VERSION; revisions 3/3; ready=0 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 238 | App01_pair_byte27 | CRC-correct single SHA256 identity byte changed: App01_pair_byte27; expected App01 VALID; App02 VALID; sync VERSION; revisions 3/3; ready=0 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 239 | App01_pair_byte28 | CRC-correct single SHA256 identity byte changed: App01_pair_byte28; expected App01 VALID; App02 VALID; sync VERSION; revisions 3/3; ready=0 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 240 | App01_pair_byte29 | CRC-correct single SHA256 identity byte changed: App01_pair_byte29; expected App01 VALID; App02 VALID; sync VERSION; revisions 3/3; ready=0 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 241 | App01_pair_byte30 | CRC-correct single SHA256 identity byte changed: App01_pair_byte30; expected App01 VALID; App02 VALID; sync VERSION; revisions 3/3; ready=0 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 242 | App01_pair_byte31 | CRC-correct single SHA256 identity byte changed: App01_pair_byte31; expected App01 VALID; App02 VALID; sync VERSION; revisions 3/3; ready=0 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 243 | App02_pair_byte00 | CRC-correct single SHA256 identity byte changed: App02_pair_byte00; expected App01 VALID; App02 VALID; sync VERSION; revisions 3/3; ready=0 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 244 | App02_pair_byte01 | CRC-correct single SHA256 identity byte changed: App02_pair_byte01; expected App01 VALID; App02 VALID; sync VERSION; revisions 3/3; ready=0 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 245 | App02_pair_byte02 | CRC-correct single SHA256 identity byte changed: App02_pair_byte02; expected App01 VALID; App02 VALID; sync VERSION; revisions 3/3; ready=0 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 246 | App02_pair_byte03 | CRC-correct single SHA256 identity byte changed: App02_pair_byte03; expected App01 VALID; App02 VALID; sync VERSION; revisions 3/3; ready=0 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 247 | App02_pair_byte04 | CRC-correct single SHA256 identity byte changed: App02_pair_byte04; expected App01 VALID; App02 VALID; sync VERSION; revisions 3/3; ready=0 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 248 | App02_pair_byte05 | CRC-correct single SHA256 identity byte changed: App02_pair_byte05; expected App01 VALID; App02 VALID; sync VERSION; revisions 3/3; ready=0 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 249 | App02_pair_byte06 | CRC-correct single SHA256 identity byte changed: App02_pair_byte06; expected App01 VALID; App02 VALID; sync VERSION; revisions 3/3; ready=0 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 250 | App02_pair_byte07 | CRC-correct single SHA256 identity byte changed: App02_pair_byte07; expected App01 VALID; App02 VALID; sync VERSION; revisions 3/3; ready=0 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 251 | App02_pair_byte08 | CRC-correct single SHA256 identity byte changed: App02_pair_byte08; expected App01 VALID; App02 VALID; sync VERSION; revisions 3/3; ready=0 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 252 | App02_pair_byte09 | CRC-correct single SHA256 identity byte changed: App02_pair_byte09; expected App01 VALID; App02 VALID; sync VERSION; revisions 3/3; ready=0 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 253 | App02_pair_byte10 | CRC-correct single SHA256 identity byte changed: App02_pair_byte10; expected App01 VALID; App02 VALID; sync VERSION; revisions 3/3; ready=0 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 254 | App02_pair_byte11 | CRC-correct single SHA256 identity byte changed: App02_pair_byte11; expected App01 VALID; App02 VALID; sync VERSION; revisions 3/3; ready=0 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 255 | App02_pair_byte12 | CRC-correct single SHA256 identity byte changed: App02_pair_byte12; expected App01 VALID; App02 VALID; sync VERSION; revisions 3/3; ready=0 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 256 | App02_pair_byte13 | CRC-correct single SHA256 identity byte changed: App02_pair_byte13; expected App01 VALID; App02 VALID; sync VERSION; revisions 3/3; ready=0 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 257 | App02_pair_byte14 | CRC-correct single SHA256 identity byte changed: App02_pair_byte14; expected App01 VALID; App02 VALID; sync VERSION; revisions 3/3; ready=0 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 258 | App02_pair_byte15 | CRC-correct single SHA256 identity byte changed: App02_pair_byte15; expected App01 VALID; App02 VALID; sync VERSION; revisions 3/3; ready=0 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 259 | App02_pair_byte16 | CRC-correct single SHA256 identity byte changed: App02_pair_byte16; expected App01 VALID; App02 VALID; sync VERSION; revisions 3/3; ready=0 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 260 | App02_pair_byte17 | CRC-correct single SHA256 identity byte changed: App02_pair_byte17; expected App01 VALID; App02 VALID; sync VERSION; revisions 3/3; ready=0 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 261 | App02_pair_byte18 | CRC-correct single SHA256 identity byte changed: App02_pair_byte18; expected App01 VALID; App02 VALID; sync VERSION; revisions 3/3; ready=0 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 262 | App02_pair_byte19 | CRC-correct single SHA256 identity byte changed: App02_pair_byte19; expected App01 VALID; App02 VALID; sync VERSION; revisions 3/3; ready=0 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 263 | App02_pair_byte20 | CRC-correct single SHA256 identity byte changed: App02_pair_byte20; expected App01 VALID; App02 VALID; sync VERSION; revisions 3/3; ready=0 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 264 | App02_pair_byte21 | CRC-correct single SHA256 identity byte changed: App02_pair_byte21; expected App01 VALID; App02 VALID; sync VERSION; revisions 3/3; ready=0 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 265 | App02_pair_byte22 | CRC-correct single SHA256 identity byte changed: App02_pair_byte22; expected App01 VALID; App02 VALID; sync VERSION; revisions 3/3; ready=0 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 266 | App02_pair_byte23 | CRC-correct single SHA256 identity byte changed: App02_pair_byte23; expected App01 VALID; App02 VALID; sync VERSION; revisions 3/3; ready=0 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 267 | App02_pair_byte24 | CRC-correct single SHA256 identity byte changed: App02_pair_byte24; expected App01 VALID; App02 VALID; sync VERSION; revisions 3/3; ready=0 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 268 | App02_pair_byte25 | CRC-correct single SHA256 identity byte changed: App02_pair_byte25; expected App01 VALID; App02 VALID; sync VERSION; revisions 3/3; ready=0 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 269 | App02_pair_byte26 | CRC-correct single SHA256 identity byte changed: App02_pair_byte26; expected App01 VALID; App02 VALID; sync VERSION; revisions 3/3; ready=0 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 270 | App02_pair_byte27 | CRC-correct single SHA256 identity byte changed: App02_pair_byte27; expected App01 VALID; App02 VALID; sync VERSION; revisions 3/3; ready=0 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 271 | App02_pair_byte28 | CRC-correct single SHA256 identity byte changed: App02_pair_byte28; expected App01 VALID; App02 VALID; sync VERSION; revisions 3/3; ready=0 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 272 | App02_pair_byte29 | CRC-correct single SHA256 identity byte changed: App02_pair_byte29; expected App01 VALID; App02 VALID; sync VERSION; revisions 3/3; ready=0 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 273 | App02_pair_byte30 | CRC-correct single SHA256 identity byte changed: App02_pair_byte30; expected App01 VALID; App02 VALID; sync VERSION; revisions 3/3; ready=0 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 274 | revision_boundary_1 | Both valid datasets at revision 1; expected App01 VALID; App02 VALID; sync OK; revisions 1/1; ready=1 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 275 | revision_boundary_4294967295 | Both valid datasets at revision 4294967295; expected App01 VALID; App02 VALID; sync OK; revisions 4294967295/4294967295; ready=1 | PASS | PASS | PASS | FLASH/RAM and CAN UDS/DM1 |
| 276 | msw_only_preservation | Requires independent MSW update and before/after full FDS evidence | BLOCKED | — | — | Requires independent MSW update and before/after full FDS evidence |
| 277 | dst_only_preservation | Requires before/after MSW evidence; addressed MSW bytes checked per case | BLOCKED | — | — | Requires before/after MSW evidence; addressed MSW bytes checked per case |
| 278 | independent_core_reset | Requires qualified reset and cross-core supervision | BLOCKED | — | — | Requires qualified reset and cross-core supervision |
| 279 | interrupted_flash | Requires qualified recovery and fault-injection method | BLOCKED | — | — | Requires qualified recovery and fault-injection method |
| 280 | uds_f182_and_dm1 | Requires independent UDS/CAN acquisition | BLOCKED | — | — | Requires independent UDS/CAN acquisition |
| 281 | rejected_import_no_write | Requires pre-import RAM snapshot at each core | BLOCKED | — | — | Requires pre-import RAM snapshot at each core |
| 282 | stale_sync_and_counter_wrap | Requires qualified synchronization fault injection | BLOCKED | — | — | Requires qualified synchronization fault injection |
| 283 | warm_restart | Requires separate reset and repeated evidence | BLOCKED | — | — | Requires separate reset and repeated evidence |
| 284 | active_dtc | Requested bits checked; active MATCH DTC and CAN DM1 require independent evidence | BLOCKED | — | — | Requested bits checked; active MATCH DTC and CAN DM1 require independent evidence |
| 285 | cyclic_business_execution | Requires target execution trace rather than only ready flag | BLOCKED | — | — | Requires target execution trace rather than only ready flag |

## Tous les scénarios PC

pc_cases.json conserve états, valeurs attendues et rapports observés pour chaque PASS. Le dossier pc contient les fixtures, logs et rapports natifs.

| N° | Scénario | Description | Verdict PC | Détail |
|---:|---|---|---|---|
| 1 | nominal_excel | Valid calibration: nominal_excel; expected App01 VALID; App02 VALID; sync OK; revisions 3/3; ready=1 | NOT_RUN | PC not executed |
| 2 | nominal_nondefault | Valid calibration: nominal_nondefault; expected App01 VALID; App02 VALID; sync OK; revisions 3/3; ready=1 | NOT_RUN | PC not executed |
| 3 | App01_missing | Local dataset fault: App01_missing; expected App01 MISSING; App02 VALID; sync TIMEOUT; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 4 | App01_blank | Local dataset fault: App01_blank; expected App01 MISSING; App02 VALID; sync TIMEOUT; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 5 | App01_short | Local dataset fault: App01_short; expected App01 READ_ERROR; App02 VALID; sync TIMEOUT; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 6 | App01_crc | Local dataset fault: App01_crc; expected App01 CRC_ERROR; App02 VALID; sync TIMEOUT; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 7 | App01_schema | Local dataset fault: App01_schema; expected App01 COMPAT_ERROR; App02 VALID; sync TIMEOUT; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 8 | App01_compat_id | Local dataset fault: App01_compat_id; expected App01 COMPAT_ERROR; App02 VALID; sync TIMEOUT; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 9 | App01_range | Local dataset fault: App01_range; expected App01 RANGE_ERROR; App02 VALID; sync TIMEOUT; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 10 | App02_missing | Local dataset fault: App02_missing; expected App01 VALID; App02 MISSING; sync WAIT; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 11 | App02_blank | Local dataset fault: App02_blank; expected App01 VALID; App02 MISSING; sync WAIT; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 12 | App02_short | Local dataset fault: App02_short; expected App01 VALID; App02 READ_ERROR; sync WAIT; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 13 | App02_crc | Local dataset fault: App02_crc; expected App01 VALID; App02 CRC_ERROR; sync WAIT; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 14 | App02_schema | Local dataset fault: App02_schema; expected App01 VALID; App02 COMPAT_ERROR; sync WAIT; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 15 | App02_compat_id | Local dataset fault: App02_compat_id; expected App01 VALID; App02 COMPAT_ERROR; sync WAIT; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 16 | App02_range | Local dataset fault: App02_range; expected App01 VALID; App02 RANGE_ERROR; sync WAIT; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 17 | revision_mismatch | Two locally valid datasets, differing revisions: revision_mismatch; expected App01 VALID; App02 VALID; sync VERSION; revisions 3/4; ready=0 | NOT_RUN | PC not executed |
| 18 | pair_mismatch_same_revision | Same revision; different pair identity, last SHA256 byte changed; expected App01 VALID; App02 VALID; sync VERSION; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 19 | sync_request_error | Inject synchronization request error in PC profile; expected App01 VALID; App02 VALID; sync INVALID; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 20 | both_missing_missing | Combined local faults: App01 missing, App02 missing; expected App01 MISSING; App02 MISSING; sync WAIT; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 21 | both_missing_blank | Combined local faults: App01 missing, App02 blank; expected App01 MISSING; App02 MISSING; sync WAIT; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 22 | both_missing_short | Combined local faults: App01 missing, App02 short; expected App01 MISSING; App02 READ_ERROR; sync WAIT; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 23 | both_missing_crc | Combined local faults: App01 missing, App02 crc; expected App01 MISSING; App02 CRC_ERROR; sync WAIT; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 24 | both_missing_schema | Combined local faults: App01 missing, App02 schema; expected App01 MISSING; App02 COMPAT_ERROR; sync WAIT; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 25 | both_missing_compat_id | Combined local faults: App01 missing, App02 compat_id; expected App01 MISSING; App02 COMPAT_ERROR; sync WAIT; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 26 | both_missing_range | Combined local faults: App01 missing, App02 range; expected App01 MISSING; App02 RANGE_ERROR; sync WAIT; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 27 | both_blank_missing | Combined local faults: App01 blank, App02 missing; expected App01 MISSING; App02 MISSING; sync WAIT; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 28 | both_blank_blank | Combined local faults: App01 blank, App02 blank; expected App01 MISSING; App02 MISSING; sync WAIT; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 29 | both_blank_short | Combined local faults: App01 blank, App02 short; expected App01 MISSING; App02 READ_ERROR; sync WAIT; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 30 | both_blank_crc | Combined local faults: App01 blank, App02 crc; expected App01 MISSING; App02 CRC_ERROR; sync WAIT; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 31 | both_blank_schema | Combined local faults: App01 blank, App02 schema; expected App01 MISSING; App02 COMPAT_ERROR; sync WAIT; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 32 | both_blank_compat_id | Combined local faults: App01 blank, App02 compat_id; expected App01 MISSING; App02 COMPAT_ERROR; sync WAIT; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 33 | both_blank_range | Combined local faults: App01 blank, App02 range; expected App01 MISSING; App02 RANGE_ERROR; sync WAIT; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 34 | both_short_missing | Combined local faults: App01 short, App02 missing; expected App01 READ_ERROR; App02 MISSING; sync WAIT; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 35 | both_short_blank | Combined local faults: App01 short, App02 blank; expected App01 READ_ERROR; App02 MISSING; sync WAIT; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 36 | both_short_short | Combined local faults: App01 short, App02 short; expected App01 READ_ERROR; App02 READ_ERROR; sync WAIT; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 37 | both_short_crc | Combined local faults: App01 short, App02 crc; expected App01 READ_ERROR; App02 CRC_ERROR; sync WAIT; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 38 | both_short_schema | Combined local faults: App01 short, App02 schema; expected App01 READ_ERROR; App02 COMPAT_ERROR; sync WAIT; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 39 | both_short_compat_id | Combined local faults: App01 short, App02 compat_id; expected App01 READ_ERROR; App02 COMPAT_ERROR; sync WAIT; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 40 | both_short_range | Combined local faults: App01 short, App02 range; expected App01 READ_ERROR; App02 RANGE_ERROR; sync WAIT; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 41 | both_crc_missing | Combined local faults: App01 crc, App02 missing; expected App01 CRC_ERROR; App02 MISSING; sync WAIT; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 42 | both_crc_blank | Combined local faults: App01 crc, App02 blank; expected App01 CRC_ERROR; App02 MISSING; sync WAIT; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 43 | both_crc_short | Combined local faults: App01 crc, App02 short; expected App01 CRC_ERROR; App02 READ_ERROR; sync WAIT; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 44 | both_crc_crc | Combined local faults: App01 crc, App02 crc; expected App01 CRC_ERROR; App02 CRC_ERROR; sync WAIT; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 45 | both_crc_schema | Combined local faults: App01 crc, App02 schema; expected App01 CRC_ERROR; App02 COMPAT_ERROR; sync WAIT; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 46 | both_crc_compat_id | Combined local faults: App01 crc, App02 compat_id; expected App01 CRC_ERROR; App02 COMPAT_ERROR; sync WAIT; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 47 | both_crc_range | Combined local faults: App01 crc, App02 range; expected App01 CRC_ERROR; App02 RANGE_ERROR; sync WAIT; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 48 | both_schema_missing | Combined local faults: App01 schema, App02 missing; expected App01 COMPAT_ERROR; App02 MISSING; sync WAIT; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 49 | both_schema_blank | Combined local faults: App01 schema, App02 blank; expected App01 COMPAT_ERROR; App02 MISSING; sync WAIT; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 50 | both_schema_short | Combined local faults: App01 schema, App02 short; expected App01 COMPAT_ERROR; App02 READ_ERROR; sync WAIT; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 51 | both_schema_crc | Combined local faults: App01 schema, App02 crc; expected App01 COMPAT_ERROR; App02 CRC_ERROR; sync WAIT; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 52 | both_schema_schema | Combined local faults: App01 schema, App02 schema; expected App01 COMPAT_ERROR; App02 COMPAT_ERROR; sync WAIT; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 53 | both_schema_compat_id | Combined local faults: App01 schema, App02 compat_id; expected App01 COMPAT_ERROR; App02 COMPAT_ERROR; sync WAIT; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 54 | both_schema_range | Combined local faults: App01 schema, App02 range; expected App01 COMPAT_ERROR; App02 RANGE_ERROR; sync WAIT; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 55 | both_compat_id_missing | Combined local faults: App01 compat_id, App02 missing; expected App01 COMPAT_ERROR; App02 MISSING; sync WAIT; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 56 | both_compat_id_blank | Combined local faults: App01 compat_id, App02 blank; expected App01 COMPAT_ERROR; App02 MISSING; sync WAIT; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 57 | both_compat_id_short | Combined local faults: App01 compat_id, App02 short; expected App01 COMPAT_ERROR; App02 READ_ERROR; sync WAIT; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 58 | both_compat_id_crc | Combined local faults: App01 compat_id, App02 crc; expected App01 COMPAT_ERROR; App02 CRC_ERROR; sync WAIT; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 59 | both_compat_id_schema | Combined local faults: App01 compat_id, App02 schema; expected App01 COMPAT_ERROR; App02 COMPAT_ERROR; sync WAIT; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 60 | both_compat_id_compat_id | Combined local faults: App01 compat_id, App02 compat_id; expected App01 COMPAT_ERROR; App02 COMPAT_ERROR; sync WAIT; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 61 | both_compat_id_range | Combined local faults: App01 compat_id, App02 range; expected App01 COMPAT_ERROR; App02 RANGE_ERROR; sync WAIT; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 62 | both_range_missing | Combined local faults: App01 range, App02 missing; expected App01 RANGE_ERROR; App02 MISSING; sync WAIT; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 63 | both_range_blank | Combined local faults: App01 range, App02 blank; expected App01 RANGE_ERROR; App02 MISSING; sync WAIT; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 64 | both_range_short | Combined local faults: App01 range, App02 short; expected App01 RANGE_ERROR; App02 READ_ERROR; sync WAIT; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 65 | both_range_crc | Combined local faults: App01 range, App02 crc; expected App01 RANGE_ERROR; App02 CRC_ERROR; sync WAIT; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 66 | both_range_schema | Combined local faults: App01 range, App02 schema; expected App01 RANGE_ERROR; App02 COMPAT_ERROR; sync WAIT; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 67 | both_range_compat_id | Combined local faults: App01 range, App02 compat_id; expected App01 RANGE_ERROR; App02 COMPAT_ERROR; sync WAIT; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 68 | both_range_range | Combined local faults: App01 range, App02 range; expected App01 RANGE_ERROR; App02 RANGE_ERROR; sync WAIT; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 69 | App01_header_magic | CRC-correct header corruption: App01_header_magic; expected App01 COMPAT_ERROR; App02 VALID; sync TIMEOUT; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 70 | App01_header_format | CRC-correct header corruption: App01_header_format; expected App01 COMPAT_ERROR; App02 VALID; sync TIMEOUT; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 71 | App01_header_core | CRC-correct header corruption: App01_header_core; expected App01 COMPAT_ERROR; App02 VALID; sync TIMEOUT; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 72 | App01_header_count_zero | CRC-correct header corruption: App01_header_count_zero; expected App01 COMPAT_ERROR; App02 VALID; sync TIMEOUT; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 73 | App01_header_count_extra | CRC-correct header corruption: App01_header_count_extra; expected App01 COMPAT_ERROR; App02 VALID; sync TIMEOUT; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 74 | App01_header_revision_zero | CRC-correct header corruption: App01_header_revision_zero; expected App01 COMPAT_ERROR; App02 VALID; sync TIMEOUT; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 75 | App01_header_id_zero | CRC-correct header corruption: App01_header_id_zero; expected App01 COMPAT_ERROR; App02 VALID; sync TIMEOUT; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 76 | App01_blank_ff | Local dataset fault: App01_blank_ff; expected App01 MISSING; App02 VALID; sync TIMEOUT; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 77 | App02_header_magic | CRC-correct header corruption: App02_header_magic; expected App01 VALID; App02 COMPAT_ERROR; sync WAIT; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 78 | App02_header_format | CRC-correct header corruption: App02_header_format; expected App01 VALID; App02 COMPAT_ERROR; sync WAIT; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 79 | App02_header_core | CRC-correct header corruption: App02_header_core; expected App01 VALID; App02 COMPAT_ERROR; sync WAIT; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 80 | App02_header_count_zero | CRC-correct header corruption: App02_header_count_zero; expected App01 VALID; App02 COMPAT_ERROR; sync WAIT; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 81 | App02_header_count_extra | CRC-correct header corruption: App02_header_count_extra; expected App01 VALID; App02 COMPAT_ERROR; sync WAIT; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 82 | App02_header_revision_zero | CRC-correct header corruption: App02_header_revision_zero; expected App01 VALID; App02 COMPAT_ERROR; sync WAIT; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 83 | App02_header_id_zero | CRC-correct header corruption: App02_header_id_zero; expected App01 VALID; App02 COMPAT_ERROR; sync WAIT; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 84 | App02_blank_ff | Local dataset fault: App02_blank_ff; expected App01 VALID; App02 MISSING; sync WAIT; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 85 | all_minimum | All calibration values at minimum bounds; expected App01 VALID; App02 VALID; sync OK; revisions 3/3; ready=1 | NOT_RUN | PC not executed |
| 86 | all_maximum | All calibration values at maximum bounds; expected App01 VALID; App02 VALID; sync OK; revisions 3/3; ready=1 | NOT_RUN | PC not executed |
| 87 | App01_slot0000_min | App01 parameter 0000: min; expected App01 VALID; App02 VALID; sync OK; revisions 3/3; ready=1 | NOT_RUN | PC not executed |
| 88 | App01_slot0000_max | App01 parameter 0000: max; expected App01 VALID; App02 VALID; sync OK; revisions 3/3; ready=1 | NOT_RUN | PC not executed |
| 89 | App01_slot0000_above_u8 | App01 parameter 0000: above_u8; expected App01 RANGE_ERROR; App02 VALID; sync TIMEOUT; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 90 | App01_slot0001_min | App01 parameter 0001: min; expected App01 VALID; App02 VALID; sync OK; revisions 3/3; ready=1 | NOT_RUN | PC not executed |
| 91 | App01_slot0001_max | App01 parameter 0001: max; expected App01 VALID; App02 VALID; sync OK; revisions 3/3; ready=1 | NOT_RUN | PC not executed |
| 92 | App01_slot0001_above_u8 | App01 parameter 0001: above_u8; expected App01 RANGE_ERROR; App02 VALID; sync TIMEOUT; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 93 | App01_slot0002_min | App01 parameter 0002: min; expected App01 VALID; App02 VALID; sync OK; revisions 3/3; ready=1 | NOT_RUN | PC not executed |
| 94 | App01_slot0002_max | App01 parameter 0002: max; expected App01 VALID; App02 VALID; sync OK; revisions 3/3; ready=1 | NOT_RUN | PC not executed |
| 95 | App01_slot0002_above_u8 | App01 parameter 0002: above_u8; expected App01 RANGE_ERROR; App02 VALID; sync TIMEOUT; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 96 | App01_slot0003_min | App01 parameter 0003: min; expected App01 VALID; App02 VALID; sync OK; revisions 3/3; ready=1 | NOT_RUN | PC not executed |
| 97 | App01_slot0003_max | App01 parameter 0003: max; expected App01 VALID; App02 VALID; sync OK; revisions 3/3; ready=1 | NOT_RUN | PC not executed |
| 98 | App01_slot0003_above_u8 | App01 parameter 0003: above_u8; expected App01 RANGE_ERROR; App02 VALID; sync TIMEOUT; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 99 | App01_slot0004_min | App01 parameter 0004: min; expected App01 VALID; App02 VALID; sync OK; revisions 3/3; ready=1 | NOT_RUN | PC not executed |
| 100 | App01_slot0004_max | App01 parameter 0004: max; expected App01 VALID; App02 VALID; sync OK; revisions 3/3; ready=1 | NOT_RUN | PC not executed |
| 101 | App01_slot0004_above_u8 | App01 parameter 0004: above_u8; expected App01 RANGE_ERROR; App02 VALID; sync TIMEOUT; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 102 | App01_slot0005_min | App01 parameter 0005: min; expected App01 VALID; App02 VALID; sync OK; revisions 3/3; ready=1 | NOT_RUN | PC not executed |
| 103 | App01_slot0005_max | App01 parameter 0005: max; expected App01 VALID; App02 VALID; sync OK; revisions 3/3; ready=1 | NOT_RUN | PC not executed |
| 104 | App01_slot0005_above_u8 | App01 parameter 0005: above_u8; expected App01 RANGE_ERROR; App02 VALID; sync TIMEOUT; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 105 | App01_slot0006_min | App01 parameter 0006: min; expected App01 VALID; App02 VALID; sync OK; revisions 3/3; ready=1 | NOT_RUN | PC not executed |
| 106 | App01_slot0006_max | App01 parameter 0006: max; expected App01 VALID; App02 VALID; sync OK; revisions 3/3; ready=1 | NOT_RUN | PC not executed |
| 107 | App01_slot0006_above_u8 | App01 parameter 0006: above_u8; expected App01 RANGE_ERROR; App02 VALID; sync TIMEOUT; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 108 | App01_slot0007_min | App01 parameter 0007: min; expected App01 VALID; App02 VALID; sync OK; revisions 3/3; ready=1 | NOT_RUN | PC not executed |
| 109 | App01_slot0007_max | App01 parameter 0007: max; expected App01 VALID; App02 VALID; sync OK; revisions 3/3; ready=1 | NOT_RUN | PC not executed |
| 110 | App01_slot0007_above_u8 | App01 parameter 0007: above_u8; expected App01 RANGE_ERROR; App02 VALID; sync TIMEOUT; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 111 | App01_slot0008_min | App01 parameter 0008: min; expected App01 VALID; App02 VALID; sync OK; revisions 3/3; ready=1 | NOT_RUN | PC not executed |
| 112 | App01_slot0008_max | App01 parameter 0008: max; expected App01 VALID; App02 VALID; sync OK; revisions 3/3; ready=1 | NOT_RUN | PC not executed |
| 113 | App01_slot0008_above_u8 | App01 parameter 0008: above_u8; expected App01 RANGE_ERROR; App02 VALID; sync TIMEOUT; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 114 | App01_slot0009_min | App01 parameter 0009: min; expected App01 VALID; App02 VALID; sync OK; revisions 3/3; ready=1 | NOT_RUN | PC not executed |
| 115 | App01_slot0009_max | App01 parameter 0009: max; expected App01 VALID; App02 VALID; sync OK; revisions 3/3; ready=1 | NOT_RUN | PC not executed |
| 116 | App01_slot0009_above_u8 | App01 parameter 0009: above_u8; expected App01 RANGE_ERROR; App02 VALID; sync TIMEOUT; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 117 | App01_slot0010_min | App01 parameter 0010: min; expected App01 VALID; App02 VALID; sync OK; revisions 3/3; ready=1 | NOT_RUN | PC not executed |
| 118 | App01_slot0010_max | App01 parameter 0010: max; expected App01 VALID; App02 VALID; sync OK; revisions 3/3; ready=1 | NOT_RUN | PC not executed |
| 119 | App01_slot0010_above_u8 | App01 parameter 0010: above_u8; expected App01 RANGE_ERROR; App02 VALID; sync TIMEOUT; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 120 | App01_slot0011_min | App01 parameter 0011: min; expected App01 VALID; App02 VALID; sync OK; revisions 3/3; ready=1 | NOT_RUN | PC not executed |
| 121 | App01_slot0011_max | App01 parameter 0011: max; expected App01 VALID; App02 VALID; sync OK; revisions 3/3; ready=1 | NOT_RUN | PC not executed |
| 122 | App01_slot0011_above_u8 | App01 parameter 0011: above_u8; expected App01 RANGE_ERROR; App02 VALID; sync TIMEOUT; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 123 | App01_slot0012_min | App01 parameter 0012: min; expected App01 VALID; App02 VALID; sync OK; revisions 3/3; ready=1 | NOT_RUN | PC not executed |
| 124 | App01_slot0012_max | App01 parameter 0012: max; expected App01 VALID; App02 VALID; sync OK; revisions 3/3; ready=1 | NOT_RUN | PC not executed |
| 125 | App01_slot0012_above_u8 | App01 parameter 0012: above_u8; expected App01 RANGE_ERROR; App02 VALID; sync TIMEOUT; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 126 | App01_slot0013_min | App01 parameter 0013: min; expected App01 VALID; App02 VALID; sync OK; revisions 3/3; ready=1 | NOT_RUN | PC not executed |
| 127 | App01_slot0013_max | App01 parameter 0013: max; expected App01 VALID; App02 VALID; sync OK; revisions 3/3; ready=1 | NOT_RUN | PC not executed |
| 128 | App01_slot0013_above_u8 | App01 parameter 0013: above_u8; expected App01 RANGE_ERROR; App02 VALID; sync TIMEOUT; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 129 | App01_slot0014_min | App01 parameter 0014: min; expected App01 VALID; App02 VALID; sync OK; revisions 3/3; ready=1 | NOT_RUN | PC not executed |
| 130 | App01_slot0014_max | App01 parameter 0014: max; expected App01 VALID; App02 VALID; sync OK; revisions 3/3; ready=1 | NOT_RUN | PC not executed |
| 131 | App01_slot0014_above_u8 | App01 parameter 0014: above_u8; expected App01 RANGE_ERROR; App02 VALID; sync TIMEOUT; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 132 | App01_slot0015_min | App01 parameter 0015: min; expected App01 VALID; App02 VALID; sync OK; revisions 3/3; ready=1 | NOT_RUN | PC not executed |
| 133 | App01_slot0015_max | App01 parameter 0015: max; expected App01 VALID; App02 VALID; sync OK; revisions 3/3; ready=1 | NOT_RUN | PC not executed |
| 134 | App01_slot0015_above_u8 | App01 parameter 0015: above_u8; expected App01 RANGE_ERROR; App02 VALID; sync TIMEOUT; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 135 | App01_slot0016_min | App01 parameter 0016: min; expected App01 VALID; App02 VALID; sync OK; revisions 3/3; ready=1 | NOT_RUN | PC not executed |
| 136 | App01_slot0016_max | App01 parameter 0016: max; expected App01 VALID; App02 VALID; sync OK; revisions 3/3; ready=1 | NOT_RUN | PC not executed |
| 137 | App01_slot0016_above_u8 | App01 parameter 0016: above_u8; expected App01 RANGE_ERROR; App02 VALID; sync TIMEOUT; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 138 | App01_slot0017_min | App01 parameter 0017: min; expected App01 VALID; App02 VALID; sync OK; revisions 3/3; ready=1 | NOT_RUN | PC not executed |
| 139 | App01_slot0017_max | App01 parameter 0017: max; expected App01 VALID; App02 VALID; sync OK; revisions 3/3; ready=1 | NOT_RUN | PC not executed |
| 140 | App01_slot0017_above_u8 | App01 parameter 0017: above_u8; expected App01 RANGE_ERROR; App02 VALID; sync TIMEOUT; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 141 | App01_slot0018_min | App01 parameter 0018: min; expected App01 VALID; App02 VALID; sync OK; revisions 3/3; ready=1 | NOT_RUN | PC not executed |
| 142 | App01_slot0018_max | App01 parameter 0018: max; expected App01 VALID; App02 VALID; sync OK; revisions 3/3; ready=1 | NOT_RUN | PC not executed |
| 143 | App01_slot0018_above_u8 | App01 parameter 0018: above_u8; expected App01 RANGE_ERROR; App02 VALID; sync TIMEOUT; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 144 | App01_slot0019_min | App01 parameter 0019: min; expected App01 VALID; App02 VALID; sync OK; revisions 3/3; ready=1 | NOT_RUN | PC not executed |
| 145 | App01_slot0019_max | App01 parameter 0019: max; expected App01 VALID; App02 VALID; sync OK; revisions 3/3; ready=1 | NOT_RUN | PC not executed |
| 146 | App01_slot0019_above_u8 | App01 parameter 0019: above_u8; expected App01 RANGE_ERROR; App02 VALID; sync TIMEOUT; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 147 | App01_slot0020_min | App01 parameter 0020: min; expected App01 VALID; App02 VALID; sync OK; revisions 3/3; ready=1 | NOT_RUN | PC not executed |
| 148 | App01_slot0020_max | App01 parameter 0020: max; expected App01 VALID; App02 VALID; sync OK; revisions 3/3; ready=1 | NOT_RUN | PC not executed |
| 149 | App01_slot0020_above_u8 | App01 parameter 0020: above_u8; expected App01 RANGE_ERROR; App02 VALID; sync TIMEOUT; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 150 | App01_slot0021_min | App01 parameter 0021: min; expected App01 VALID; App02 VALID; sync OK; revisions 3/3; ready=1 | NOT_RUN | PC not executed |
| 151 | App01_slot0021_max | App01 parameter 0021: max; expected App01 VALID; App02 VALID; sync OK; revisions 3/3; ready=1 | NOT_RUN | PC not executed |
| 152 | App01_slot0021_above_u8 | App01 parameter 0021: above_u8; expected App01 RANGE_ERROR; App02 VALID; sync TIMEOUT; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 153 | App01_slot0022_min | App01 parameter 0022: min; expected App01 VALID; App02 VALID; sync OK; revisions 3/3; ready=1 | NOT_RUN | PC not executed |
| 154 | App01_slot0022_max | App01 parameter 0022: max; expected App01 VALID; App02 VALID; sync OK; revisions 3/3; ready=1 | NOT_RUN | PC not executed |
| 155 | App01_slot0022_above_u8 | App01 parameter 0022: above_u8; expected App01 RANGE_ERROR; App02 VALID; sync TIMEOUT; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 156 | App01_slot0023_min | App01 parameter 0023: min; expected App01 VALID; App02 VALID; sync OK; revisions 3/3; ready=1 | NOT_RUN | PC not executed |
| 157 | App01_slot0023_max | App01 parameter 0023: max; expected App01 VALID; App02 VALID; sync OK; revisions 3/3; ready=1 | NOT_RUN | PC not executed |
| 158 | App01_slot0023_above_u8 | App01 parameter 0023: above_u8; expected App01 RANGE_ERROR; App02 VALID; sync TIMEOUT; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 159 | App01_slot0024_min | App01 parameter 0024: min; expected App01 VALID; App02 VALID; sync OK; revisions 3/3; ready=1 | NOT_RUN | PC not executed |
| 160 | App01_slot0024_max | App01 parameter 0024: max; expected App01 VALID; App02 VALID; sync OK; revisions 3/3; ready=1 | NOT_RUN | PC not executed |
| 161 | App01_slot0024_above_u8 | App01 parameter 0024: above_u8; expected App01 RANGE_ERROR; App02 VALID; sync TIMEOUT; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 162 | App01_slot0025_min | App01 parameter 0025: min; expected App01 VALID; App02 VALID; sync OK; revisions 3/3; ready=1 | NOT_RUN | PC not executed |
| 163 | App01_slot0025_max | App01 parameter 0025: max; expected App01 VALID; App02 VALID; sync OK; revisions 3/3; ready=1 | NOT_RUN | PC not executed |
| 164 | App01_slot0025_above_u8 | App01 parameter 0025: above_u8; expected App01 RANGE_ERROR; App02 VALID; sync TIMEOUT; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 165 | App01_slot0026_min | App01 parameter 0026: min; expected App01 VALID; App02 VALID; sync OK; revisions 3/3; ready=1 | NOT_RUN | PC not executed |
| 166 | App01_slot0026_max | App01 parameter 0026: max; expected App01 VALID; App02 VALID; sync OK; revisions 3/3; ready=1 | NOT_RUN | PC not executed |
| 167 | App01_slot0026_above_u8 | App01 parameter 0026: above_u8; expected App01 RANGE_ERROR; App02 VALID; sync TIMEOUT; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 168 | App01_slot0027_min | App01 parameter 0027: min; expected App01 VALID; App02 VALID; sync OK; revisions 3/3; ready=1 | NOT_RUN | PC not executed |
| 169 | App01_slot0027_max | App01 parameter 0027: max; expected App01 VALID; App02 VALID; sync OK; revisions 3/3; ready=1 | NOT_RUN | PC not executed |
| 170 | App01_slot0027_above_u8 | App01 parameter 0027: above_u8; expected App01 RANGE_ERROR; App02 VALID; sync TIMEOUT; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 171 | App02_slot0000_min | App02 parameter 0000: min; expected App01 VALID; App02 VALID; sync OK; revisions 3/3; ready=1 | NOT_RUN | PC not executed |
| 172 | App02_slot0000_max | App02 parameter 0000: max; expected App01 VALID; App02 VALID; sync OK; revisions 3/3; ready=1 | NOT_RUN | PC not executed |
| 173 | App02_slot0000_above_u8 | App02 parameter 0000: above_u8; expected App01 VALID; App02 RANGE_ERROR; sync WAIT; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 174 | App02_slot0001_min | App02 parameter 0001: min; expected App01 VALID; App02 VALID; sync OK; revisions 3/3; ready=1 | NOT_RUN | PC not executed |
| 175 | App02_slot0001_max | App02 parameter 0001: max; expected App01 VALID; App02 VALID; sync OK; revisions 3/3; ready=1 | NOT_RUN | PC not executed |
| 176 | App02_slot0001_above_u8 | App02 parameter 0001: above_u8; expected App01 VALID; App02 RANGE_ERROR; sync WAIT; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 177 | App02_slot0002_min | App02 parameter 0002: min; expected App01 VALID; App02 VALID; sync OK; revisions 3/3; ready=1 | NOT_RUN | PC not executed |
| 178 | App02_slot0002_max | App02 parameter 0002: max; expected App01 VALID; App02 VALID; sync OK; revisions 3/3; ready=1 | NOT_RUN | PC not executed |
| 179 | App02_slot0002_above_u8 | App02 parameter 0002: above_u8; expected App01 VALID; App02 RANGE_ERROR; sync WAIT; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 180 | App02_slot0003_min | App02 parameter 0003: min; expected App01 VALID; App02 VALID; sync OK; revisions 3/3; ready=1 | NOT_RUN | PC not executed |
| 181 | App02_slot0003_max | App02 parameter 0003: max; expected App01 VALID; App02 VALID; sync OK; revisions 3/3; ready=1 | NOT_RUN | PC not executed |
| 182 | App02_slot0003_above_u8 | App02 parameter 0003: above_u8; expected App01 VALID; App02 RANGE_ERROR; sync WAIT; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 183 | App02_slot0004_min | App02 parameter 0004: min; expected App01 VALID; App02 VALID; sync OK; revisions 3/3; ready=1 | NOT_RUN | PC not executed |
| 184 | App02_slot0004_max | App02 parameter 0004: max; expected App01 VALID; App02 VALID; sync OK; revisions 3/3; ready=1 | NOT_RUN | PC not executed |
| 185 | App02_slot0004_above_u8 | App02 parameter 0004: above_u8; expected App01 VALID; App02 RANGE_ERROR; sync WAIT; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 186 | App02_slot0005_min | App02 parameter 0005: min; expected App01 VALID; App02 VALID; sync OK; revisions 3/3; ready=1 | NOT_RUN | PC not executed |
| 187 | App02_slot0005_max | App02 parameter 0005: max; expected App01 VALID; App02 VALID; sync OK; revisions 3/3; ready=1 | NOT_RUN | PC not executed |
| 188 | App02_slot0005_above_u8 | App02 parameter 0005: above_u8; expected App01 VALID; App02 RANGE_ERROR; sync WAIT; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 189 | App02_slot0006_min | App02 parameter 0006: min; expected App01 VALID; App02 VALID; sync OK; revisions 3/3; ready=1 | NOT_RUN | PC not executed |
| 190 | App02_slot0006_max | App02 parameter 0006: max; expected App01 VALID; App02 VALID; sync OK; revisions 3/3; ready=1 | NOT_RUN | PC not executed |
| 191 | App02_slot0006_above_u8 | App02 parameter 0006: above_u8; expected App01 VALID; App02 RANGE_ERROR; sync WAIT; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 192 | App02_slot0007_min | App02 parameter 0007: min; expected App01 VALID; App02 VALID; sync OK; revisions 3/3; ready=1 | NOT_RUN | PC not executed |
| 193 | App02_slot0007_max | App02 parameter 0007: max; expected App01 VALID; App02 VALID; sync OK; revisions 3/3; ready=1 | NOT_RUN | PC not executed |
| 194 | App02_slot0007_above_u8 | App02 parameter 0007: above_u8; expected App01 VALID; App02 RANGE_ERROR; sync WAIT; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 195 | App02_slot0008_min | App02 parameter 0008: min; expected App01 VALID; App02 VALID; sync OK; revisions 3/3; ready=1 | NOT_RUN | PC not executed |
| 196 | App02_slot0008_max | App02 parameter 0008: max; expected App01 VALID; App02 VALID; sync OK; revisions 3/3; ready=1 | NOT_RUN | PC not executed |
| 197 | App02_slot0008_above_u8 | App02 parameter 0008: above_u8; expected App01 VALID; App02 RANGE_ERROR; sync WAIT; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 198 | App02_slot0009_min | App02 parameter 0009: min; expected App01 VALID; App02 VALID; sync OK; revisions 3/3; ready=1 | NOT_RUN | PC not executed |
| 199 | App02_slot0009_max | App02 parameter 0009: max; expected App01 VALID; App02 VALID; sync OK; revisions 3/3; ready=1 | NOT_RUN | PC not executed |
| 200 | App02_slot0009_above_u8 | App02 parameter 0009: above_u8; expected App01 VALID; App02 RANGE_ERROR; sync WAIT; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 201 | App02_slot0010_min | App02 parameter 0010: min; expected App01 VALID; App02 VALID; sync OK; revisions 3/3; ready=1 | NOT_RUN | PC not executed |
| 202 | App02_slot0010_max | App02 parameter 0010: max; expected App01 VALID; App02 VALID; sync OK; revisions 3/3; ready=1 | NOT_RUN | PC not executed |
| 203 | App02_slot0010_above_u8 | App02 parameter 0010: above_u8; expected App01 VALID; App02 RANGE_ERROR; sync WAIT; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 204 | App02_slot0011_min | App02 parameter 0011: min; expected App01 VALID; App02 VALID; sync OK; revisions 3/3; ready=1 | NOT_RUN | PC not executed |
| 205 | App02_slot0011_max | App02 parameter 0011: max; expected App01 VALID; App02 VALID; sync OK; revisions 3/3; ready=1 | NOT_RUN | PC not executed |
| 206 | App02_slot0011_above_u8 | App02 parameter 0011: above_u8; expected App01 VALID; App02 RANGE_ERROR; sync WAIT; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 207 | App02_slot0012_min | App02 parameter 0012: min; expected App01 VALID; App02 VALID; sync OK; revisions 3/3; ready=1 | NOT_RUN | PC not executed |
| 208 | App02_slot0012_max | App02 parameter 0012: max; expected App01 VALID; App02 VALID; sync OK; revisions 3/3; ready=1 | NOT_RUN | PC not executed |
| 209 | App02_slot0012_above_u8 | App02 parameter 0012: above_u8; expected App01 VALID; App02 RANGE_ERROR; sync WAIT; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 210 | revision_mismatch_reverse | Two locally valid datasets, differing revisions: revision_mismatch_reverse; expected App01 VALID; App02 VALID; sync VERSION; revisions 4/3; ready=0 | NOT_RUN | PC not executed |
| 211 | App01_pair_byte00 | CRC-correct single SHA256 identity byte changed: App01_pair_byte00; expected App01 VALID; App02 VALID; sync VERSION; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 212 | App01_pair_byte01 | CRC-correct single SHA256 identity byte changed: App01_pair_byte01; expected App01 VALID; App02 VALID; sync VERSION; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 213 | App01_pair_byte02 | CRC-correct single SHA256 identity byte changed: App01_pair_byte02; expected App01 VALID; App02 VALID; sync VERSION; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 214 | App01_pair_byte03 | CRC-correct single SHA256 identity byte changed: App01_pair_byte03; expected App01 VALID; App02 VALID; sync VERSION; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 215 | App01_pair_byte04 | CRC-correct single SHA256 identity byte changed: App01_pair_byte04; expected App01 VALID; App02 VALID; sync VERSION; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 216 | App01_pair_byte05 | CRC-correct single SHA256 identity byte changed: App01_pair_byte05; expected App01 VALID; App02 VALID; sync VERSION; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 217 | App01_pair_byte06 | CRC-correct single SHA256 identity byte changed: App01_pair_byte06; expected App01 VALID; App02 VALID; sync VERSION; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 218 | App01_pair_byte07 | CRC-correct single SHA256 identity byte changed: App01_pair_byte07; expected App01 VALID; App02 VALID; sync VERSION; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 219 | App01_pair_byte08 | CRC-correct single SHA256 identity byte changed: App01_pair_byte08; expected App01 VALID; App02 VALID; sync VERSION; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 220 | App01_pair_byte09 | CRC-correct single SHA256 identity byte changed: App01_pair_byte09; expected App01 VALID; App02 VALID; sync VERSION; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 221 | App01_pair_byte10 | CRC-correct single SHA256 identity byte changed: App01_pair_byte10; expected App01 VALID; App02 VALID; sync VERSION; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 222 | App01_pair_byte11 | CRC-correct single SHA256 identity byte changed: App01_pair_byte11; expected App01 VALID; App02 VALID; sync VERSION; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 223 | App01_pair_byte12 | CRC-correct single SHA256 identity byte changed: App01_pair_byte12; expected App01 VALID; App02 VALID; sync VERSION; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 224 | App01_pair_byte13 | CRC-correct single SHA256 identity byte changed: App01_pair_byte13; expected App01 VALID; App02 VALID; sync VERSION; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 225 | App01_pair_byte14 | CRC-correct single SHA256 identity byte changed: App01_pair_byte14; expected App01 VALID; App02 VALID; sync VERSION; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 226 | App01_pair_byte15 | CRC-correct single SHA256 identity byte changed: App01_pair_byte15; expected App01 VALID; App02 VALID; sync VERSION; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 227 | App01_pair_byte16 | CRC-correct single SHA256 identity byte changed: App01_pair_byte16; expected App01 VALID; App02 VALID; sync VERSION; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 228 | App01_pair_byte17 | CRC-correct single SHA256 identity byte changed: App01_pair_byte17; expected App01 VALID; App02 VALID; sync VERSION; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 229 | App01_pair_byte18 | CRC-correct single SHA256 identity byte changed: App01_pair_byte18; expected App01 VALID; App02 VALID; sync VERSION; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 230 | App01_pair_byte19 | CRC-correct single SHA256 identity byte changed: App01_pair_byte19; expected App01 VALID; App02 VALID; sync VERSION; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 231 | App01_pair_byte20 | CRC-correct single SHA256 identity byte changed: App01_pair_byte20; expected App01 VALID; App02 VALID; sync VERSION; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 232 | App01_pair_byte21 | CRC-correct single SHA256 identity byte changed: App01_pair_byte21; expected App01 VALID; App02 VALID; sync VERSION; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 233 | App01_pair_byte22 | CRC-correct single SHA256 identity byte changed: App01_pair_byte22; expected App01 VALID; App02 VALID; sync VERSION; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 234 | App01_pair_byte23 | CRC-correct single SHA256 identity byte changed: App01_pair_byte23; expected App01 VALID; App02 VALID; sync VERSION; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 235 | App01_pair_byte24 | CRC-correct single SHA256 identity byte changed: App01_pair_byte24; expected App01 VALID; App02 VALID; sync VERSION; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 236 | App01_pair_byte25 | CRC-correct single SHA256 identity byte changed: App01_pair_byte25; expected App01 VALID; App02 VALID; sync VERSION; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 237 | App01_pair_byte26 | CRC-correct single SHA256 identity byte changed: App01_pair_byte26; expected App01 VALID; App02 VALID; sync VERSION; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 238 | App01_pair_byte27 | CRC-correct single SHA256 identity byte changed: App01_pair_byte27; expected App01 VALID; App02 VALID; sync VERSION; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 239 | App01_pair_byte28 | CRC-correct single SHA256 identity byte changed: App01_pair_byte28; expected App01 VALID; App02 VALID; sync VERSION; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 240 | App01_pair_byte29 | CRC-correct single SHA256 identity byte changed: App01_pair_byte29; expected App01 VALID; App02 VALID; sync VERSION; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 241 | App01_pair_byte30 | CRC-correct single SHA256 identity byte changed: App01_pair_byte30; expected App01 VALID; App02 VALID; sync VERSION; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 242 | App01_pair_byte31 | CRC-correct single SHA256 identity byte changed: App01_pair_byte31; expected App01 VALID; App02 VALID; sync VERSION; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 243 | App02_pair_byte00 | CRC-correct single SHA256 identity byte changed: App02_pair_byte00; expected App01 VALID; App02 VALID; sync VERSION; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 244 | App02_pair_byte01 | CRC-correct single SHA256 identity byte changed: App02_pair_byte01; expected App01 VALID; App02 VALID; sync VERSION; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 245 | App02_pair_byte02 | CRC-correct single SHA256 identity byte changed: App02_pair_byte02; expected App01 VALID; App02 VALID; sync VERSION; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 246 | App02_pair_byte03 | CRC-correct single SHA256 identity byte changed: App02_pair_byte03; expected App01 VALID; App02 VALID; sync VERSION; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 247 | App02_pair_byte04 | CRC-correct single SHA256 identity byte changed: App02_pair_byte04; expected App01 VALID; App02 VALID; sync VERSION; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 248 | App02_pair_byte05 | CRC-correct single SHA256 identity byte changed: App02_pair_byte05; expected App01 VALID; App02 VALID; sync VERSION; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 249 | App02_pair_byte06 | CRC-correct single SHA256 identity byte changed: App02_pair_byte06; expected App01 VALID; App02 VALID; sync VERSION; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 250 | App02_pair_byte07 | CRC-correct single SHA256 identity byte changed: App02_pair_byte07; expected App01 VALID; App02 VALID; sync VERSION; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 251 | App02_pair_byte08 | CRC-correct single SHA256 identity byte changed: App02_pair_byte08; expected App01 VALID; App02 VALID; sync VERSION; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 252 | App02_pair_byte09 | CRC-correct single SHA256 identity byte changed: App02_pair_byte09; expected App01 VALID; App02 VALID; sync VERSION; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 253 | App02_pair_byte10 | CRC-correct single SHA256 identity byte changed: App02_pair_byte10; expected App01 VALID; App02 VALID; sync VERSION; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 254 | App02_pair_byte11 | CRC-correct single SHA256 identity byte changed: App02_pair_byte11; expected App01 VALID; App02 VALID; sync VERSION; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 255 | App02_pair_byte12 | CRC-correct single SHA256 identity byte changed: App02_pair_byte12; expected App01 VALID; App02 VALID; sync VERSION; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 256 | App02_pair_byte13 | CRC-correct single SHA256 identity byte changed: App02_pair_byte13; expected App01 VALID; App02 VALID; sync VERSION; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 257 | App02_pair_byte14 | CRC-correct single SHA256 identity byte changed: App02_pair_byte14; expected App01 VALID; App02 VALID; sync VERSION; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 258 | App02_pair_byte15 | CRC-correct single SHA256 identity byte changed: App02_pair_byte15; expected App01 VALID; App02 VALID; sync VERSION; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 259 | App02_pair_byte16 | CRC-correct single SHA256 identity byte changed: App02_pair_byte16; expected App01 VALID; App02 VALID; sync VERSION; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 260 | App02_pair_byte17 | CRC-correct single SHA256 identity byte changed: App02_pair_byte17; expected App01 VALID; App02 VALID; sync VERSION; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 261 | App02_pair_byte18 | CRC-correct single SHA256 identity byte changed: App02_pair_byte18; expected App01 VALID; App02 VALID; sync VERSION; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 262 | App02_pair_byte19 | CRC-correct single SHA256 identity byte changed: App02_pair_byte19; expected App01 VALID; App02 VALID; sync VERSION; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 263 | App02_pair_byte20 | CRC-correct single SHA256 identity byte changed: App02_pair_byte20; expected App01 VALID; App02 VALID; sync VERSION; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 264 | App02_pair_byte21 | CRC-correct single SHA256 identity byte changed: App02_pair_byte21; expected App01 VALID; App02 VALID; sync VERSION; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 265 | App02_pair_byte22 | CRC-correct single SHA256 identity byte changed: App02_pair_byte22; expected App01 VALID; App02 VALID; sync VERSION; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 266 | App02_pair_byte23 | CRC-correct single SHA256 identity byte changed: App02_pair_byte23; expected App01 VALID; App02 VALID; sync VERSION; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 267 | App02_pair_byte24 | CRC-correct single SHA256 identity byte changed: App02_pair_byte24; expected App01 VALID; App02 VALID; sync VERSION; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 268 | App02_pair_byte25 | CRC-correct single SHA256 identity byte changed: App02_pair_byte25; expected App01 VALID; App02 VALID; sync VERSION; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 269 | App02_pair_byte26 | CRC-correct single SHA256 identity byte changed: App02_pair_byte26; expected App01 VALID; App02 VALID; sync VERSION; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 270 | App02_pair_byte27 | CRC-correct single SHA256 identity byte changed: App02_pair_byte27; expected App01 VALID; App02 VALID; sync VERSION; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 271 | App02_pair_byte28 | CRC-correct single SHA256 identity byte changed: App02_pair_byte28; expected App01 VALID; App02 VALID; sync VERSION; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 272 | App02_pair_byte29 | CRC-correct single SHA256 identity byte changed: App02_pair_byte29; expected App01 VALID; App02 VALID; sync VERSION; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 273 | App02_pair_byte30 | CRC-correct single SHA256 identity byte changed: App02_pair_byte30; expected App01 VALID; App02 VALID; sync VERSION; revisions 3/3; ready=0 | NOT_RUN | PC not executed |
| 274 | revision_boundary_1 | Both valid datasets at revision 1; expected App01 VALID; App02 VALID; sync OK; revisions 1/1; ready=1 | NOT_RUN | PC not executed |
| 275 | revision_boundary_4294967295 | Both valid datasets at revision 4294967295; expected App01 VALID; App02 VALID; sync OK; revisions 4294967295/4294967295; ready=1 | NOT_RUN | PC not executed |

## Tous les tests CUnit observés

| Phase | Test | Verdict |
|---|---|---|

## Tests Python

Le journal python_tests.log contient tous les noms des tests, sous-tests en échec éventuels et le bilan unittest. Aucun total n'est inventé si la commande n'a pas terminé.

```text
COMMAND: C:\Python313\python.exe -u -m unittest discover -s Dataset -p test_*.py -v
test_changed_bounds_require_review (verification.test_calibration_workbook.CalibrationWorkbookTest.test_changed_bounds_require_review) ... ok
test_enriched_roundtrip (verification.test_calibration_workbook.CalibrationWorkbookTest.test_enriched_roundtrip) ... ok
test_new_and_removed_reported (verification.test_calibration_workbook.CalibrationWorkbookTest.test_new_and_removed_reported) ... ok
test_uuid_rename_preserves_value (verification.test_calibration_workbook.CalibrationWorkbookTest.test_uuid_rename_preserves_value) ... ok
test_error_burst_closes_port (verification.test_can_evidence.CanSafetyTest.test_error_burst_closes_port) ... ok
test_preflight_reads_boot_and_application (verification.test_can_evidence.DidEvidenceTest.test_preflight_reads_boot_and_application) ... F180 BRBL baseline: 67 D3 E7 83 00 00 00 05 00 00 00 04 00 00 00 00
ok
test_generated_readback_and_shared_report (verification.test_dataset_pc_scenarios.DatasetPCScenarioTest.test_generated_readback_and_shared_report) ... ok
test_matrix_and_crc_injection (verification.test_dataset_pc_scenarios.DatasetPCScenarioTest.test_matrix_and_crc_injection) ... ok
test_strict_reports (verification.test_dataset_pc_scenarios.DatasetPCScenarioTest.test_strict_reports) ... ok
test_verdict_requires_readback_and_gate (verification.test_dataset_pc_scenarios.DatasetPCScenarioTest.test_verdict_requires_readback_and_gate) ... ok
test_changed_identity (verification.test_dataset_workbook.WorkbookTest.test_changed_identity) ... ok
test_changed_payload (verification.test_dataset_workbook.WorkbookTest.test_changed_payload) ... ok
test_formula (verification.test_dataset_workbook.WorkbookTest.test_formula) ... ok
test_incomplete_export (verification.test_dataset_workbook.WorkbookTest.test_incomplete_export) ... ok
test_invalid_labels (verification.test_dataset_workbook.WorkbookTest.test_invalid_labels) ... ok
test_round_trip (verification.test_dataset_workbook.WorkbookTest.test_round_trip) ... C:\Users\RE3G959\AppData\Local\Temp\tmp08ebzfzc\DST.hex: 32768 programmed bytes; SHA256=d80649ff2d169b3d8c852fa3e7c426f0588d959ddde8e7051b711cf97e49d5b2
ok
test_wrong_address (verification.test_dataset_workbook.WorkbookTest.test_wrong_address) ... ok
test_arquus_number_has_distinct_ordered_byte_slots (verification.test_generate_dataset.CandidateTest.test_arquus_number_has_distinct_ordered_byte_slots) ... ok
test_bad_range (verification.test_generate_dataset.CandidateTest.test_bad_range) ... ok
test_compatibility_id_and_legacy_migration (verification.test_generate_dataset.CandidateTest.test_compatibility_id_and_legacy_migration) ... ok
test_dbmx (verification.test_generate_dataset.CandidateTest.test_dbmx) ... ok
test_local_schema_changes (verification.test_generate_dataset.CandidateTest.test_local_schema_changes) ... ok
test_native_hw_build_uses_shared_mapping (verification.test_generate_dataset.CandidateTest.test_native_hw_build_uses_shared_mapping) ... ok
test_native_mapping_matches_pdt (verification.test_generate_dataset.CandidateTest.test_native_mapping_matches_pdt) ... ok
test_owner_mapping (verification.test_generate_dataset.CandidateTest.test_owner_mapping) ... ok
test_stale_schema (verification.test_generate_dataset.CandidateTest.test_stale_schema) ... ok
test_value_change_does_not_change_code (verification.test_generate_dataset.CandidateTest.test_value_change_does_not_change_code) ... ok
test_wire (verification.test_generate_dataset.CandidateTest.test_wire) ... ok
test_workbook (verification.test_generate_dataset.CandidateTest.test_workbook) ... ok
test_reject_application (verification.test_inspect_native_fds.NativeFdsInspectionTest.test_reject_application) ... C:\Users\RE3G959\AppData\Local\Temp\tmpf_a7w80l\msw.hex: 1 programmed bytes; SHA256=788f5994eddd1dcf7f98e7ccc1b22e6091da13c05c098f1e7f5db7284f9bc619
ok
test_reject_prototype (verification.test_inspect_native_fds.NativeFdsInspectionTest.test_reject_prototype) ... C:\Users\RE3G959\AppData\Local\Temp\tmpmlrhryny\prototype.hex: 4 programmed bytes; SHA256=c6d879229ece190eb5e1bfa8324795afe72b5156f59bb7b740cac4d9671b5a4f
ok
test_sparse_native_candidate (verification.test_inspect_native_fds.NativeFdsInspectionTest.test_sparse_native_candidate) ... C:\Users\RE3G959\AppData\Local\Temp\tmpxnv1c5c3\native.hex: 3 programmed bytes; SHA256=5b0cc2f499a52b46d2d16ca8cf3494e1bd193a1da4bfde84564cfef95415ae0e
ok
test_apdb_crc_and_exclusion (verification.test_package_dataset.PackagingTests.test_apdb_crc_and_exclusion) ... ok
test_apdb_fds_range_rejected (verification.test_package_dataset.PackagingTests.test_apdb_fds_range_rejected) ... ok
test_apdb_hash_rejected (verification.test_package_dataset.PackagingTests.test_apdb_hash_rejected) ... ok
test_apdb_incomplete_header_rejected (verification.test_package_dataset.PackagingTests.test_apdb_incomplete_header_rejected) ... ok
test_apdb_missing_descriptor_rejected (verification.test_package_dataset.PackagingTests.test_apdb_missing_descriptor_rejected) ... ok
test_apdb_uncovered_code_rejected (verification.test_package_dataset.PackagingTests.test_apdb_uncovered_code_rejected) ... ok
test_apdb_wrong_code_crc (verification.test_package_dataset.PackagingTests.test_apdb_wrong_code_crc) ... ok
test_checksum_rejected (verification.test_package_dataset.PackagingTests.test_checksum_rejected) ... ok
test_dst_empty_rejected (verification.test_package_dataset.PackagingTests.test_dst_empty_rejected) ... ok
test_dst_entry_rejected (verification.test_package_dataset.PackagingTests.test_dst_entry_rejected) ... ok
test_dst_hole_rejected (verification.test_package_dataset.PackagingTests.test_dst_hole_rejected) ... ok
test_dst_missing_sector (verification.test_package_dataset.PackagingTests.test_dst_missing_sector) ... ok
test_dst_short_requires_opt_in (verification.test_package_dataset.PackagingTests.test_dst_short_requires_opt_in) ... ok
test_dst_swapped_sectors (verification.test_package_dataset.PackagingTests.test_dst_swapped_sectors) ... ok
test_dst_two_sectors_roundtrip (verification.test_package_dataset.PackagingTests.test_dst_two_sectors_roundtrip) ... C:\Users\RE3G959\AppData\Local\Temp\tmp6kp6bhpl\DST.hex: 32768 programmed bytes; SHA256=5b1cbf57229506d4c17a41a468e2aad4bf6ed2efb275cd61893baf40a760ede6
ok
test_duplicate_rejected (verification.test_package_dataset.PackagingTests.test_duplicate_rejected) ... ok
test_linear_boundary_roundtrip (verification.test_package_dataset.PackagingTests.test_linear_boundary_roundtrip) ... ok
test_missing_eof_rejected (verification.test_package_dataset.PackagingTests.test_missing_eof_rejected) ... ok
test_msw_bootloader_rejected (verification.test_package_dataset.PackagingTests.test_msw_bootloader_rejected) ... ok
test_msw_fds_rejected_unless_explicit (verification.test_package_dataset.PackagingTests.test_msw_fds_rejected_unless_explicit) ... ok
test_msw_identity_and_start (verification.test_package_dataset.PackagingTests.test_msw_identity_and_start) ... ok
test_msw_missing_apdb (verification.test_package_dataset.PackagingTests.test_msw_missing_apdb) ... ok
test_msw_missing_taskcfg (verification.test_package_dataset.PackagingTests.test_msw_missing_taskcfg) ... ok
test_actual_pair_and_changed_payload (verification.test_prepare_dataset_cunit.DatasetFixtureTest.test_actual_pair_and_changed_payload) ... C:\Users\RE3G959\AppData\Local\Temp\tmpeu87k6em\test.hex: 32768 programmed bytes; SHA256=63f966f319f9625cdcb7ee49a1911e259a3a908809e5221e7d324c2697a0973f
C:\Users\RE3G959\AppData\Local\Temp\tmpeu87k6em\test.hex: 32768 programmed bytes; SHA256=7a3e28b08edf2146378ac156dc51184d286bfabe67ec9cbfd5c6f75b77836991
ok
test_active_masks (verification.test_qualify_dataset.QualificationTest.test_active_masks) ... ok
test_all_physical_gates_remain_visible (verification.test_qualify_dataset.QualificationTest.test_all_physical_gates_remain_visible) ... ok
test_combined_compat_id_description (verification.test_qualify_dataset.QualificationTest.test_combined_compat_id_description) ... ok
test_error_frame_rejected (verification.test_qualify_dataset.QualificationTest.test_error_frame_rejected) ... ok
test_incomplete_or_wrong_source_dm1_rejected (verification.test_qualify_dataset.QualificationTest.test_incomplete_or_wrong_source_dm1_rejected) ... ok
test_raw_can_reassembly (verification.test_qualify_dataset.QualificationTest.test_raw_can_reassembly) ... ok
test_wrong_uds_sequence_rejected (verification.test_qualify_dataset.QualificationTest.test_wrong_uds_sequence_rejected) ... ok
test_diagnostic_fields_required (verification.test_shared_parameters.SharedParametersTest.test_diagnostic_fields_required) ... ok
test_diagnostic_incompatible_ranges_rejected (verification.test_shared_parameters.SharedParametersTest.test_diagnostic_incompatible_ranges_rejected) ... ok
test_diagnostic_native_and_logical_ranges (verification.test_shared_parameters.SharedParametersTest.test_diagnostic_native_and_logical_ranges) ... ok
test_diagnostic_nonzero_or_missing_reset_rejected (verification.test_shared_parameters.SharedParametersTest.test_diagnostic_nonzero_or_missing_reset_rejected) ... ok
test_generated_direction_and_manual_mode (verification.test_shared_parameters.SharedParametersTest.test_generated_direction_and_manual_mode) ... ok
test_return_owner_and_reader (verification.test_shared_parameters.SharedParametersTest.test_return_owner_and_reader) ... ok
test_single_source (verification.test_shared_parameters.SharedParametersTest.test_single_source) ... ok
test_wrong_owner_rejected (verification.test_shared_parameters.SharedParametersTest.test_wrong_owner_rejected) ... ok
test_wrong_read_only_application (verification.test_shared_parameters.SharedParametersTest.test_wrong_read_only_application) ... ok
test_address_forms (verification.test_trace32_address.Trace32AddressTest.test_address_forms) ... ok
test_invalid_address (verification.test_trace32_address.Trace32AddressTest.test_invalid_address) ... ok
test_base_symbol (verification.test_trace32_dataset.Trace32PreparationTest.test_base_symbol) ... ok
test_expected_checks (verification.test_trace32_dataset.Trace32PreparationTest.test_expected_checks) ... ok
test_explicit_noncached_access (verification.test_trace32_flash.Trace32FlashTest.test_explicit_noncached_access) ... Preparing native FLASH algorithm with DUALPORT=0
FLASH sector C:0xA01FC000: type='TARGET', size=16384
FLASH sector C:0xA04FC000: type='TARGET', size=16384
FDS0: stage C:0xA01FC000--0xA01FFFFF
FDS0: mode='REPROGRAM', sector state='reprog'
FDS0: commit
FDS1: stage C:0xA04FC000--0xA04FFFFF
FDS1: mode='REPROGRAM', sector state='reprog'
FDS1: commit
Both FDS sectors programmed and individually verified.
ok
test_inactive_mode_prevents_data_load (verification.test_trace32_flash.Trace32FlashTest.test_inactive_mode_prevents_data_load) ... Preparing native FLASH algorithm with DUALPORT=0
FLASH sector C:0xA01FC000: type='TARGET', size=16384
FLASH sector C:0xA04FC000: type='TARGET', size=16384
FDS0: stage C:0xA01FC000--0xA01FFFFF
FDS0: mode='OFF', sector state='reprog'
Pending FLASH staging cancelled.
ok
test_runs_sparse (verification.test_trace32_runner.Trace32RunnerTest.test_runs_sparse) ... ok
test_short_read_rejected (verification.test_trace32_runner.Trace32RunnerTest.test_short_read_rejected) ... ok
test_existing_tcp_session_uses_integer_port (verification.test_trace32_startup.Trace32StartupTest.test_existing_tcp_session_uses_integer_port) ... TRACE32 RCL TCP 20000 available
TRACE32 build: <Mock name='mock.connect().fnc()' id='2010041266736'>
ok
test_missing_native_script_stops_before_commands (verification.test_trace32_startup.Trace32StartupTest.test_missing_native_script_stops_before_commands) ... ok
test_native_cmm_uses_supported_signature (verification.test_trace32_startup.Trace32StartupTest.test_native_cmm_uses_supported_signature) ... Initializing isolated TTC2038 bench (target reset, no FLASH writes)
MATCH target initialized; no FLASH programming.
ok

----------------------------------------------------------------------
Ran 83 tests in 11.578s

OK
```
