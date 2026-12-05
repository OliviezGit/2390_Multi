# Configuration du PDT MATCH pour le Dataset

## État actuel et utilisation

Le classeur `Calibration.2390_Multi.xlsm` livré dans Git contient le module VBA intégré à utiliser directement dans Excel. `Source/VBA/DatasetGenerator.bas` est sa copie textuelle versionnée pour la revue et la maintenance ; aucun import manuel ni script externe n'est nécessaire pour utiliser le classeur livré. Les commits `70a4fdd`, `813d32b` et `725732b` introduisent respectivement le contrôle de largeur à l'exécution, les listes User Enum et les listes natives MATCH. La compilation et l'exécution de la dernière version du VBA sous Excel doivent encore être confirmées. Le rapport PC-lint HW/Debug du 05/12/2026 à 23:20:28 indique aucun diagnostic pour App01, App02 et le système ; il ne constitue pas une qualification du dernier export Excel ni du banc HW.

## 1. Objet et périmètre

Procédure de mise en conformité d'un projet MATCH avec le générateur VBA `Dataset/Calibration.2390_Multi.xlsm` et l'architecture Dataset de référence BMS_MultiC. Elle couvre exclusivement la calibration, les marqueurs NvMem, la validation locale et la synchronisation des deux applications. Elle exclut le métier BMS, LIN IBS, UDS, BRBL, identification ECU et diagnostic trap (traités séparément).

- Aucun script de migration externe, aucun BSP spécifique.
- Les fichiers générés MATCH ne doivent pas être édités manuellement : modifier le PDT, exporter puis régénérer.
- Conserver les paramètres métier propres à chaque projet, sans importer ceux de BMS_MultiC.
- Cette procédure concerne le générateur actuel à deux applications App01/App02, sur deux CPU distincts.

## 2. Créer/configurer les DB

| DB | Type | Classe | Main Application | Read Only Applications | Variables structurelles |
|---|---|---|---|---|---:|
| NvParamGeneral_1 | DB_NVM | DB_NVM_PAR | App01 | App02 si besoin métier (présent sur 2390_Multi) | 3 |
| NvParamGeneral_2 | DB_NVM | DB_NVM_PAR | App02 | App01 si besoin métier (présent sur 2390_Multi) | 2 |
| RamSharedParameters | DB_RAM | DB_RAM_ECU | App01 | App02 | 6 |
| RamDatasetStatusApp02 | DB_RAM | DB_RAM_ECU | App02 | App01 | 8 |
| RamReturnValues | DB_RAM | DB_RAM_ECU | App01 | aucune | 3 |

Total : **22 variables pour deux listes NvMem, 26 pour quatre listes** (17 RAM + 1 part number + 2 marqueurs par liste).

### 2.1 Nommage des listes de calibration

| Propriétaire | Nom de base | Exemples de listes supplémentaires |
|---|---|---|
| App01 | NvParamGeneral_1 | NvParamGeneral_1_1, NvParamGeneral_1_aplifrt |
| App02 | NvParamGeneral_2 | NvParamGeneral_2_1, NvParamGeneral_2_2 |

Règle VBA : `^<baseName>(_[A-Za-z0-9_]+)?$`. Le propriétaire doit correspondre à l'application. Les listes sont ordonnées par leurs indices PDT natifs ; conserver des indices cohérents et distincts. Les deux marqueurs CRC/révision sont obligatoires dans chaque liste NvMem, y compris les listes suffixées : le C de référence enregistre et confirme chaque liste séparément. Le part number DST de 16 octets appartient à App01 uniquement. Les marqueurs de chaque liste sont distincts et ne sont pas des slots de calibration.

### 2.2 Propriétés de toutes les listes NvMem de calibration

| Libellé PDT / propriété | Valeur |
|---|---|
| SoftwareModule | SWMain |
| NvmListMode / Backup List Enabled | SINGLE / décoché |
| CRC Protection Active / NvmCrcProtectionActive | true / coché |
| RamMode | SINGLE |
| RamCrcProtectionActive | false dans la référence ; écart true toléré provisoirement sur NvParamGeneral_2 (option non exposée dans la fenêtre PDT observée) |
| ActiveDefaultDataSet | 1 |
| Load Default if param-index changed / LoadDefaultIfParamIdxChanged | true / coché |
| Load Flash set if Flash parameter index changed [DEF] / LoadFlashSetIfFlashParamIndexChanged | false / décoché |
| Load Flash set if error found [DEF] / LoadFlashSetIfErrorFound | false / décoché |
| Load Flash Set if Flash setting changed [DEF] / LoadDefaultIfFlashSettingChanged | false / décoché |

