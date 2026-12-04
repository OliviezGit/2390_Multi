# BMS_MultiC — Rapport de cloture

**BENCH_ONLY — INCOMPLETE**

Date: 2026-12-04T13:54:47.059623+01:00

Verdict Safety: NON QUALIFIE.

## Etapes

| Etape | Verdict |
|---|---|

## Interruptions UDS

| Essai | Fonctionnel | Recuperation | Restauration |
|---|---|---|---|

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

- pc_uds failed; inspect log; no further HW action

## Inventaire des preuves (SHA256)

| Preuve | SHA256 | Chemin local |
|---|---|---|

## V7 - fresh ECC


## UDS load sweep
{"status": "NOT_RUN"}


## V7 - execution and cleanup
```json
{
  "executions": {
    "closure_tests": {
      "status": "PASS",
      "log": "C:\\Match\\Projects\\BMS_MultiC\\Test_Auto\\Dataset\\Generated\\Archives\\V7-20261204-135447-059299\\closure_tests.txt",
      "returncode": 0,
      "seconds": 0.43,
      "log_sha256": "b2018efda440c99e27921baa64c60dcd87c8f1c281ae4a335c0bf146167e2625",
      "reports": []
    },
    "v5_tests": {
      "status": "PASS",
      "log": "C:\\Match\\Projects\\BMS_MultiC\\Test_Auto\\Dataset\\Generated\\Archives\\V7-20261204-135447-059299\\v5_tests.txt",
      "returncode": 0,
      "seconds": 0.951,
      "log_sha256": "d8334e118691e3e597483f55e9f5992b2320927391f71a3cb34ca610ff46da0a",
      "reports": []
    },
    "v7_tests": {
      "status": "PASS",
      "log": "C:\\Match\\Projects\\BMS_MultiC\\Test_Auto\\Dataset\\Generated\\Archives\\V7-20261204-135447-059299\\v7_tests.txt",
      "returncode": 0,
      "seconds": 0.331,
      "log_sha256": "bdfb67eea710e1d2b549a368b02da6771fbb2c467795c35a6adc9ed8dc284da4",
      "reports": []
    },
    "initial_reference": {
      "status": "PASS",
      "log": "C:\\Match\\Projects\\BMS_MultiC\\Test_Auto\\Dataset\\Generated\\Archives\\V7-20261204-135447-059299\\initial_reference.txt",
      "returncode": 0,
      "seconds": 110.331,
      "log_sha256": "702ad9d59a45b7b0a62e029b48f706d70c5b682ed97bf73c37a054fa8c526ea4",
      "reports": [
        {
          "path": "C:\\Match\\Projects\\BMS_MultiC\\Test_Auto\\Dataset\\Generated\\Results\\HW-20261204-135454-287090.json",
          "sha256": "f816066025579c0e5499f2d0c98594e5618846ea4cc310d54db905db21c18e29"
        }
      ]
    },
    "prepare_recovery": {
      "status": "PASS",
      "log": "C:\\Match\\Projects\\BMS_MultiC\\Test_Auto\\Dataset\\Generated\\Archives\\V7-20261204-135447-059299\\prepare_recovery.txt",
      "returncode": 0,
      "seconds": 48.447,
      "log_sha256": "b86b40e56cd1886eb003fcdc2bca8a59736557c624a5ca4f78e1747f4fc81efe",
      "reports": [
        {
          "path": "C:\\Match\\Projects\\BMS_MultiC\\Test_Auto\\Dataset\\Generated\\Results\\Recovery-20261204-135657-165986.json",
          "sha256": "3345d327d50659d9c5e010132344cbc3506fa1d6c457e9460d292d0c6a6df7e8"
        }
      ]
    },
    "recovery": {
      "status": "PASS",
      "log": "C:\\Match\\Projects\\BMS_MultiC\\Test_Auto\\Dataset\\Generated\\Archives\\V7-20261204-135447-059299\\recovery.txt",
      "returncode": 0,
      "seconds": 10.917,
      "log_sha256": "6b458030cdba3aac8e7a0930e43cb63703ca4b880a4d15fd3533867c9a84022e",
      "reports": [
        {
          "path": "C:\\Match\\Projects\\BMS_MultiC\\Test_Auto\\Dataset\\Generated\\Results\\RecoveryUDS-20261204-135746-268511.json",
          "sha256": "054db92727714970fae23ecb6eb45410ce3696d827db122161ad7268e69a9b1a"
        }
      ]
    },
    "readback": {
      "status": "PASS",
      "log": "C:\\Match\\Projects\\BMS_MultiC\\Test_Auto\\Dataset\\Generated\\Archives\\V7-20261204-135447-059299\\readback.txt",
      "returncode": 0,
      "seconds": 18.625,
      "log_sha256": "1842e156ab4197292f7cc9bbe2fd545d6e69e7f9555cd0d8bacb6858814e0bbb",
      "reports": [
        {
          "path": "C:\\Match\\Projects\\BMS_MultiC\\Test_Auto\\Dataset\\Generated\\Results\\RecoveryReadback-20261204-135757-279260.json",
          "sha256": "f625067d90ecf9d2c78ea1a10f2eb6e2bafbfbf78b63a7e5add3c34e68fe1beb"
        }
      ]
    },
    "pc_uds": {
      "status": "FAIL",
      "log": "C:\\Match\\Projects\\BMS_MultiC\\Test_Auto\\Dataset\\Generated\\Archives\\V7-20261204-135447-059299\\pc_uds.txt",
      "returncode": 1,
      "seconds": 1545.447,
      "log_sha256": "3bc7ae1fc3848e8c1a4eed22b712888e581fe9ef97f8434ca701900e4e08db70",
      "reports": [
        {
          "path": "C:\\Match\\Projects\\BMS_MultiC\\Test_Auto\\Dataset\\Generated\\Results\\QualificationFinal-20261204-135816-302354.json",
          "sha256": "e7560fd0f6ce5b06a579893bb4b54fd0cc2c0c95c5396f0500494cfbaf4cfde3"
        }
      ]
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
