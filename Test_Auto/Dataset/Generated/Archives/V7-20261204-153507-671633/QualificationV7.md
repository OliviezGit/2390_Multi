# BMS_MultiC — Rapport de cloture

**BENCH_ONLY — COMPLETE_WITH_RESERVATIONS**

Date: 2026-12-04T15:35:07.671994+01:00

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
| sync | PASS |
| TRACE32 preflight | PASS |

## Interruptions UDS

| Essai | Fonctionnel | Recuperation | Restauration |
|---|---|---|---|
| DST_10 | PASS | PASS | PASS |
| DST_50 | PASS | PASS | PASS |
| DST_90 | PASS | PASS | PASS |
| DST_before_validation | PASS | PASS | PASS |
| DST_erase_request | PASS | PASS | PASS |
| DST_fdr | PASS | PASS | PASS |
| MSW_10 | PASS | PASS | PASS |
| MSW_50 | PASS | PASS | PASS |
| MSW_90 | PASS | PASS | PASS |
| MSW_before_validation | PASS | PASS | PASS |
| MSW_erase_request | PASS | PASS | PASS |
| MSW_fdr | PASS | PASS | PASS |

## Matrice standard

| Cas | Verdict |
|---|---|
| App01_blank | PASS |
| App01_compat_id | PASS |
| App01_crc | PASS |
| App01_range | PASS |
| App01_schema | PASS |
| App02_blank | PASS |
| App02_compat_id | PASS |
| App02_crc | PASS |
| App02_range | PASS |
| App02_schema | PASS |
| nominal_excel | PASS |
| nominal_nondefault | PASS |
| pair_mismatch_same_revision | PASS |
| revision_mismatch | PASS |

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
| sync_loss_after_ack | PASS | PASS | RAM publication injection after ACK, both directions; actual sync outage not proven |

## nvm

| Cas | Verdict | Fonctionnel | Detail |
|---|---|---|---|
| uds_nvm_persistence | PASS | - | Native UDS writes, live warm/cold readback and nominal restoration |

## Sept points de qualification natifs

