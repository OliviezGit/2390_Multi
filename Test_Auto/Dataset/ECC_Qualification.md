# TTC2038 — Bilan de qualification ECC / DST (2026-12-03)

> Résultats historiques BMS_MultiC sur TTC2038 uniquement. Ils ne qualifient pas
> TTC2390 ni l'image actuelle : DST-REQ-51 et DST-REQ-52 restent ouvertes pour
> cette cible jusqu'à la disponibilité de preuves matérielles associées à l'image.

Classification : **BENCH_ONLY — qualification fonctionnelle**, non homologation Safety.
Logiciel embarqué inchangé par les scripts de vérification. La qualification
vise la récupération après trap, non une prévention du premier trap. La note
de conception `docs/Design_Trap_ECC_FDS.md` décrit les choix initiaux ;
les verdicts ci-dessous remplacent ses anciens états de campagne.

## Configuration de référence

- MSW SHA256 : `ec4994a693c76d2e8a88bb2a60cd6323d0a863261d45e79c9ca59590af77c57b`.
- ELF SHA256 : `1d76598378953d35ac8b00cb4d7c732b680475b4981a465cb3463d97b6802ce5`.
- Excel DST SHA256 : `1eda8dc6d5dfacf94ba252855e3e39e24da03e1e7c6653580d4a3d56c2501c5d`.
- DST (Default Setting), image normalisée des deux secteurs complets :
  `03bf7ed8685524f3687048c3fa6405a166b5210aab1695e8f662fc291d79acec`.
- FDR local `Brbl/TTC_2038_Flash_Driver_Celestial-5.0.2.hex`,
  SHA256 `a7151e787133cfc42aed110f10118bd05e5d0d351b5c906a1cad8f88f8b190e2`.
- CAN 500 kbit/s ; TX 18DA1AF4, RX 18DAF41A ; HURTM K30/R1 et K15/R2.
- Les rapports sont conservés dans Generated/Results ; aucun secret BRBL
  n'est ajouté au dépôt. Le FDR provient du paquet bootloader courant.

## Résultats fonctionnels observés

| Essai | Verdict | Preuve |
|---|---|---|
| B1 FDS0 effacée | PASS fonctionnel / REVIEW resets | HW-20261203-203044-769930.json : mask 1, CPU0, C4/T6, DM1 9001/9088 |
| B2 FDS1 effacée | PASS fonctionnel / REVIEW resets | HW-20261203-203838-359638.json : mask 2, CPU1, C4/T6, DM1 9009/9089 |
| B3 FDS0+FDS1 effacées | PASS fonctionnel / REVIEW resets | Même rapport, mask 1, CPU0 ; FDS1 non vérifiée, pas de diagnostic CPU1 exigé |
| B4a Soft Reset 11 03 | PASS fonctionnel | HW-20261203-205640-527830.json : phases des deux apps et record FD10 conservés |
| B4b Fast K15 | PASS sur réévaluation | Rapport précédent + ecc-review-20261203-210717-710653.json : 2 DM1 vides transitoires puis 2 conformes ; 2,715 s CPU0 / 2,738 s CPU1 |
| B5 K30 OFF/ON | PASS fonctionnel / REVIEW resets | HW-20261203-205640-527830.json : nouveau record R_OKAY et mode dégradé |
| B6 récupération DST UDS autonome | PASS | RecoveryUDS-20261203-213856-039781.json : F518, 61/62, FDR, FDS0/FDS1, 31 FF01, 11 01 |
| B7 retour nominal | PASS | Même rapport : F180/F181/F182 conformes, FD10 mask 0 / R_EMPTY, DM1 vides, 74 trames métier, aucune erreur CAN |
| B8 FD10 en lecture seule | PASS niveau testé | ecc-review-20261203-210717-710653.json : après authentification applicative 0D/0E, 2E FD10 rejeté NRC33, données inchangées ; tous les autres niveaux non essayés |
| B9 stabilité 60 s | PASS fonctionnel | Rapports B1/B2/B3 : 60 DM1 conformes, pas de CAN métier ni erreur CAN pendant les fenêtres |

La fenêtre d'activation DM1 de 5 s du B4b est une tolérance de test issue
des observations, pas une exigence Safety ni un FTTI approuvé.
Les verdicts originaux ne sont pas écrasés par la réévaluation hors ligne.

SHA256 des rapports de référence :

```
HW-20261203-203044-769930.json  a09a544f40821c3923b39415e843b9380f666bee00225fdab2ab511833208444
HW-20261203-203838-359638.json  6bf7a785408054e4db80fc75ef4ea6aa8d7d23ee4fde159c5bbb0177bbf72b18
HW-20261203-205640-527830.json  74801c07a1d5ed714e311aa45c348cb1c7c53b85eebd97d3f617e0490d9a1e0a
HW-20261203-205640-527830.ecc-review-20261203-210717-710653.json  a387a630e577ec66f0e3a7fd209bd98ec8117c387df94039f8f4cf817be8f321
RecoveryUDS-20261203-213856-039781.json  32ffc2b5e24eb93850ed6521ecad1a43a7b70649a34b4f450b47129461f1dc32
```