Les trois options de chargement automatique Flash sont désactivées pour reproduire le fonctionnement BMS_MultiC : le module Dataset assure la validation et l'application. Leur désactivation ne remplace pas l'implémentation du module embarqué.

Adresses NvMem de 2390_Multi (décimal) : 0, 1000, 2000, 3000 pour NvParamGeneral_1, NvParamGeneral_1_1, NvParamGeneral_2 et NvParamGeneral_2_2. Ce sont les valeurs du projet, **pas des adresses génériques imposées**. Vérifier la taille réelle, les métadonnées et l'absence de chevauchement après génération MATCH.

### 2.3 Propriétés des DB RAM

DB_RAM / DB_RAM_ECU, SWMain, SINGLE, RamCrcProtectionActive=false, ActiveDefaultDataSet=1. Les propriétaires et accès interapplications sont obligatoires pour la synchronisation ; chaque application écrit sa DB locale et lit celle de l'autre. RamReturnValues est locale à App01. Les options de chargement des DB RAM restent celles de la référence (true).

## 3. Variables à créer dans le PDT

Dans le tableau, Dimension=1 pour VAR ; pour ARR, saisir la dimension indiquée. La valeur Default Dataset [1] d'un tableau s'applique à tous les éléments. Les unités indiquées sont celles de la référence ; les variantes [custom], [-] et [PN] constatées ne sont pas un écart bloquant. Les limites symboliques peuvent apparaître sous VAR_MIN / VAR_MAX dans l'interface PDT. Les noms et types générés doivent rester conformes.

| DB | Code Description | Variable Name | Datatype | Category | Dimension | Unit | Min. | Max. | Default Dataset [1] |
|---|---|---|---|---|---:|---|---|---|---|
| NvParamGeneral_1 | Last applied DST CRC32 | CrcLastIntFlashParamStored | TUINT32 | VAR | 1 | [custom] | U32_MIN | U32_MAX | 0 |
| NvParamGeneral_1 | Last applied DST revision | RevisionLastIntFlashParamStored | TUINT32 | VAR | 1 | [custom] | U32_MIN | U32_MAX | 0 |
| NvParamGeneral_1 | DataSet PartNumber (Set by dst hex file at download) | DST_Arquus_Pn | TUINT8 | ARR | 16 | [custom] | U8_MIN | U8_MAX | 1 |
| NvParamGeneral_2 | Last applied DST CRC32 | CrcLastIntFlashParamStored | TUINT32 | VAR | 1 | [custom] | U32_MIN | U32_MAX | 0 |
| NvParamGeneral_2 | Last applied DST revision | RevisionLastIntFlashParamStored | TUINT32 | VAR | 1 | [custom] | U32_MIN | U32_MAX | 0 |
| RamSharedParameters | Local dataset validity | DatasetValid | TBOOLEAN | VAR | 1 | [-] | FALSE | TRUE | FALSE |
| RamSharedParameters | Local dataset revision | DatasetVersion | TUINT32 | VAR | 1 | [-] | U32_MIN | U32_MAX | 0 |
| RamSharedParameters | Dataset pair SHA256 bytes 0-15 | DatasetPairSHA256_1 | TUINT8 | ARR | 16 | [-] | U8_MIN | U8_MAX | 0 |
| RamSharedParameters | Dataset pair SHA256 bytes 16-31 | DatasetPairSHA256_2 | TUINT8 | ARR | 16 | [-] | U8_MIN | U8_MAX | 0 |
| RamSharedParameters | Annonce App01: 0=NONE 1=SHUTDOWN 2=WARM | DatasetLifecycleRequest | TUINT8 | VAR | 1 | [custom] | U8_MIN | U8_MAX | 0 |
| RamSharedParameters | Acquit App01 annonce App02 (0..1) | DatasetLifecycleAck | TUINT8 | VAR | 1 | [custom] | U8_MIN | U8_MAX | 0 |
| RamDatasetStatusApp02 | Local dataset validity | DatasetValid | TBOOLEAN | VAR | 1 | [-] | FALSE | TRUE | FALSE |
| RamDatasetStatusApp02 | Local dataset revision | DatasetVersion | TUINT32 | VAR | 1 | [-] | U32_MIN | U32_MAX | U32_UNDEF |
| RamDatasetStatusApp02 | Dataset pair SHA256 bytes 0-15 | DatasetPairSHA256_1 | TUINT8 | ARR | 16 | [-] | U8_MIN | U8_MAX | 0 |
| RamDatasetStatusApp02 | Dataset pair SHA256 bytes 16-31 | DatasetPairSHA256_2 | TUINT8 | ARR | 16 | [-] | U8_MIN | U8_MAX | 0 |
| RamDatasetStatusApp02 | Etat bloc App02 (EDatasetStatus) | DatasetStatus | TUINT8 | VAR | 1 | [-] | U8_MIN | U8_MAX | 0 |
| RamDatasetStatusApp02 | Etat synchro paire (EDatasetSyncState) | DatasetSyncState | TUINT8 | VAR | 1 | [-] | U8_MIN | U8_MAX | 0 |
| RamDatasetStatusApp02 | Annonce App02: 0=NONE 1=SHUTDOWN | DatasetLifecycleRequest | TUINT8 | VAR | 1 | [custom] | U8_MIN | U8_MAX | 0 |
| RamDatasetStatusApp02 | Acquit App02 annonce App01 (0..2) | DatasetLifecycleAck | TUINT8 | VAR | 1 | [custom] | U8_MIN | U8_MAX | 0 |
| RamReturnValues | Return value of the function eReadParametersIntFlash | RetValReadParameters | TINT16 | VAR | 1 | [-] | I16_MIN | I16_MAX | I16_UNDEF |
| RamReturnValues | Index (from Excel table) of the first parameter whose buffer value is invalid (0 = no invalid value) | IndexParamValueInvalid | TUINT16 | VAR | 1 | [-] | U16_MIN | U16_MAX | 0 |
| RamReturnValues | Dataset parameters copied to RAM | IntFlashParamCopied | TBOOLEAN | VAR | 1 | [-] | FALSE | TRUE | FALSE |