| Point | Verdict | Detail |
|---|---|---|
| 1 | PASS |  |
| 2 | PASS | DST functional restart, full readback and nominal restoration |
| 3 | PASS | MSW functional restart, authenticated BRBL recovery and full restoration |
| 4 | PASS | Owner publication RAM injection, not physical MATCH transport interruption |
| 5 | NOT_MEASURED | No qualified continuous physical reset trace |
| 6 | PASS |  |
| 7 | NOT_EVALUATED | Safety approval required; see ECC_Qualification.md |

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
| qualification | 4258ae30bf9c8049a5677d1f9373c2277aa3b3ba8b915e431254ee6ee9dc4105 | C:\Match\Projects\BMS_MultiC\Test_Auto\Dataset\Generated\Results\QualificationFinal-20261204-170710-608893.json |
| readback | d2eb0a389d1fec6337783a19d5a29ca8d4b67900653ac12f8900f40f7c36e86d | C:\Match\Projects\BMS_MultiC\Test_Auto\Dataset\Generated\Results\RecoveryReadback-20261204-153847-387251.json |
| recovery | 31b3a143591ae4a1ad848ca5a4eda5a64f2761926f5478d980b22c4c50d738df | C:\Match\Projects\BMS_MultiC\Test_Auto\Dataset\Generated\Results\RecoveryUDS-20261204-153836-346421.json |
| python:log | f069c9caf9bd24f4b009c83095ff8f21da04028fb3636fcbcff92fb4595cee14 | C:\Match\Projects\BMS_MultiC\Test_Auto\Dataset\Generated\Results\Qualification-python-20261204-153906-577330.txt |
| cunit:log | b52df3b7fc5f3a3a9a837084cc5a2edc450ad4981bb4bf0fb3a45d317885a472 | C:\Match\Projects\BMS_MultiC\Test_Auto\Dataset\Generated\Results\Qualification-cunit-20261204-153907-991227.txt |
| prepare_matrix:log | 573459a42a3f9c87cc20dcab37f324a5c129d0a33a9ce2134b2dc5151b580b8d | C:\Match\Projects\BMS_MultiC\Test_Auto\Dataset\Generated\Results\Qualification-prepare_matrix-20261204-163352-176833.txt |
| standard_matrix:log | da43bdb7921ecc7a9636d03d94b743d490da02413fbe869c71dfacc5c9a7b645 | C:\Match\Projects\BMS_MultiC\Test_Auto\Dataset\Generated\Results\Qualification-standard_matrix-20261204-163401-017937.txt |
| archive_matrix:log | 5b629c97f89c3fb4a4b8023b3e67fc6fe478d9e06aa1f7084e3f7a05ef2b5aa1 | C:\Match\Projects\BMS_MultiC\Test_Auto\Dataset\Generated\Results\Qualification-archive_matrix-20261204-164123-548159.txt |
| archive_matrix:artifact | 08a9d73273572779ca85bc3ea2d666013dbd4356cc36acffe69aa3f1a34bb2b3 | C:\Match\Projects\BMS_MultiC\Test_Auto\Dataset\Generated\Archives\Campaign_Final-20261204-163352-176753.zip |
| complementary:log | 873780ef062650341be82d09ac58721e09661447196b9f1c2ba75faf8a748a66 | C:\Match\Projects\BMS_MultiC\Test_Auto\Dataset\Generated\Results\Qualification-complementary-20261204-164141-343254.txt |
| complementary:report | e8913070713e084bfbe13c7463e967f8b710b89c2aae9f56ba703de024f4a13b | C:\Match\Projects\BMS_MultiC\Test_Auto\Dataset\Generated\Results\HW-20261204-164143-131956.json |
| sync:log | f73e7260486df85d482bb3389f03c36ae77380d3a26f797989fe2ef225db6dd9 | C:\Match\Projects\BMS_MultiC\Test_Auto\Dataset\Generated\Results\Qualification-sync-20261204-170711-414041.txt |
| sync:report | 2df4e347464060d942b108b44306db87c1c2f922816f8d90b6378784e10c840d | C:\Match\Projects\BMS_MultiC\Test_Auto\Dataset\Generated\Results\HW-20261204-170711-918165.json |
| uds_load_sweep | 50ca06d7ce75e972e4d619975e9d466f6bd33ad0d82f83dfc0be07df3fb038d6 | C:\Match\Projects\BMS_MultiC\Test_Auto\Dataset\Generated\Archives\V7-20261204-153507-671633\UDS-LOAD-V7.json |

## Frozen functional qualification

Functional verdict: **PASS**

### Coverage aliases (not additional tests)
| Check | Verdict | Native evidence |
|---|---|---|
| App01_missing | PASS | erased_FDS0 |
| App02_missing | PASS | erased_FDS1 |
| active_dtc | PASS | App01_blank, App01_compat_id, App01_crc, App01_range, App01_schema, App02_blank, App02_compat_id, App02_crc, App02_range, App02_schema, nominal_excel, nominal_nondefault, pair_mismatch_same_revision, revision_mismatch |
| cyclic_business_execution | PASS | App01_blank, App01_compat_id, App01_crc, App01_range, App01_schema, App02_blank, App02_compat_id, App02_crc, App02_range, App02_schema, nominal_excel, nominal_nondefault, pair_mismatch_same_revision, revision_mismatch, CUnit: CAN transmission permission |
| uds_f182_and_dm1 | PASS | App01_blank, App01_compat_id, App01_crc, App01_range, App01_schema, App02_blank, App02_compat_id, App02_crc, App02_range, App02_schema, nominal_excel, nominal_nondefault, pair_mismatch_same_revision, revision_mismatch |

