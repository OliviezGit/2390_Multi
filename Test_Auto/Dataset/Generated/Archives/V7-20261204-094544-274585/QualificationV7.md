# BMS_MultiC — Rapport de cloture

**BENCH_ONLY — COMPLETE_WITH_RESERVATIONS**

Date: 2026-12-04T09:45:44.274873+01:00

Verdict Safety: NON QUALIFIE.

## Etapes

| Etape | Verdict |
|---|---|
| python | PASS |
| cunit | PASS |
| prepare_matrix | PASS |
| standard_matrix | PASS |
| archive_matrix | PASS |
| complementary | PASS |
| sync | REVIEW |
| TRACE32 preflight | PASS |

## Interruptions UDS

| Essai | Fonctionnel | Recuperation | Restauration |
|---|---|---|---|
| DST_10 | PASS | PASS | PASS |
| DST_50 | PASS | PASS | PASS |
| DST_90 | PASS | PASS | PASS |
| DST_before_validation | PASS | PASS | PASS |
| DST_erase_request | REVIEW | PASS | PASS |
| DST_fdr | PASS | PASS | PASS |
| MSW_10 | PASS | PASS | PASS |
| MSW_50 | PASS | PASS | PASS |
| MSW_90 | PASS | PASS | PASS |
| MSW_before_validation | REVIEW | PASS | PASS |
| MSW_erase_request | REVIEW | PASS | PASS |
| MSW_fdr | PASS | PASS | PASS |

## Matrice standard

| Cas | Verdict |
|---|---|
| App01_blank | PASS |
| App01_compat_id | PASS |
| App01_crc | PASS |
| App01_missing | BLOCKED |
| App01_range | PASS |
| App01_schema | PASS |
| App01_short | PC_ONLY |
| App02_blank | PASS |
| App02_compat_id | PASS |
| App02_crc | PASS |
| App02_missing | BLOCKED |
| App02_range | PASS |
| App02_schema | PASS |
| App02_short | PC_ONLY |
| active_dtc | BLOCKED |
| brbl_invalid | PC_ONLY |
| brbl_uds_not_ready | PC_ONLY |
| cyclic_business_execution | BLOCKED |
| dst_only_preservation | HW_COMPLEMENTARY |
| independent_core_reset | BLOCKED |
| interrupted_flash | HW_COMPLEMENTARY |
| msw_only_preservation | HW_COMPLEMENTARY |
| nominal_excel | PASS |
| nominal_nondefault | PASS |
| pair_mismatch_same_revision | PASS |
| rejected_import_no_write | BLOCKED |
| revision_mismatch | PASS |
| run_sync_request_error | PC_ONLY |
| stale_sync_and_counter_wrap | BLOCKED |
| sync_request_error | PC_ONLY |
| uds_f182_and_dm1 | BLOCKED |
| warm_restart | HW_COMPLEMENTARY |

## complementary

| Cas | Verdict | Fonctionnel | Detail |
|---|---|---|---|
| battery_cut_restart | PASS | - | Autonomous +BAT restart; live RAM/FLASH/CAN without target reset |
| blank_FDS0 | PASS | - | Native zero-programmed FDS; autonomous CAN/UDS |
| blank_FDS0_FDS1 | PASS | - | Native zero-programmed FDS; autonomous CAN/UDS |
| blank_FDS1 | PASS | - | Native zero-programmed FDS; autonomous CAN/UDS |
| dst_only_preservation | PASS | - | DST changed; MSW addressed bytes preserved |
| fast_kl15_restart | PASS | - | Observed MATCH phases and CAN |
| interrupted_DST_between_sectors | PASS | - | Between complete FDS commits |
| kl15_shutdown_restart | PASS | - | Observed MATCH phases and CAN |
| msw_only_preservation | PASS | - | Same MSW reprogrammed; both FDS preserved |
| restart_App01_crc | PASS | - | Observed MATCH phases and CAN |
| restart_App02_crc | PASS | - | Observed MATCH phases and CAN |
| vehicle_mode_restart | PASS | - | RUN maintained; CAN0 cyclic timing and Dataset nominal |
| warm_reset_App01_crc | PASS | - | 51 03, redemarrage coordonne App01 et App02 et nouveau DM1 observes |
| warm_reset_App02_crc | PASS | - | 51 03, redemarrage coordonne App01 et App02 et nouveau DM1 observes |
| warm_reset_nominal | PASS | - | 51 03, redemarrage coordonne App01 et App02 et nouveau DM1 observes |

