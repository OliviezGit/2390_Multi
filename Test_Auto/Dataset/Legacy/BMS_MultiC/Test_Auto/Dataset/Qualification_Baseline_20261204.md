# BMS_MultiC — Bilan de référence du 4 décembre 2026

**BENCH_ONLY — qualification fonctionnelle observée, avec réserves.**
Ce document est une revue des rapports transmis, pas le `QualificationClosure.json` produit sur le banc. Les preuves locales liées mais non transmises ne sont pas déclarées revérifiées. Le verdict natif global reste BLOCKED (mesures physiques et approbation Safety manquantes).

## Résultats

| Campagne | Verdict observé |
|---|---|
| Python | 206 exécutés, 0 skipped, PASS |
| CUnit | PASS, 69 tests précédemment constatés ; log local non revérifié |
| Readback DST initial | PASS selon point 1 natif |
| Matrice standard HW et archive | PASS selon rapport natif ; nombre détaillé et ZIP à vérifier localement |
| Essais complémentaires | 15/15 PASS selon rapport natif |
| Synchronisation | Fonctionnel PASS, REVIEW : injection RAM, pas une coupure physique MATCH |
| Interruptions UDS | 12/12 récupération et restauration PASS ; 9 fonctionnels PASS, 3 REVIEW |
| Persistance NvMem | PASS, écriture, K30 OFF/ON, warm reset, restauration |

Le rapport UDS terminé et le rapport de qualification HW contiennent exactement les mêmes 12 cas et les mêmes références. Le prédécesseur revu est intact et les quatre cas repris sont identiques. Chaque cas présente les quatre readbacks MSW/DST avant et après (1 163 264 et 32 768 octets), verdict nominal final et restauration PASS. Les trois REVIEW sont conservés sans transformation en PASS.

| Coupure | Fonctionnel DST | Fonctionnel MSW |
|---|---|---|
| FDR | PASS | PASS |
| Demande effacement | REVIEW | REVIEW |
| 10 % | PASS | PASS |
| 50 % | PASS | PASS |
| 90 % | PASS | PASS |
| Avant validation | PASS | REVIEW |

Les 15 essais complémentaires sélectionnés sont :
- `dst_only_preservation` : PASS
- `msw_only_preservation` : PASS
- `vehicle_mode_restart` : PASS
- `kl15_shutdown_restart` : PASS
- `fast_kl15_restart` : PASS
- `battery_cut_restart` : PASS
- `restart_App01_crc` : PASS
- `restart_App02_crc` : PASS
- `warm_reset_nominal` : PASS
- `warm_reset_App01_crc` : PASS
- `warm_reset_App02_crc` : PASS
- `blank_FDS0` : PASS
- `blank_FDS1` : PASS
- `blank_FDS0_FDS1` : PASS
- `interrupted_DST_between_sectors` : PASS

## UDS / NvMem

| DID | Initial | Écrit | Après K30 | Après warm reset | Restauré |
|---|---:|---:|---:|---:|---:|
| 0016 App01 | 43 | 44 | 44 | 44 | 43 |
| 0022 App02 | 1 | 2 | 2 | 2 | 1 |

Rapport natif COMPLETED ; initialisation, persistance et restauration PASS. Après restauration, le CAN et la vérification RAM/FLASH sont conformes. Aucun secret BRBL n'est inclus.

## Sept points natifs

| Point | État |
|---|---|
| 1 Readback | PASS |
| 2 DST | REVIEW, récupération PASS |
| 3 MSW | REVIEW, récupération PASS |
| 4 Synchronisation | REVIEW, fonctionnel PASS |
| 5 Resets physiques | BLOCKED |
| 6 PC/HW | PASS |
| 7 Safety | REVIEW |

Réserves non levées : activité FLASH BUSY et tension indépendante, nombre exhaustif de resets internes, reset indépendant des cœurs via une interface MATCH qualifiée, interruption physique de synchronisation, FTTI et sorties physiques, approbation Safety. ECC : voir `ECC_Qualification.md`, qui reste la référence historique, et revérifier ses fichiers sur le banc. Ce bilan n'est ni une homologation ni une autorisation de mise en service.

## Traçabilité des rapports effectivement vérifiés

| Fichier | SHA256 |
|---|---|
| `QualificationFinal-20261203-233110-853162.json` | `123ab089b4e0d3f6a13ec1fb8bcf4fcd8954cf7f5018e51d3f1c51d77fc0f9a4` |
| `HW-20261204-001319-023955.json` | `92554b99dfee4eb14a55c1e11389514895ad87b8ecf605cd9049b90f784b8216` |
| `QualificationFinal-20261203-224555-350195.json` | `a4a2fae101b1d0bd3cff9858ccc6b1bb7ca9727829b0fef26deed4c4c2891468` |
| `QualificationFinal-20261203-222345-151764.json` | `82e98da2157e04264319e8be8b82d634b4067af2910edf598f5256dfa1ee45d8` |

### Références de build communes

| Fichier | SHA256 déclaré |
|---|---|
| `MSW.BMS_MultiC.hex` | `ec4994a693c76d2e8a88bb2a60cd6323d0a863261d45e79c9ca59590af77c57b` |
| `TTC2038.elf` | `1d76598378953d35ac8b00cb4d7c732b680475b4981a465cb3463d97b6802ce5` |
| `Calibration.xlsm` | `34018dc1769bf0b5a67b801b27fb0a29d79819563872c4d6b1c2b81561ab4864` |
| `C0.dbmx` | `09c5bf4d4e61648618b285463424224943c43028b532ece67b2050b842eb05eb` |
| `Excel-DST.hex` | `1eda8dc6d5dfacf94ba252855e3e39e24da03e1e7c6653580d4a3d56c2501c5d` |

## Clôture locale sans matériel

Le ZIP de matrice, les logs et les rapports complémentaires/sync/readback/ECC sont référencés par SHA256 dans les preuves natives. Le fichier `QualificationClosure.json` original n'a pas été transmis. Les originaux restent sous `Test_Auto/Dataset/Generated`; exécuter la commande de rapport seul documentée dans `README_Closure.md` pour vérifier l'intégralité des liens locaux. Ne pas rejouer le HW ni effacer les preuves. Les nouveaux tests du script de clôture sont distincts des 206 tests liés à cette campagne.