### Execution routing and coverage limits (no test verdict)
| Entry | Route | Detail |
|---|---|---|
| App01_short | PC_ONLY | Executed or covered in the existing PC/complementary phase |
| App02_short | PC_ONLY | Executed or covered in the existing PC/complementary phase |
| brbl_invalid | PC_ONLY | Executed or covered in the existing PC/complementary phase |
| brbl_uds_not_ready | PC_ONLY | Executed or covered in the existing PC/complementary phase |
| dst_only_preservation | HW_COMPLEMENTARY | Executed or covered in the existing PC/complementary phase |
| independent_core_reset | SCOPE_LIMIT | No independent CPU reset in the frozen Dataset campaign; coordinated warm reset is tested. |
| interrupted_flash | HW_COMPLEMENTARY | Executed or covered in the existing PC/complementary phase |
| msw_only_preservation | HW_COMPLEMENTARY | Executed or covered in the existing PC/complementary phase |
| rejected_import_no_write | SCOPE_LIMIT | Existing rejected-state RAM/CAN and CUnit evidence; exhaustive before/after parameter and NvMem comparison not demonstrated. |
| run_sync_request_error | PC_ONLY | Executed or covered in the existing PC/complementary phase |
| stale_sync_and_counter_wrap | SCOPE_LIMIT | Existing PC synchronization and target publication-loss tests; U8 counter rollover not separately demonstrated. |
| sync_request_error | PC_ONLY | Executed or covered in the existing PC/complementary phase |
| warm_restart | HW_COMPLEMENTARY | Executed or covered in the existing PC/complementary phase |