## sync

| Cas | Verdict | Fonctionnel | Detail |
|---|---|---|---|
| sync_loss_after_ack | REVIEW | PASS | RAM publication injection after ACK, both directions; actual sync outage not proven |

## nvm

| Cas | Verdict | Fonctionnel | Detail |
|---|---|---|---|
| uds_nvm_persistence | PASS | - | Native UDS writes, live warm/cold readback and nominal restoration |

## Sept points de qualification natifs

| Point | Verdict | Detail |
|---|---|---|
| 1 | PASS |  |
| 2 | REVIEW | Protocol cuts and recovery; no independent physical FLASH BUSY/VTref measurement |
| 3 | REVIEW | Protocol cuts and recovery; no independent physical FLASH BUSY/VTref measurement |
| 4 | REVIEW | Owner publication RAM injection, not physical MATCH transport interruption |
| 5 | BLOCKED | No qualified continuous physical reset trace |
| 6 | PASS |  |
| 7 | REVIEW | Safety approval required; see ECC_Qualification.md |

## ECC V7

FRESH_V7

- New erased/lifecycle/FD10 reports; historical ECC verdicts not reused.

## Reserves

- Activite FLASH BUSY et tension physique pendant les coupures non mesurees.
- Nombre exhaustif de resets internes non mesure.
- Reset independant des CPU non qualifie via MATCH.
- Injection RAM != interruption physique de la synchronisation MATCH.
- ECC: resultat fonctionnel uniquement; FD10 protege au niveau teste.
- FTTI, sorties physiques et approbation Safety restent hors de ce verdict.
- TRACE32 Down/TriState commanded; physical probe separation not independently verified.
- Native active-write cut timing is separate characterization; no physical BUSY claim.

## Anomalies ou blocages

- Aucun blocage de l'orchestrateur.

## Inventaire des preuves (SHA256)

| Preuve | SHA256 | Chemin local |
|---|---|---|
| qualification | 71460a769e64af4ca1060a14be5f39e356981e183b867678fbe706cf8b1c128f | C:\Match\Projects\BMS_MultiC\Test_Auto\Dataset\Generated\Results\QualificationFinal-20261204-110714-314332.json |
| readback | cf87eb82eeb008606fa5e6f2c91c638231fc81c8fe80629ca90099025c419267 | C:\Match\Projects\BMS_MultiC\Test_Auto\Dataset\Generated\Results\RecoveryReadback-20261204-094827-413213.json |
| recovery | 110364aaa1f712de280a31c57fa6d6a7ddf27cee5cc7749b4fd3bc2c388958c6 | C:\Match\Projects\BMS_MultiC\Test_Auto\Dataset\Generated\Results\RecoveryUDS-20261204-094816-630466.json |
| python:log | f5cd6021aa4c3ad644334fce51a5a132938addf149a48f6008b3c77e04321d74 | C:\Match\Projects\BMS_MultiC\Test_Auto\Dataset\Generated\Results\Qualification-python-20261204-094846-474594.txt |
| cunit:log | 343efb5c51cd383564a3f0521c219208a13a3231a1920c6e735939947eefd621 | C:\Match\Projects\BMS_MultiC\Test_Auto\Dataset\Generated\Results\Qualification-cunit-20261204-094848-703466.txt |
| prepare_matrix:log | ce2d75c5b0661af35f30630946d6a6390050eb74d196fd194b9cb6ca29fffa24 | C:\Match\Projects\BMS_MultiC\Test_Auto\Dataset\Generated\Results\Qualification-prepare_matrix-20261204-103641-560286.txt |
| standard_matrix:log | 7a43252d9a07994850f2a6ae8983bd7180d391fae9e53b17f6b9b6210a158a0e | C:\Match\Projects\BMS_MultiC\Test_Auto\Dataset\Generated\Results\Qualification-standard_matrix-20261204-103649-057659.txt |
| archive_matrix:log | 4a3fe4daa939c11c15bcc2ae3c22d7726bdd5f2c1369fef40f48a082f283516f | C:\Match\Projects\BMS_MultiC\Test_Auto\Dataset\Generated\Results\Qualification-archive_matrix-20261204-104322-083169.txt |
| archive_matrix:artifact | 0da2aa168681ed09d3f2c01e93b5b20849c72f8ce52ae059082a91f04b477161 | C:\Match\Projects\BMS_MultiC\Test_Auto\Dataset\Generated\Archives\Campaign_Final-20261204-103641-560197.zip |
| complementary:log | 332f48dd77097ec298eec147ca378c4589f936be62ab980d6906b6ec04ed5097 | C:\Match\Projects\BMS_MultiC\Test_Auto\Dataset\Generated\Results\Qualification-complementary-20261204-104328-529804.txt |
| complementary:report | 264cb823f479c5304785f8735d4cf47af8326bc5c2dbd5ae3ae6a4028031a889 | C:\Match\Projects\BMS_MultiC\Test_Auto\Dataset\Generated\Results\HW-20261204-104328-938234.json |
| sync:log | eac1d657dcd63c2e6508b38c4181937947d07c5d633993ad69b0c03b0ef78995 | C:\Match\Projects\BMS_MultiC\Test_Auto\Dataset\Generated\Results\Qualification-sync-20261204-110714-973347.txt |
| sync:report | ab830d67d1b0cbef55319009ce7ef740836eaeabd4e14df9ad33dbed50e8ec98 | C:\Match\Projects\BMS_MultiC\Test_Auto\Dataset\Generated\Results\HW-20261204-110715-376240.json |
| uds_load_sweep | 365b24c4e0ed4be33e2dbaff7bb4497bbd6df82fbdc0735585f4a0f42585a1c4 | C:\Match\Projects\BMS_MultiC\Test_Auto\Dataset\Generated\Archives\V7-20261204-094544-274585\UDS-LOAD-V7.json |