**Décision projet :** les quatre demi-tableaux SHA256 sont initialisés à 0 (16 octets chacun), plutôt qu'à 1 comme dans l'ancien BMS. DatasetValid=FALSE au démarrage ; aucune signature initiale ne constitue une preuve de validité. DatasetVersion App01=0, App02=U32_UNDEF. Les droits d'accès outil des marqueurs internes doivent rester en lecture seule lorsque l'architecture l'exige ; ne pas exposer leur écriture comme une calibration utilisateur.

### 3.1 Protection des marqueurs internes contre les écritures diagnostic

Dans les propriétés des variables PDT, configurer les droits d'accès Service Tool en **RO (Read Only)** pour les huit niveaux IDE_DEVELOPMENT, ENGINEERING, INTEGRATION, OEM, SERVICE, PRODUCTION, DEALER et CUSTOMER.

| DB | Variable | Accès diagnostic |
|---|---|---|
| NvParamGeneral_1 | CrcLastIntFlashParamStored | RO à tous les niveaux |
| NvParamGeneral_1 | RevisionLastIntFlashParamStored | RO à tous les niveaux |
| NvParamGeneral_1 | DST_Arquus_Pn | RO à tous les niveaux |
| NvParamGeneral_2 | CrcLastIntFlashParamStored | RO à tous les niveaux |
| NvParamGeneral_2 | RevisionLastIntFlashParamStored | RO à tous les niveaux |

Ne pas modifier les droits des paramètres métier. Cette protection concerne les écritures diagnostic, pas les écritures internes du logiciel embarqué. Ne pas confondre avec les droits de lecture interapplications de la DB.

Contrôle dans C0.dbmx : chaque élément AccessRight des cinq variables doit valoir RO. Le VBA refuse notamment le marqueur CRC accessible en écriture avec le message `u32CrcLastIntFlashParamStored must be protected from diagnostic writes.` Après modification, exporter le PDT, régénérer MATCH et relancer CreateDataset.

## 4. Définition PARAM_DATASET_ID

Créer une définition MATCH dans **les deux applications** :

| Application | Nom | Datatype | Valeur pour 2390_Multi |
|---|---|---|---:|
| App01 | PARAM_DATASET_ID | TUINT32 | 51 |
| App02 | PARAM_DATASET_ID | TUINT32 | 51 |

Après génération, les fichiers `C0_C/src/apps/App01/AUTO_CEN_TTC2390/App_DefEnu.h` et `C0_C/src/apps/App02/AUTO_CEN_TTC2390/App_DefEnu.h` doivent chacun contenir l'équivalent de :

```c
#define GU32_PARAM_DATASET_ID ((TUint32) 51)
```

Le VBA actuel recherche GU32_PARAM_DATASET_ID ; GU16_PARAM_DATASET_ID n'est pas compatible avec ce contrôle. Aligner la cellule Identification!B7 du XLSM sur 51. La valeur 51 est une décision propre à 2390_Multi, pas une constante universelle. Ne pas modifier les fichiers générés pour contourner cette vérification.

