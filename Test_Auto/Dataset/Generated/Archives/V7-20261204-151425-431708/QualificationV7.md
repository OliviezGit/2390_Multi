# BMS_MultiC — Rapport de cloture

**BENCH_ONLY — INCOMPLETE**

Date: 2026-12-04T15:14:25.432103+01:00

Verdict Safety: NON QUALIFIE.

## Etapes

| Etape | Verdict |
|---|---|
| python | PASS |
| cunit | PASS |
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
| MSW_10 | NOT_RUN | NOT_RUN | NOT_RUN |
| MSW_50 | NOT_RUN | NOT_RUN | NOT_RUN |
| MSW_90 | NOT_RUN | NOT_RUN | NOT_RUN |
| MSW_before_validation | NOT_RUN | NOT_RUN | NOT_RUN |
| MSW_erase_request | FAIL | PASS | PASS |
| MSW_fdr | PASS | PASS | PASS |

## Matrice standard

| Cas | Verdict |
|---|---|

## complementary

| Cas | Verdict | Fonctionnel | Detail |
|---|---|---|---|
| Non execute ou non verifie | NOT_RUN | - | - |

## sync

| Cas | Verdict | Fonctionnel | Detail |
|---|---|---|---|
| Non execute ou non verifie | NOT_RUN | - | - |

## nvm

| Cas | Verdict | Fonctionnel | Detail |
|---|---|---|---|
| Non execute ou non verifie | NOT_RUN | - | - |

## Sept points de qualification natifs

| Point | Verdict | Detail |
|---|---|---|
| 1 | PASS |  |
| 2 | PASS | DST functional restart, full readback and nominal restoration |
| 3 | FAIL | MSW functional restart, authenticated BRBL recovery and full restoration |
| 4 | REVIEW | Run existing sync_loss_after_ack; RAM injection not physical transport outage |
| 5 | BLOCKED | No qualified continuous physical reset trace |
| 6 | NOT_COMPLETED |  |
| 7 | REVIEW | Safety approval required; see ECC_Qualification.md |

## ECC V7

NOT_VERIFIED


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

- KeyboardInterrupt

## Inventaire des preuves (SHA256)

| Preuve | SHA256 | Chemin local |
|---|---|---|
| qualification | e7560fd0f6ce5b06a579893bb4b54fd0cc2c0c95c5396f0500494cfbaf4cfde3 | C:\Match\Projects\BMS_MultiC\Test_Auto\Dataset\Generated\Results\QualificationFinal-20261204-135816-302354.json |
| readback | f625067d90ecf9d2c78ea1a10f2eb6e2bafbfbf78b63a7e5add3c34e68fe1beb | C:\Match\Projects\BMS_MultiC\Test_Auto\Dataset\Generated\Results\RecoveryReadback-20261204-135757-279260.json |
| recovery | 054db92727714970fae23ecb6eb45410ce3696d827db122161ad7268e69a9b1a | C:\Match\Projects\BMS_MultiC\Test_Auto\Dataset\Generated\Results\RecoveryUDS-20261204-135746-268511.json |
| python:log | 589ff95429198b3d9f74ca70fd8f1d28af76c3074242355370dc2d859b242d3e | C:\Match\Projects\BMS_MultiC\Test_Auto\Dataset\Generated\Results\Qualification-python-20261204-135816-594024.txt |
| cunit:log | 79f4b1de84040f10ab8295efc87f7902ebf52778d0cb4b79b72a8808c8573cc7 | C:\Match\Projects\BMS_MultiC\Test_Auto\Dataset\Generated\Results\Qualification-cunit-20261204-135818-752916.txt |

## V7 - fresh ECC


## UDS load sweep
{"status": "NOT_RUN"}


## V7 - execution and cleanup
```json
{
  "executions": {
    "closure_tests": {
      "status": "PASS",
      "log": "C:\\Match\\Projects\\BMS_MultiC\\Test_Auto\\Dataset\\Generated\\Archives\\V7-20261204-151425-431708\\closure_tests.txt",
      "returncode": 0,
      "seconds": 0.527,
      "log_sha256": "19d26a70c8d2a4559032b914c1a3265d3a103048dfb72cbb9a8ee90ea0b1d063",
      "reports": []
    },
    "v5_tests": {
      "status": "PASS",
      "log": "C:\\Match\\Projects\\BMS_MultiC\\Test_Auto\\Dataset\\Generated\\Archives\\V7-20261204-151425-431708\\v5_tests.txt",
      "returncode": 0,
      "seconds": 1.174,
      "log_sha256": "6c20badebbdae9708d26731619a1bfc870a4d501e8261fbbf4ab7940ee2474bb",
      "reports": []
    },
    "v7_tests": {
      "status": "PASS",
      "log": "C:\\Match\\Projects\\BMS_MultiC\\Test_Auto\\Dataset\\Generated\\Archives\\V7-20261204-151425-431708\\v7_tests.txt",
      "returncode": 0,
      "seconds": 0.43,
      "log_sha256": "5db7ca66fd65a28c05f1d64fff64cc6efe7dcd12695c0cf2cc3d687ad634682c",
      "reports": []
    },
    "pc_uds": {
      "status": "RUNNING",
      "log": "C:\\Match\\Projects\\BMS_MultiC\\Test_Auto\\Dataset\\Generated\\Archives\\V7-20261204-151425-431708\\pc_uds.txt"
    }
  },
  "isolation": {
    "uds_resume": {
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
    }
  },
  "cleanup": []
}
```