## V7 - fresh ECC
- erased_FDS0: PASS
- erased_FDS0_FDS1: PASS
- erased_FDS1: PASS
- ecc_degraded_FDS0: PASS
- ecc_degraded_FDS1: PASS
- ecc_fd10_ro: PASS

## UDS load sweep
{"status": "PASS", "requests": 18000, "stages": {"200": "PASS", "100": "PASS", "50": "PASS", "20": "PASS", "10": "PASS", "0": "PASS"}}


## V7 - execution and cleanup
```json
{
  "executions": {
    "closure_tests": {
      "status": "PASS",
      "log": "C:\\Match\\Projects\\BMS_MultiC\\Test_Auto\\Dataset\\Generated\\Archives\\V7-20261204-094544-274585\\closure_tests.txt",
      "returncode": 0,
      "seconds": 0.859,
      "log_sha256": "f8b17e53eed0adad9d16f629d6bb93013079b9d2ceb209202611fa1fef4eadb2",
      "reports": []
    },
    "v5_tests": {
      "status": "PASS",
      "log": "C:\\Match\\Projects\\BMS_MultiC\\Test_Auto\\Dataset\\Generated\\Archives\\V7-20261204-094544-274585\\v5_tests.txt",
      "returncode": 0,
      "seconds": 1.651,
      "log_sha256": "6b55fa15d2f25eb5efb686a9a785180b6eca23d0020f3d27586e2e345d75ef70",
      "reports": []
    },
    "v7_tests": {
      "status": "PASS",
      "log": "C:\\Match\\Projects\\BMS_MultiC\\Test_Auto\\Dataset\\Generated\\Archives\\V7-20261204-094544-274585\\v7_tests.txt",
      "returncode": 0,
      "seconds": 0.589,
      "log_sha256": "0941caf6ec9740d4b398273b8f519748114947cad6623f81782e5aa5d6da12e5",
      "reports": []
    },
    "initial_reference": {
      "status": "PASS",
      "log": "C:\\Match\\Projects\\BMS_MultiC\\Test_Auto\\Dataset\\Generated\\Archives\\V7-20261204-094544-274585\\initial_reference.txt",
      "returncode": 0,
      "seconds": 100.145,
      "log_sha256": "bb2775d7b9414991d3f3d923d9d82479eb86eae6ce6937ae2048af898a7a1eb8",
      "reports": [
        {
          "path": "C:\\Match\\Projects\\BMS_MultiC\\Test_Auto\\Dataset\\Generated\\Results\\HW-20261204-094551-094072.json",
          "sha256": "e41798598bd8e4c5ecf2d7553f46d0e023f66370ce3b2a782361b53daa7800a9"
        }
      ]
    },
    "prepare_recovery": {
      "status": "PASS",
      "log": "C:\\Match\\Projects\\BMS_MultiC\\Test_Auto\\Dataset\\Generated\\Archives\\V7-20261204-094544-274585\\prepare_recovery.txt",
      "returncode": 0,
      "seconds": 35.147,
      "log_sha256": "49f9bc867d376e34914821cce49f65aa9e93c854568258121f9298550c6ddf5e",
      "reports": [
        {
          "path": "C:\\Match\\Projects\\BMS_MultiC\\Test_Auto\\Dataset\\Generated\\Results\\Recovery-20261204-094740-915175.json",
          "sha256": "1ad2bf94589d2db4874e6dbd7398c0ff90274f4090bbee71445980253f1ef317"
        }
      ]
    },
    "recovery": {
      "status": "PASS",
      "log": "C:\\Match\\Projects\\BMS_MultiC\\Test_Auto\\Dataset\\Generated\\Archives\\V7-20261204-094544-274585\\recovery.txt",
      "returncode": 0,
      "seconds": 10.964,
      "log_sha256": "2939d3d04541b06df3ce8dff4aaa53396114629bf64b50fb90ae79f9ba3d5b60",
      "reports": [
        {
          "path": "C:\\Match\\Projects\\BMS_MultiC\\Test_Auto\\Dataset\\Generated\\Results\\RecoveryUDS-20261204-094816-630466.json",
          "sha256": "110364aaa1f712de280a31c57fa6d6a7ddf27cee5cc7749b4fd3bc2c388958c6"
        }
      ]
    },
    "readback": {
      "status": "PASS",
      "log": "C:\\Match\\Projects\\BMS_MultiC\\Test_Auto\\Dataset\\Generated\\Archives\\V7-20261204-094544-274585\\readback.txt",
      "returncode": 0,
      "seconds": 18.342,
      "log_sha256": "2dd1b57620b3f321798cbeb6199f8a46f95819dbb9ce9d16e886d4dae96b9a9c",
      "reports": [
        {
          "path": "C:\\Match\\Projects\\BMS_MultiC\\Test_Auto\\Dataset\\Generated\\Results\\RecoveryReadback-20261204-094827-413213.json",
          "sha256": "cf87eb82eeb008606fa5e6f2c91c638231fc81c8fe80629ca90099025c419267"
        }
      ]
    },
    "pc_uds": {
      "status": "PASS",
      "log": "C:\\Match\\Projects\\BMS_MultiC\\Test_Auto\\Dataset\\Generated\\Archives\\V7-20261204-094544-274585\\pc_uds.txt",
      "returncode": 0,
      "seconds": 2861.051,
      "log_sha256": "0e1043c6f9f1dcec11f7fcc8663f1cea3dd63b5395c9977447e38d2d3c0db27f",
      "reports": [
        {
          "path": "C:\\Match\\Projects\\BMS_MultiC\\Test_Auto\\Dataset\\Generated\\Results\\QualificationFinal-20261204-094846-199163.json",
          "sha256": "853e1b32fd1dacf1c37e7fbb3db7ef6edff19ffe0dc11a5a3031895f6183ef9b"
        }
      ]
    },
    "matrix_complementary_sync": {
      "status": "PASS",
      "log": "C:\\Match\\Projects\\BMS_MultiC\\Test_Auto\\Dataset\\Generated\\Archives\\V7-20261204-094544-274585\\matrix_complementary_sync.txt",
      "returncode": 0,
      "seconds": 1829.551,
      "log_sha256": "46348660f731e14824037bb3d474db5ce52fb68ccc28f4721769da2b1ba5276b",
      "reports": [
        {
          "path": "C:\\Match\\Projects\\BMS_MultiC\\Test_Auto\\Dataset\\Generated\\Results\\QualificationFinal-20261204-103640-931363.json",
          "sha256": "be36731d6ac4e74631a714530ee5220ed6d6c636107c7c80727b46fae0188d2c"
        }
      ]
    },
    "sync_retry": {
      "status": "PASS",
      "log": "C:\\Match\\Projects\\BMS_MultiC\\Test_Auto\\Dataset\\Generated\\Archives\\V7-20261204-094544-274585\\sync_retry.txt",
      "returncode": 0,
      "seconds": 202.155,
      "log_sha256": "83998f24eb74b37eda536ef7ef9199be23eb10625a28ee03a235b4a0b54b9111",
      "reports": [
        {
          "path": "C:\\Match\\Projects\\BMS_MultiC\\Test_Auto\\Dataset\\Generated\\Results\\QualificationFinal-20261204-110714-314332.json",
          "sha256": "71460a769e64af4ca1060a14be5f39e356981e183b867678fbe706cf8b1c128f"
        }
      ]
    },
    "nvm": {
      "status": "PASS",
      "log": "C:\\Match\\Projects\\BMS_MultiC\\Test_Auto\\Dataset\\Generated\\Archives\\V7-20261204-094544-274585\\nvm.txt",
      "returncode": 0,
      "seconds": 136.163,
      "log_sha256": "7254cf29f686d3ac6aade36c89f8ff13db4a1b3827176b3c80ebf36c90de61ba",
      "reports": [
        {
          "path": "C:\\Match\\Projects\\BMS_MultiC\\Test_Auto\\Dataset\\Generated\\Results\\HW-20261204-111039-130107.json",
          "sha256": "c49a273600f1c80bb3e699858097054cbdbd7c40124f7af6ccc945866e18e7d1"
        }
      ]
    },
    "erased": {
      "status": "REVIEW",
      "log": "C:\\Match\\Projects\\BMS_MultiC\\Test_Auto\\Dataset\\Generated\\Archives\\V7-20261204-094544-274585\\erased.txt",
      "returncode": 1,
      "seconds": 460.834,
      "log_sha256": "c4c66e65f13253f71710d851b2992c5a8a9e59508c861277cf888bec9817a9c8",
      "reports": [
        {
          "path": "C:\\Match\\Projects\\BMS_MultiC\\Test_Auto\\Dataset\\Generated\\Results\\HW-20261204-111255-469637.json",
          "sha256": "9d4d85792c6ecce45627270d6299269f9ac7f270e8059f76b9bc7bd67ace8e72"
        }
      ]
    },
    "ecc_lifecycle": {
      "status": "REVIEW",
      "log": "C:\\Match\\Projects\\BMS_MultiC\\Test_Auto\\Dataset\\Generated\\Archives\\V7-20261204-094544-274585\\ecc_lifecycle.txt",
      "returncode": 1,
      "seconds": 323.504,
      "log_sha256": "50ecac83c3cebc7f271bb9b1c4fe3514e5894e2244607e382b8e70355f6aae9b",
      "reports": [
        {
          "path": "C:\\Match\\Projects\\BMS_MultiC\\Test_Auto\\Dataset\\Generated\\Results\\HW-20261204-112039-514173.json",
          "sha256": "cb82d35232db135ceb1590801ceffa0fc61027a1daabfdcba2613c6293f37a9a"
        }
      ]
    },
    "ecc_review": {
      "status": "PASS",
      "log": "C:\\Match\\Projects\\BMS_MultiC\\Test_Auto\\Dataset\\Generated\\Archives\\V7-20261204-094544-274585\\ecc_review.txt",
      "returncode": 0,
      "seconds": 0.549,
      "log_sha256": "da4a05b2ca8bfa596812a9753bd7301fa2b422da3f4d1c5619ef115ecef3d524",
      "reports": [
        {
          "path": "C:\\Match\\Projects\\BMS_MultiC\\Test_Auto\\Dataset\\Generated\\Results\\HW-20261204-112039-514173.ecc-review-20261204-112603-700237.json",
          "sha256": "c1eaf6a6ae0b18aa3eb4d2d431e47c52492936bd900800b28ae45c49155b47c3"
        }
      ]
    },
    "uds_load_sweep": {
      "status": "PASS",
      "log": "C:\\Match\\Projects\\BMS_MultiC\\Test_Auto\\Dataset\\Generated\\Archives\\V7-20261204-094544-274585\\uds_load_sweep.txt",
      "returncode": 0,
      "seconds": 1873.401,
      "log_sha256": "3fa27fc6921d95312718b4910c10974df4e5473c7228e83cd37add0f85e1e35d",
      "reports": []
    }
  },
  "isolation": {
    "preflight": {
      "status": "PASS",
      "before": {
        "power": true,
        "STATE.TARGET()": "running",
        "STATE.VREF()": "4.705",
        "STATE.RESET()": "False"
      },
      "after": {
        "power": true,
        "STATE.TARGET()": "system down",
        "STATE.VREF()": "4.754",
        "STATE.RESET()": "False"
      },
      "physical_disconnect": "NOT_MEASURED"
    },
    "uds_entry": {
      "status": "PASS",
      "before": {
        "power": false,
        "STATE.TARGET()": "power down",
        "STATE.VREF()": "0.006",
        "STATE.RESET()": "False"
      },
      "after": {
        "power": false,
        "STATE.TARGET()": "power down",
        "STATE.VREF()": "0.006",
        "STATE.RESET()": "False"
      },
      "physical_disconnect": "NOT_MEASURED"
    }
  },
  "cleanup": []
}
```