## 5. Générer et vérifier les fichiers MATCH

1. Sauvegarder le PDT, exporter `XML/C0.dbmx`, régénérer le code des applications.
2. Compiler le build matériel MATCH et vérifier l'absence d'erreurs.
3. Vérifier les définitions générées des deux applications, les DB et leurs implantations NvMem.
4. Conserver le fichier natif `C0_C/src/system/AUTO_TASKS/AppTaskCfg.c` et le MAP sous `C0_C/_debug/cen_hw/<ECU_TYPE>/<ECU_TYPE>.map`. Le générateur exige un seul MAP matériel valide ; supprimer les ambiguïtés de build.
5. Le produit est détecté depuis le nom du dossier racine du projet. Le calculateur est détecté à partir du package hardware MATCH dans le MAP, et non d'une constante Excel. La configuration CPU source et les régions applicatives liées dans le MAP doivent concorder.
6. Pour 2390_Multi, la configuration observée est :

| Application | CPU | Région application | FDS candidat | Adresse | Taille secteur |
|---|---:|---|---|---|---|
| App01 | 0 | pflash_app0 | pflash_fds0 | 0x802FC000 | 16 Kio |
| App02 | 2 | pflash_app2 | pflash_fds2 | 0x808FC000 | 16 Kio |

Ces adresses sont lues dans le MAP ; ne pas les coder en dur dans le VBA. La convention retenue est FDS par emplacement applicatif ; le code embarqué doit respecter cette convention. Le bloc Dataset actuel fait 4096 octets, distinct de la capacité totale du secteur FDS.

## 6. Vérification du classeur XLSM

1. Ouvrir `Dataset/Calibration.2390_Multi.xlsm` dans Excel, activer les macros et compiler VBAProject (Alt+F11, Débogage > Compiler).
2. Contrôler Identification : product=2390_Multi, ECU_TYPE=TTC2390, CPU et FDS des deux applications conformes au MAP.
3. Renseigner la révision et vérifier PARAM_DATASET_ID=51 dans B7.
4. Cliquer sur CreateDataset ; vérifier l'import des quatre listes NvMem et les données de calibration, les valeurs par défaut et limites, les signatures de schéma/pairage et l'absence de doublons des marqueurs.
5. Vérifier `Dataset/Output/DST.2390_Multi.hex` : checksum Intel HEX, deux blocs aux bonnes adresses, aucun chevauchement avec MSW, aucun octet hors des plages prévues.
6. CreateDataset exporte également `Dataset/Output/DatasetCalibration_App01.c` et `Dataset/Output/DatasetCalibration_App02.c`, avec le même schéma PDT validé que le DST. Copier chaque fichier vers `C0_C/src/apps/App01/Dataset/DatasetCalibration.c` ou `C0_C/src/apps/App02/Dataset/DatasetCalibration.c` respectivement. Les boutons CopyApp01Mapping et CopyApp02Mapping restent disponibles. Contrôler les adresses, les variables et la compatibilité avec le module embarqué avant intégration.
7. Le MSW doit être construit à partir du build matériel natif et ne doit pas recouvrir les FDS. Ne pas supposer que sa génération automatique depuis le XLSM est déjà implémentée.

La génération DST/MSW complète, le mapping C, le portage du module Dataset, la synchronisation à l'exécution et les essais PC/banc sont des validations distinctes. Ne pas programmer un nouveau DST sur le calculateur avant validation de sa compatibilité avec le logiciel embarqué.

### 6.1 Compatibilité des types PDT — fonctionnement actuel

Le VBA traite les 15 types natifs MATCH ainsi que les User Enum fondées sur les types entiers compatibles. Il résout les définitions `EnumDefinition` / `EnumValue` du PDT et les confronte au header C généré de l'application propriétaire. Il ne faut pas remplacer les types métier par des entiers.

La feuille `Enums` contient les symboles et valeurs des User Enum et des types natifs TBOOLEAN et TBIT2 à TBIT7. Les constantes natives proviennent de `MatchInfo/Datatypes` dans `C0.dbmx`, y compris BI2_ON. Les listes déroulantes proposent les symboles et les valeurs numériques autorisées, sans doublons numériques, en respectant les bornes PDT et les domaines discrets. La validation Excel reste stricte (xlValidAlertStop). Par exemple BI2_ERROR et 2 sont tous deux acceptés si les bornes PDT les autorisent. Les alias et les domaines non contigus des User Enum sont pris en compte. Les listes sont actualisées par CreateDataset ou par la macro RefreshEnums ; RefreshUserEnums reste un alias de compatibilité. Les valeurs existantes sont conservées si elles restent compatibles.

