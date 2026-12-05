# Conception — récupération après trap ECC lors de la lecture Dataset

Adaptation de la note `docs/Design_Trap_ECC_FDS.md` de BMS_MultiC. Le mécanisme est
réactif : il ne prévient ni le premier trap ni un éventuel reset. Son comportement
doit être qualifié sur chaque cible et chaque image ; les essais TTC2038 de référence
ne constituent pas une preuve pour TTC2390.

## Principe et limites

Un accès CPU à une PFlash physiquement effacée peut provoquer un trap ECC avant que
le lecteur Dataset puisse reconnaître un bloc absent. App01 lit une fois le record
MATCH en `eAppPreStart`, avant ses lectures Dataset. L'API `eCoreGetEcuTrapInfo`
efface ce record lors de la lecture ; elle n'est disponible qu'en HW. En PC,
`vDatasetAppTrapCheck` applique `R_EMPTY`.

Si MATCH retourne `R_OKAY` avec un type détaillé autre que `TRAP_TYPE_NONE` ou
`TRAP_TYPE_UNKNOWN` et un trap `E_TTC_TRAP_C4_T6_DIE`, App01 classe le CPU :

| CPU du record | Action |
|---|---|
| Partition locale `gApp_tCfg.tSetting.u8Partition` | Verrou logique FDS0 : App01 ne lit pas son bloc et signale `DATASET_READ_ERROR`. |
| CPU d'App02 configuré par `DATASET_PEER_CPU` | Verrou logique FDS1 : App01 ne publie pas de candidat ; App02 ne lance pas sa lecture. |
| Autre CPU | Aucun verrou Dataset. |

FDS0 et FDS1 désignent ici les **propriétaires logiques** App01 et App02, pas
nécessairement les numéros physiques des secteurs. Pour ce projet, vérifier
`DATASET_PEER_CPU` avec `App02/AUTO_CEN_<cible>/App_Cfg.c` à chaque changement
de cible ou de placement. Les adresses de lecture viennent des mappings de
calibration générés depuis le projet ; elles ne sont pas un contrat générique.

`R_EMPTY`, un autre trap, un record sans détails ou une erreur de lecture du record
ne pose pas de nouveau verrou. L'origine du trap est conservée mais n'est pas un
critère. Un DIE non lié au Dataset sur un CPU applicatif peut donc aussi inhiber
le Dataset : attribution à analyser pour la cible. Un trap systématique avant
`eAppPreStart`, ou un record consommé avant cet appel, n'est pas résolu par ce
mécanisme.

## Persistance et diagnostic

Les verrous et le record sont en RAM statique App01. Ils ne sont pas effacés par
le code Dataset pendant un Soft Reset ou Fast K15 ; leur conservation effective
par MATCH doit être vérifiée sur cible. Un nouveau démarrage C initialise les
variables et le record MATCH peut réarmer un verrou. Aucun `.noinit`, stockage
NvMem supplémentaire, changement BSP, linker ou désactivation ECC/SMU/watchdog
n'est introduit.

Le résultat de lecture et le dernier record valide sont conservés pour le debugger.
Ce projet ne fournit pas le DID 0xFD10 de BMS_MultiC. Les défauts trap et Dataset
sont publiés par les objets ERR natifs configurés dans App01 ; leurs identifiants
diagnostic dépendent du PDT du projet.

## Vérification requise

DST-REQ-51 et DST-REQ-52 restent **ouvertes pour TTC2390 et l'image actuelle**.
Avant toute conclusion, obtenir sur banc autorisé des preuves identifiées par les
empreintes matériel, logiciel, bootloader et Dataset :

- lecture nominale et secteurs physiquement effacés séparément puis ensemble ;
- cause, CPU, inhibition des lectures et des fonctions dépendantes, disponibilité
  du diagnostic et stabilité en mode dégradé ;
- Soft Reset, Fast K15, K30 et récupération après reprogrammation autorisée ;
- mesure indépendante des resets si leur nombre constitue un critère d'acceptation ;
- analyse des DIE non FDS, des traps avant pré-start et des erreurs de lecture du record.

Les critères Safety, les sorties physiques et les délais applicables nécessitent
une validation distincte. Ne pas déduire une qualification matérielle d'une
compilation, d'un lint, d'une simulation PC ou d'essais réalisés sur TTC2038.