Raw native matrix, points and observation statuses are retained in the JSON report.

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
      "log": "C:\\Match\\Projects\\BMS_MultiC\\Test_Auto\\Dataset\\Generated\\Archives\\V7-20261204-153507-671633\\closure_tests.txt",
      "returncode": 0,
      "seconds": 0.359,
      "log_sha256": "53e407b90515dea87c97372ae849bb082b4fd452057d476b36895d885f4047fc",
      "reports": []
    },
    "v5_tests": {
      "status": "PASS",
      "log": "C:\\Match\\Projects\\BMS_MultiC\\Test_Auto\\Dataset\\Generated\\Archives\\V7-20261204-153507-671633\\v5_tests.txt",
      "returncode": 0,
      "seconds": 1.113,
      "log_sha256": "57fbcf25c3d909d7d45851c28fbc4bab2a6e5e319d8fe8ec761b3cec5f5cdb9b",
      "reports": []
    },
    "v7_tests": {
      "status": "PASS",
      "log": "C:\\Match\\Projects\\BMS_MultiC\\Test_Auto\\Dataset\\Generated\\Archives\\V7-20261204-153507-671633\\v7_tests.txt",
      "returncode": 0,
      "seconds": 0.335,
      "log_sha256": "acec1960e13f3eab5776905819d82fe4e30de05860629757b61d7588d11bee5a",
      "reports": []
    },
    "initial_reference": {
      "status": "PASS",
      "log": "C:\\Match\\Projects\\BMS_MultiC\\Test_Auto\\Dataset\\Generated\\Archives\\V7-20261204-153507-671633\\initial_reference.txt",
      "returncode": 0,
      "seconds": 131.335,
      "log_sha256": "b6ed5843d892b457adbff4a03f5bda25e48b9df595d7e15492db7b716fe0b614",
      "reports": [
        {
          "path": "C:\\Match\\Projects\\BMS_MultiC\\Test_Auto\\Dataset\\Generated\\Results\\HW-20261204-153511-896039.json",
          "sha256": "889dd4b0b523034af4b55aca1924ab095d653b9979c2d44a0317af019b12e2ac"
        }
      ]
    },
    "prepare_recovery": {
      "status": "PASS",
      "log": "C:\\Match\\Projects\\BMS_MultiC\\Test_Auto\\Dataset\\Generated\\Archives\\V7-20261204-153507-671633\\prepare_recovery.txt",
      "returncode": 0,
      "seconds": 59.912,
      "log_sha256": "88fe4ecfca728ce45ce47167dd8f4a95a5e9854cba656fe11402befd6e08223e",
      "reports": [
        {
          "path": "C:\\Match\\Projects\\BMS_MultiC\\Test_Auto\\Dataset\\Generated\\Results\\Recovery-20261204-153735-785576.json",
          "sha256": "c1552c9e018609bfecd404b77863236549c699e550080d50fb95ca200063de6f"
        }
      ]
    },
    "recovery": {
      "status": "PASS",
      "log": "C:\\Match\\Projects\\BMS_MultiC\\Test_Auto\\Dataset\\Generated\\Archives\\V7-20261204-153507-671633\\recovery.txt",
      "returncode": 0,
      "seconds": 10.935,
      "log_sha256": "120a3e376da3c03d3f4a8e4b8e7df3d9c9711943fbe52e6a493a8b7e244a5bfb",
      "reports": [
        {
          "path": "C:\\Match\\Projects\\BMS_MultiC\\Test_Auto\\Dataset\\Generated\\Results\\RecoveryUDS-20261204-153836-346421.json",
          "sha256": "31b3a143591ae4a1ad848ca5a4eda5a64f2761926f5478d980b22c4c50d738df"
        }
      ]
    },
    "readback": {
      "status": "PASS",
      "log": "C:\\Match\\Projects\\BMS_MultiC\\Test_Auto\\Dataset\\Generated\\Archives\\V7-20261204-153507-671633\\readback.txt",
      "returncode": 0,
      "seconds": 18.628,
      "log_sha256": "c3de70072aa9321e47cf68958c7cc55be6d7d5c8fa000e9122b13b9e4d639b52",
      "reports": [
        {
          "path": "C:\\Match\\Projects\\BMS_MultiC\\Test_Auto\\Dataset\\Generated\\Results\\RecoveryReadback-20261204-153847-387251.json",
          "sha256": "d2eb0a389d1fec6337783a19d5a29ca8d4b67900653ac12f8900f40f7c36e86d"
        }
      ]
    },
    "pc_uds": {
      "status": "PASS",
      "log": "C:\\Match\\Projects\\BMS_MultiC\\Test_Auto\\Dataset\\Generated\\Archives\\V7-20261204-153507-671633\\pc_uds.txt",
      "returncode": 0,
      "seconds": 3269.794,
      "log_sha256": "113a790df0444b9c53281b7c9fb9c89c5b6e2a886e5f212c4a1987f4ec1d4677",
      "reports": [
        {
          "path": "C:\\Match\\Projects\\BMS_MultiC\\Test_Auto\\Dataset\\Generated\\Results\\QualificationFinal-20261204-153906-270313.json",
          "sha256": "2a6773b6946110b7dea5b7db67b26fb95fc949a5e7580cda0c34f2d844086f3c"
        }
      ]
    },
    "matrix_complementary_sync": {
      "status": "PASS",
      "log": "C:\\Match\\Projects\\BMS_MultiC\\Test_Auto\\Dataset\\Generated\\Archives\\V7-20261204-153507-671633\\matrix_complementary_sync.txt",
      "returncode": 0,
      "seconds": 1994.568,
      "log_sha256": "f695884b8c83b6fc1e3c12edeb8a3fedc53ca4c07cbd0d66f77dfd6391b8cd68",
      "reports": [
        {
          "path": "C:\\Match\\Projects\\BMS_MultiC\\Test_Auto\\Dataset\\Generated\\Results\\QualificationFinal-20261204-163351-365529.json",
          "sha256": "b7e123832495b55d5e017281c7be38d224f0cb43b7951037b7ec6f66a51194e4"
        }
      ]
    },
    "sync_retry": {
      "status": "PASS",
      "log": "C:\\Match\\Projects\\BMS_MultiC\\Test_Auto\\Dataset\\Generated\\Archives\\V7-20261204-153507-671633\\sync_retry.txt",
      "returncode": 0,
      "seconds": 208.521,
      "log_sha256": "b03253c3f7bdde563bda855ae97c7da94ffdf8ba91901fb8f4f2f7df459a0690",
      "reports": [
        {
          "path": "C:\\Match\\Projects\\BMS_MultiC\\Test_Auto\\Dataset\\Generated\\Results\\QualificationFinal-20261204-170710-608893.json",
          "sha256": "4258ae30bf9c8049a5677d1f9373c2277aa3b3ba8b915e431254ee6ee9dc4105"
        }
      ]
    },
    "nvm": {
      "status": "PASS",
      "log": "C:\\Match\\Projects\\BMS_MultiC\\Test_Auto\\Dataset\\Generated\\Archives\\V7-20261204-153507-671633\\nvm.txt",
      "returncode": 0,
      "seconds": 139.463,
      "log_sha256": "1594b95f69db985f0ddafee761dd4139bf29c85d08f043a33b6588f3ae765019",
      "reports": [
        {
          "path": "C:\\Match\\Projects\\BMS_MultiC\\Test_Auto\\Dataset\\Generated\\Results\\HW-20261204-171042-359209.json",
          "sha256": "5079bb5af9a5b709307470380e1cbf0037073c514094e8c0acafc7e118a0d2d5"
        }
      ]
    },
    "erased": {
      "status": "REVIEW",
      "log": "C:\\Match\\Projects\\BMS_MultiC\\Test_Auto\\Dataset\\Generated\\Archives\\V7-20261204-153507-671633\\erased.txt",
      "returncode": 1,
      "seconds": 434.119,
      "log_sha256": "22f9c4a3a0b77bc1be62564b8b31cfa34b44dcec23ab9c5e5bb23f94046d72b1",
      "reports": [
        {
          "path": "C:\\Match\\Projects\\BMS_MultiC\\Test_Auto\\Dataset\\Generated\\Results\\HW-20261204-171301-949222.json",
          "sha256": "0e053d4e161319c382b73ae71c6055edeb043b9207efcf78346076634a9f591d"
        }
      ]
    },
    "ecc_lifecycle": {
      "status": "REVIEW",
      "log": "C:\\Match\\Projects\\BMS_MultiC\\Test_Auto\\Dataset\\Generated\\Archives\\V7-20261204-153507-671633\\ecc_lifecycle.txt",
      "returncode": 1,
      "seconds": 294.171,
      "log_sha256": "9935c9fe92b46369fce766666dde1a0dd5e4ec49c2beaa085ba88b578bda5bdf",
      "reports": [
        {
          "path": "C:\\Match\\Projects\\BMS_MultiC\\Test_Auto\\Dataset\\Generated\\Results\\HW-20261204-172016-969407.json",
          "sha256": "363128cacce9708e7605e880ba02807e4838f59f162dced023116c6f13fe487a"
        }
      ]
    },
    "ecc_review": {
      "status": "PASS",
      "log": "C:\\Match\\Projects\\BMS_MultiC\\Test_Auto\\Dataset\\Generated\\Archives\\V7-20261204-153507-671633\\ecc_review.txt",
      "returncode": 0,
      "seconds": 0.323,
      "log_sha256": "100913f65eff019310cd02ec76ddd2b730195e3fe7113f5ad78d3c2c491cd8e3",
      "reports": [
        {
          "path": "C:\\Match\\Projects\\BMS_MultiC\\Test_Auto\\Dataset\\Generated\\Results\\HW-20261204-172016-969407.ecc-review-20261204-172511-112328.json",
          "sha256": "93e6641f0dcf56bdc5850fea6ea8375b1089f00746791d4a8d06231701cd5788"
        }
      ]
    },
    "uds_load_sweep": {
      "status": "PASS",
      "log": "C:\\Match\\Projects\\BMS_MultiC\\Test_Auto\\Dataset\\Generated\\Archives\\V7-20261204-153507-671633\\uds_load_sweep.txt",
      "returncode": 0,
      "seconds": 1868.956,
      "log_sha256": "d6297ec815dda32444be525608991469085a7933286b5273e2fea231124b3993",
      "reports": []
    }
  },
  "isolation": {
    "preflight": {
      "status": "PASS",
      "before": {
        "power": true,
        "STATE.TARGET()": "running",
        "STATE.VREF()": "4.699",
        "STATE.RESET()": "False"
      },
      "after": {
        "power": true,
        "STATE.TARGET()": "system down",
        "STATE.VREF()": "4.748",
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