Le classeur livré contient déjà ce VBA : aucun import du BAS n'est requis. La compilation et l'exécution de cette dernière version sous Excel restent à confirmer.

### 6.2 Audit du contrat VBA / C (types MATCH)

Audit statique du lecteur de référence BMS_MultiC au commit [4b1afc8](https://github.com/OliviezGit/BMS_MultiC/commit/4b1afc8443086b589656504229be726897adf97b), fichiers App01/App02 Dataset/ReadParametersIntFlash.c et .h (identiques), et des headers MATCH de 2390_Multi au commit 5e666a7.

| Types natifs EVarTyp | Taille native utilisée par le lecteur C | Encodage DST |
|---|---:|---|
| TBOOLEAN, TBIT2 à TBIT7, TCHAR, TINT8, TUINT8 | 1 | slot U32 little endian |
| TINT16, TUINT16 | 2 | slot U32 little endian |
| TINT32, TUINT32, TFLOAT32 | 4 | slot U32 little endian |

Les 15 types natifs EVarTyp (0..14) sont déjà traités par u8DatasetValueSize, eDatasetCheckValue et vDatasetWriteValue. Les entiers signés sont étendus sur 32 bits, les F32 conservent leurs bits IEEE 754 (NaN/inf rejetés). TCHAR : le lecteur admet -127..127, tandis que les constantes PDT CH_MIN/CH_MAX observées valent 0/127 ; appliquer les bornes PDT et vérifier la représentation cible. Les typedefs 64 bits existent dans ItfTypes.h mais leur disponibilité dans le PDT calibration n'est pas établie ; ne pas tronquer de valeurs 64 bits dans le format v2.

Le format BMSD v2 est conservé : 4096 octets, en-tête de 96 octets, 1000 slots maximum de 4 octets. VAR = un slot ; ARR = un slot par élément.

Énumérations personnalisées : le PDT définit leur Datatype et leurs EnumValue, tandis que le header généré déclare de vrais types C enum. Les mappings contiennent le domaine discret autorisé, un callback d'écriture typé et la taille native réelle du champ C (`u32NativeSize`, obtenue par `sizeof`). Le lecteur compare cette taille à celle du type MATCH avant d'accepter les valeurs. Il valide également l'appartenance au domaine discret avant publication ou écriture. Les anciens typedef TDatasetSlotSize et assertions de compilation ont été supprimés ; le contrôle est effectué à l'exécution. L'empreinte de schéma couvre les définitions d'enum personnalisées. Le format physique BMSD v2 est inchangé.

Validation restant à confirmer : exécution de la dernière version Excel, cas limites et incompatibilités de largeur PC/HW, cohérence des empreintes et absence de modification RAM lors d'un rejet. Le portage C et VBA est intégré ; le rapport PC-lint sans diagnostic ne remplace pas ces essais.

## 7. Checklist de conformité

- [ ] Les deux applications possèdent les variables structurelles : 18 + 2 par liste NvMem, soit 26 pour quatre listes.
- [ ] Les listes de calibration appartiennent aux bons propriétaires, avec deux marqueurs propres à chaque liste.
- [ ] Les CRC NvMem sont actifs et les trois options Load Flash désactivées sur toutes les listes de calibration.
- [ ] Les droits de lecture interapplications des deux DB de synchronisation sont corrects.
- [ ] Les quatre tableaux SHA256 font 16 octets chacun et démarrent à 0.
- [ ] DatasetValid démarre à FALSE sur les deux applications.
- [ ] Les marqueurs NvMem internes sont RO pour les huit niveaux d'accès diagnostic.
- [ ] Les deux GU32_PARAM_DATASET_ID sont générés et identiques à Identification!B7.
- [ ] Le code MATCH est régénéré, compilé, avec adresses NvMem contrôlées.
- [ ] AppTaskCfg.c et MAP concordent ; les régions FDS sont valides et non chevauchantes.
- [ ] Le VBA compile et génère le DST correctement ; les mappings C sont vérifiés.
- [ ] Le module Dataset embarqué est intégré et validé avant programmation/essais.

## 8. Historique — état initial de référence (2026-12-05)

Cette section conserve les constats de l'audit initial ; les écarts GU16, droits RO et marqueurs ont été corrigés depuis. Ne pas utiliser cet historique comme instruction de configuration actuelle.

- Projet : commit [0c20444](https://github.com/OliviezGit/2390_Multi/commit/0c20444b671c88324d2078d18127009adaa4eb84), export [C0.dbmx](https://github.com/OliviezGit/2390_Multi/blob/0c20444b671c88324d2078d18127009adaa4eb84/XML/C0.dbmx), blob `8195c721d8870e08f4bb09367b213e6e55adc15b`.
- Référence BMS_MultiC : `XML/C0.dbmx`, blob `6894a2b067f9a2c87b68df5284231a97d500291a`.
- Comparaison des 22 variables (nom, type, catégorie, dimension, limites, valeur initiale, code généré attendu) : aucun écart détecté dans le périmètre contrôlé.
- Définitions générées observées :
  - App01 : `#define GU16_PARAM_DATASET_ID                                           ((TUint16) 51)                  //!<`
  - App02 : `#define GU16_PARAM_DATASET_ID                                           ((TUint16) 51)                  //!<`
- Affectations observées : App01 → CPU0, App02 → CPU2.
- Régions FDS observées : pflash_fds0 0x00000000802fc000 0x0000000000004000 ; pflash_fds2 0x00000000808fc000 0x0000000000004000.
- Le CRC RAM interne de NvParamGeneral_2 est toléré provisoirement ; la compatibilité des accès générés doit être confirmée lors du portage C.
- L'état du XLSM et la compilation/exécution VBA sous Excel ne sont pas revalidés par cette rédaction. Aucun test matériel ni programmation n'est effectué.

## 9. Audit de portabilité V_01_04 (2026-12-05)

Source : archive V_01_04.zip fournie par l'utilisateur, 849 entrées ; build/_MakeSetupEcu.mak, app/ld/Mapping.ld, app/ld/TaskCfg.ld, dist/ld/BspMemory.ld et BspMemoryFlashApp.ld de chaque cible.

| ECU | CPU applicatifs | FDS valides calculés depuis le linker |
|---|---|---|
| TTC2038 | 0..1 | 801FC000, 804FC000 |
| TTC2310 / TTC2380 / TTC2385 | 0..2 | 802FC000, 804FC000, 805FC000 |
| TTC2390 | 0..5 | 802FC000, 805FC000, 808FC000, 80BFC000, 80EFC000, 80FFC000 |

TTC2066, TTC2068, TTC2740, TTC2785 et VOL144 sont déclarés dans _MakeSetupEcu.mak mais les packages correspondants ne sont pas fournis. Ne pas extrapoler leur implantation. Les FDS font 0x4000 octets, en fin de banque physique ; TASKCFG occupe les 0x4000 octets précédents. Des régions FDS fictives sont déclarées même pour des banques de longueur nulle : vérifier la containment dans une banque valide du MAP, et le placement de l'application. Ne jamais programmer une adresse issue d'une banque inexistante.

### Correction de la règle des marqueurs par liste (remplace toute règle antérieure par application)

Le code Dataset.c/Dataset.h de BMS_MultiC 4b1afc8 utilise TDatasetListCfg.ptList, pu32StoredCrc, pu32StoredRevision et u16Count pour chaque liste. vDatasetMapList écrit les valeurs et marqueurs dans la même liste ; eDatasetLoadParameters confirme la requête MATCH avant de passer à la suivante. Partager des marqueurs entre listes peut faire sauter une liste après interruption. Conserver cette architecture sans refonte.

| DB | Variables supplémentaires | Type | Défaut | Accès |
|---|---|---|---|---|
| NvParamGeneral_1_1 | CrcLastIntFlashParamStored, RevisionLastIntFlashParamStored | TUINT32 VAR dimension 1 | 0 | RO tous niveaux |
| NvParamGeneral_2_2 | CrcLastIntFlashParamStored, RevisionLastIntFlashParamStored | TUINT32 VAR dimension 1 | 0 | RO tous niveaux |

Total 26 variables pour quatre listes. Le VBA doit exclure les marqueurs CRC/révision des slots de calibration et générer un TDatasetListCfg par liste avec ses propres pointeurs. Une seule occurrence DST_Arquus_Pn dans App01.

### Contrat commun

- Aucun changement des BSP, headers natifs, linker ou ordonnanceur généré MATCH.
- Détecter le calculateur, le placement CPU et les régions FDS depuis les artefacts du build réel ; refuser les placements ambigus et deux blocs dans le même FDS.
- Séparer l'identifiant logique du bloc (App01=0, App02=1 dans le format v2) du CPU physique et de son adresse FDS.
- Générer les mappings C, tailles natives vérifiées, bornes et valeurs d'enum autorisées. Les 15 types EVarTyp sont supportés par le lecteur de référence ; ne pas tronquer les types non supportés.
- Adapter la récupération des traps ECC à l'affectation CPU/FDS réelle ; les masques historiques CPU0/CPU1 du BMS ne couvrent pas App02 sur CPU2. Le diagnostic UDS/trap complet reste hors périmètre PDT calibration ; ne pas lire un secteur physiquement effacé sans stratégie de récupération validée.
- Utiliser les interfaces natives eCoreDbStoreList, eCoreNvmServerStatus, eCoreDbSyncList et eCoreDbSyncListStatusGet ; conserver confirmation de requête et séquence de publication après validation complète.
- Vérifier le temps de cycle et les délais de synchronisation/shutdown pour chaque projet ; ne pas supposer 10 ms pour toutes les variantes.
- Vérifier les HEX MSW/DST sans chevauchement ni accès à une banque absente.
- Portabilité statique du layout confirmée sur cinq packages ; aucune compilation ni essai matériel multi-cible réalisé. Le portage du classeur et du C applicatif a été intégré ultérieurement ; la qualification multi-cible reste ouverte.

Historique de l'audit initial : 06c4ad8, export C0.dbmx 8195c721. Les droits RW et définitions GU16 alors constatés sont corrigés dans l'état PDT décrit en section 10.

## 10. Mise à jour du générateur XLSM et du contrat C (2026-12-05)

- PDT contrôlé au commit `b5833db`: les quatre listes possèdent leurs huit marqueurs U32 RO, les 26 variables structurelles sont présentes et les deux `GU32_PARAM_DATASET_ID` valent 51. Aucun changement de BSP ni de PDT n'est demandé. Conserver `RamCrcProtectionActive` telle que générée ; qualifier les deux configurations sur cible.
- `Calibration.2390_Multi.xlsm` contient le module `DatasetGenerator` mis à jour ; sa source identique est versionnée dans `Dataset/Source/VBA/DatasetGenerator.bas`. Les 15 types natifs existants sont conservés. Les enums sont résolues par `EnumDefinition`/`EnumValue` et confrontées au typedef C et aux valeurs du header de l'application propriétaire. Les définitions identiques répétées sont acceptées ; les définitions contradictoires non résolues sont refusées. Les bornes, valeurs symboliques et membres autorisés sont vérifiés avant export. Les expressions C d'enum non numériques ne sont pas encore prises en charge.
- Le bouton CreateDataset propose une reconstruction des feuilles App01/App02 si le layout, le type ou l'UUID diffère du PDT. Il conserve les valeurs des identités inchangées, emploie les défauts PDT pour les nouvelles lignes, puis s'arrête pour permettre une revue. Cliquer une seconde fois après revue pour générer le HEX. B7 a été actualisé à 51. Le format physique BMSD v2 et les protections du classeur sont conservés. La valeur de format interne du classeur reste 1 (contrat antérieur), distincte de la version 2 écrite dans l'en-tête BMSD.
- Les mappings générés contiennent la taille native réelle de chaque champ (`u32NativeSize`), les mots autorisés pour chaque User Enum et un callback d'écriture typé. Le lecteur embarqué vérifie la largeur et le domaine avant publication ; `vDatasetMapList` utilise `vDatasetWriteConfiguredValue`. Aucun typedef d'assertion de taille ni directive PC-lint applicative n'est généré. Les mappings BMSD v1 historiques ne doivent pas être utilisés.
- Le classeur livré et le BAS versionné sont synchronisés. Aucun import manuel n'est requis. La compilation et l'exécution du VBA de la dernière version sous Excel restent à confirmer, ainsi que les essais matériels avant programmation d'un nouveau DST.

## 11. Export automatique des mappings C

`CreateDataset` génère `DST.<projet>.hex`, `DatasetCalibration_App01.c` et `DatasetCalibration_App02.c` dans `Dataset/Output/` (ou dans le dossier du DST si une destination personnalisée est utilisée). Les deux mappings sont préparés à partir du même instantané PDT que le HEX et utilisent la même fonction de rendu que les boutons de copie. Les fichiers sont remplacés individuellement après écriture complète, sans suffixe de version. En cas d'erreur d'écriture, ne pas utiliser les sorties partielles : relancer une génération complète. La compilation et l'exécution VBA sous Excel restent à vérifier.

## 12. Portage applicatif C — 2390_Multi

Les fichiers `Dataset/Output/DatasetCalibration_App01.c` et `_App02.c` sont copies sans modification dans `C0_C/src/apps/App01/Dataset/DatasetCalibration.c` et `App02/Dataset/DatasetCalibration.c`. Les deux applications compilent chacune une copie identique du lecteur et des fonctions communes de BMS_MultiC (`4b1afc8`), adaptees au contrat BMSD v2 et aux callbacks des enums. Le code `AppCode.c` appelle les hooks aux phases MATCH natives et bloque le metier tant que la paire n'est pas valide et les listes confirmees. Les retours de lecture et la premiere ligne Excel invalide alimentent `RamReturnValues` d'App01. Les timeouts utilisent la periode de tache native.

Aucune dependance au BRBL, UDS, DM1 BMS ou au BSP TTC2038 n'est introduite. Le CPU local est lu depuis `gApp_tCfg` ; seul le CPU d'App02 configure dans `DATASET_PEER_CPU` verrouille le bloc distant. Les autres CPU ne sont pas attribues a App02. Le premier trap et son reset ne sont pas evites. Le record est conserve pour le debugger ; aucun DID de trap n'est ajoute. Le cycle K15 et ses acquittements sont conserves ; le soft reset UDS coordonne n'est pas expose dans ce projet.

Le portage conserve les ecritures de listes et la confirmation de requete NvMem de la reference. La compatibilite de `RamCrcProtectionActive=true` doit etre qualifiee sur cible, sans modifier manuellement le code genere. La compilation MATCH et les tests banc sont obligatoires avant programmation. Les anciens HEX/MAP/ELF ne prouvent pas la compilation de ce nouveau code.

## 13. Correction PC-lint 9.00L

Les directives PC-lint applicatives ont ete retirees. Les anciens typedef d'assertion de taille ont été remplacés par des métadonnées de taille contrôlées à l'exécution ; les structures natives de trap sont conservées et utilisées par App01. L'analyse utilise exclusivement les regles natives MATCH, sans suppression locale ou globale ajoutee pour rendre le rapport vierge. Les diagnostics restants doivent etre examines, pas interpretes comme une validation Safety. Les mappings Output et applicatifs restent synchronises. La source VBA et le module embarqué livrés ne génèrent aucune directive PC-lint. Seuls MATCH et ses configurations natives définissent les règles Lint. Le rapport HW/Debug du 05/12/2026 à 23:20:28 ne signale aucun diagnostic (App01, App02, système).

## 14. Diagnostic Dataset natif (PDT abf2eac)

App01 pilote les 17 DM des quatre blocs ERR par symboles MATCH, sans SPN en dur. App02 publie ses etats existants. Les erreurs de retour et timeouts sont surveilles meme avant autorisation; App02 conserve la cause initiale timeout/version apres perte. Le trap local utilise la partition MATCH; la partition distante est actuellement CPU2 d'apres App02/App_Cfg.c et doit etre revalidee lors d'un changement de cible. Un trap d'un autre CPU n'est pas attribue a App02. Le premier trap physique reste possible. Aucun DID ni BRBL specifique BMS n'est ajoute.

Relectures statiques : interfaces PDT (17 symboles, 4 objets), format BMSD v2 et types, stockage par liste et confirmation native, transitions de synchronisation et publication des defauts. Qualification encore requise : RAM CRC active, interruption NvMem/Fast K15 et banc DM1. DST-REQ-51/52 restent ouvertes pour TTC2390 jusqu'aux preuves HW sur l'image concernee ; les essais TTC2038 ne sont pas transferables. Voir [la conception ECC](../docs/Design_Trap_ECC_FDS.md) et [les exigences](../Test_Auto/Dataset/Dataset_Requirements.md).

## 15. Correction des causes PC-lint sans suppression

Les interfaces Dataset.h sont specialisees comme BMS_MultiC : aucune API trap dans App02. App01 conserve les structures natives MATCH du trap et utilise leur type, CPU et classe pour classifier le verrou ; le resultat de lecture sert au controle de lecture unique. Le type EDatasetSyncState est utilise pour la reception et une valeur distante hors domaine devient INVALID. Les champs PN de configuration inutilises sont retires ; le PN reste un parametre de calibration ordinaire (aucun DID F182 implemente). Les assertions typedef de taille sont remplacees par sizeof du champ C dans la metadata effectivement verifiee par le lecteur avant publication ou ecriture ; les elements de tableau utilisent sizeof(element[0]). La source BAS et le module VBA embarqué dans le XLSM sont synchronisés depuis les commits 813d32b et 725732b. Aucun import manuel n'est nécessaire. Aucun changement du format HEX ni des signatures. Aucun ajout de directive Lint, seule la configuration MATCH est autorisee. Relancer Lint et les builds PC/HW après toute modification ou régénération des mappings. La qualification HW reste ouverte.
