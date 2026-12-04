# BMS_MultiC — Rapport de cloture

**BENCH_ONLY — INCOMPLETE**

Date: 2026-12-04T09:35:41.172018+01:00

Verdict Safety: NON QUALIFIE.

## Etapes

| Etape | Verdict |
|---|---|
| TRACE32 preflight | BLOCKED |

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

## ECC V5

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

- TRACE32 preflight blocked; no FLASH programming: MSW readback mismatch at 0x80060000: target=0x04, reference=0x17; no FLASH writes authorized

## Inventaire des preuves (SHA256)

| Preuve | SHA256 | Chemin local |
|---|---|---|

## V5 - fresh ECC


## UDS load sweep
{"status": "NOT_RUN"}


## V5 - execution and cleanup
```json
{
  "executions": {
    "closure_tests": {
      "status": "PASS",
      "log": "C:\\Match\\Projects\\BMS_MultiC\\Test_Auto\\Dataset\\Generated\\Archives\\V5-20261204-093541-170813\\closure_tests.txt",
      "returncode": 0,
      "seconds": 0.624,
      "log_sha256": "13692f17eeb7cdaeba4053fb8e392a6174aeb325febef3021fa2a1e81076b2ce",
      "reports": []
    },
    "v5_tests": {
      "status": "PASS",
      "log": "C:\\Match\\Projects\\BMS_MultiC\\Test_Auto\\Dataset\\Generated\\Archives\\V5-20261204-093541-170813\\v5_tests.txt",
      "returncode": 0,
      "seconds": 1.121,
      "log_sha256": "d492cb48e9c3ce8359fe2f0ff3b9f369c9e104c83007a2be2482d5f63aacb4ff",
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
        "STATE.VREF()": "4.761",
        "STATE.RESET()": "False"
      },
      "physical_disconnect": "NOT_MEASURED"
    }
  },
  "cleanup": []
}
```