## B6-R — Vérification exhaustive du contenu FLASH

**PASS sur banc** — RecoveryReadback-20261203-214916-645530.json, SHA256
`3c692a78b0adba58c15062bd7b32b79c7bef39031210fa442c79a19b1a235668`.
32 768 octets lus, zéro différence, deux SHA256 identiques, aucun FDR,
aucun effacement, retour nominal PASS. Le téléchargement positif seul
ne constitue pas une comparaison physique octet par octet. Utiliser le nouveau mode
`--verify-dst-flash-uds`, sans `--program`, sur le rapport B6 réussi.
Le bootloader doit répondre à RequestUpload 35, TransferData 36 et
RequestTransferExit 37 (TTControl D-TTCSW-G-20-006, §8.10 à 8.12).
Ne pas charger de FDR pour la lecture. Aucun effacement ni téléchargement.
Comparer les deux secteurs 16 Kio ; deux SHA256 identiques et zéro différence
sur 32 768 octets, puis nominal après reset. Refus UDS : preuve non obtenue,
aucun contournement des droits ni reprogrammation. Ce contrôle porte sur le
DST persistant ; il ne constitue pas une relecture intégrale du MSW.

## B1/B2/B3/B5 — Comptage exact des resets

**NOT_MEASURED.** Un record DIE consommé après redémarrage, l'absence de
perte de CAN pendant 60 s et les échantillons STATE.RESET ne prouvent pas
le nombre physique de resets. Ne pas déduire ce nombre de FD10 : l'API
MATCH consomme le record et le verrou est volatil.

Pour lever la réserve :
1. Choisir avec TTControl un point de mesure ou une trace passive
   documentée couvrant **tous** les resets MCU concernés (y compris les
   resets internes watchdog/SMU). Un simple signal externe de reset
   n'est suffisant que si cette couverture est démontrée.
2. Qualifier la mesure sur démarrage nominal et resets connus. Synchroniser
   K30, K15, trace de reset et CAN ; ne pas utiliser de breakpoint,
   d'attache qui modifie le démarrage ou de code de comptage additionnel.
3. Rejouer B1/B2/B3 et B5 sur le banc sacrifiable, capture continue depuis
   avant K30 ON jusqu'à la fin des 60 s. Séparer le démarrage initial du
   reset supplémentaire et documenter toute perte de capture.
4. Critère de conception : au plus un reset supplémentaire par tentative
   de démarrage, mode dégradé stable, bon FD10/DM1 et métier inhibé.
   Captures complètes et résultats nécessaires à tout PASS physique.

Le banc actuel ne fournit pas cette mesure indépendante. Aucune valeur
de compteur, fréquence, cause ou nombre de resets n'est inventée.

## Revue Safety — à faire approuver

Références : MATCH User Manual 2025b SP1, §1.6.3 (lockstep) et
§4.9.6 (FLASH FDS) ; MATCH Safety Manual 2025b, §A.5.5,
TTC2030.DM.01 (diagnostics TTC2038). Vérifier aussi les Safety Manuals
TTControl exacts du matériel et de sa version de bootloader.

| Sujet | État / preuve manquante |
|---|---|
| Premier trap inévitable | Conception réactive. FTTI, sorties sûres pendant reset et démarrage à démontrer avec les exigences du véhicule. |
| Attribution DIE | Classe 4/TIN6 asynchrone ; DEADD non probant. Un DIE RAM peut poser le verrou FDS. Revue d'attribution et défauts non FDS requise. L'origine SYS observée sur CPU1 ne doit pas être filtrée arbitrairement. |
| DTC | 9088/9089 identifient le DIE du cœur et 9001/9009 la conséquence Dataset. Ne pas déclarer la couverture de 1013 CORE/1014 MEM sans vérifier les mécanismes natifs configurés. |
| Métier inhibé | CAN métier absent et état dégradé observés. Ne démontre pas à lui seul l'état sûr de toutes les sorties physiques. Essais de sorties/actuateurs et FTTI requis. |
| Pré-start | Défaut systématique avant eAppPreStart hors périmètre. Consommation anticipée du record et pannes répétées hors FDS à évaluer. |
| Redémarrages | Comptage physique non mesuré, voir ci-dessus. |
| Interruption de programmation | Secteur effacé physiquement démontré. Coupure pendant une écriture active et corruption partielle distinctes, à tester avec preuve de l'activité réelle. |
| FD10 | Protection au niveau d'accès testé ; configuration générée RO à auditer pour tous les niveaux ; pas de PASS runtime tous niveaux. |
| Configuration / traçabilité | Confirmer matériel, logiciel, bootloader/FDR et exigences projet, analyse de risques, indépendance de la revue, traçabilité des résultats. |

Aucun changement des mécanismes ECC/SMU/watchdog, BSP, linker ni ajout de
NvMem n'est demandé. Les observations fonctionnelles ne sont pas une
déclaration ASIL/SIL ou une autorisation de mise en service. Les critères
Safety et le verdict final doivent être approuvés par le responsable
Safety du projet avec les mesures manquantes.
