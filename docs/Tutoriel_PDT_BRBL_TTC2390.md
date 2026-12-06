# Tutoriel PDT MATCH et BRBL pour 2390_Multi

Ce guide décrit les modifications PDT pour publier dans App01 l'identification lue depuis le BRBL TTC2390. Dans l'export local inspecté, App01 contient déjà l'instance PtcUds sur CAN0. La base Ram_ReleaseInfo de la capture existe dans le projet de référence BMS_MultiC et n'apparaît pas dans l'export XML actuel de 2390_Multi. Si elle est déjà visible dans le PDT ouvert, compare les champs avant de créer quoi que ce soit, puis vérifie que le prochain export la contient.

## 1. Vérifier PtcUds et le bus de diagnostic

Dans le PDT, ouvre 2390_Multi, ECU C0, App01, module SWMain, puis l'instance **PtcUds**. Laisse l'instance active sur CAN0, avec les buffers CAN0 d'émission et de réception du projet et les identifiants étendus. L'export actuel indique le mode UDS_FIX_REQ et les buffers CBUS0_HWBUF_SND0 et CBUS0_HWBUF_RCV0.

| Trafic vu depuis le calculateur | Identifiant du profil BRBL |
|---|---|
| RX physique, testeur vers ECU | 0x18DA11F4 |
| TX physique, ECU vers testeur | 0x18DAF411 |
| RX fonctionnel, testeur vers ECU | 0x18DB11F4 |

Dans le fichier généré Cfg_PtcUds.c, les préfixes physique et fonctionnel sont respectivement 0x18DA et 0x18DB. Les octets configurés sont Phys TA 0xF4, SA 0x11, RA 0x22 et Func TA 0xF4, SA 0x33, RA 0x22. Ces champs MATCH ont leurs propres rôles. Vérifie les identifiants effectifs avec la configuration native de l'instance et une trace CAN avant de modifier les champs PDT. La présence des octets dans le fichier généré ne confirme pas à elle seule les trois identifiants sur le bus. Le profil BRBL utilise CAN0, des trames étendues, CAN classique et l'adressage dynamique. Vérifie le débit et les adresses effectives du banc.

## 2. Créer ou compléter Ram_ReleaseInfo dans App01

Dans le PDT, crée une liste RAM appelée **Ram_ReleaseInfo** si elle est absente. Reprends les propriétés de la référence BMS ci-dessous avec un indice de liste libre dans 2390_Multi.

| Propriété | Valeur |
|---|---|
| Type et classe | DB_RAM / DB_RAM_ECU |
| Main Application | App01 |
| Software Module | SWMain |
| Ram Mode | SINGLE |
| Ram CRC Protection | false |
| Active Default Dataset | 1 |

Crée les quatre variables ci-dessous. Pour chacune, utilise **ARR**, **TUINT8**, **dimension 16**, bornes **U8_MIN à U8_MAX**, unité sans dimension et accès outil **RO**. Dans l'onglet **Service Tool Definitions**, saisis le **Comm ID décimal**. Vérifie qu'il est disponible et que le nom de code correspond à celui du lecteur applicatif.

| Variable PDT | Nom C généré attendu | Comm ID | DID | Description |
|---|---|---:|---|---|
| Ecu_Hardware_PN | au8Ecu_Hardware_PN | 61841 | 0xF191 | Référence matérielle du calculateur lue depuis le BRBL |
| Ecu_BL_PN | au8Ecu_BL_PN | 65025 | 0xFE01 | Référence du bootloader lue depuis le BRBL |
| Ecu_Brbl_PN | au8Ecu_Brbl_PN | 65026 | 0xFE02 | Référence de la configuration BRBL |
| Ecu_Mnemonic | au8Ecu_Mnemonic | 61856 | 0xF1A0 | Nom court du calculateur lu depuis le BRBL |

Reprends les valeurs de démarrage de la référence BMS si tu portes son lecteur à l'identique. La référence initialise les tableaux à 1. Les PN réels restent dans le JSON BRBL et sont copiés en RAM après une lecture réussie. La capacité de chaque tableau est de 16 octets. Vérifie la longueur des valeurs ASCII et la convention de remplissage du lecteur avant le build.

Pour reproduire les indications de la capture et porter les contrôles du lecteur de référence, ajoute aussi ces variables RAM **VAR / TUINT16 / dimension 1 / RO**. Vérifie la disponibilité de leurs Comm ID.

| Comm ID | Nom de code C | Information |
|---:|---|---|
| 1081 | u16UdsResponseCodeReadDIDHard | Résultat de lecture Hardware PN |
| 1082 | u16UdsResponseCodeReadDIDBL | Résultat de lecture Bootloader PN |
| 1083 | u16UdsResponseCodeReadDIDBRBL | Résultat de lecture BRBL PN |
| 1084 | u16DataLenHardware | Longueur Hardware PN |
| 1085 | u16DataLenBL | Longueur Bootloader PN |
| 1086 | u16DataLenBRBL | Longueur BRBL PN |

Les autres lignes de la capture sont des informations d'identification complémentaires. Ajoute-les seulement si l'application doit les publier et dispose du lecteur correspondant.

| Comm ID | DID | Information |
|---:|---|---|
| 64768 | 0xFD00 | Code de production du calculateur |
| 61836 | 0xF18C | Numéro de série du calculateur |
| 61824 | 0xF180 | Date et version du bootloader |
| 61845 | 0xF195 | Date et version de l'application APDB |
| 61825 | 0xF181 | Référence du logiciel principal, MSW PN |

## 3. Régénérer et raccorder le lecteur applicatif

1. Sauvegarde le projet PDT, exporte le DBMX, puis régénère les sources MATCH pour C0 / App01 / TTC2390. Applique les modifications dans le PDT.
2. Vérifie dans App_Db.h les quatre tableaux de 16 octets et, si ajoutés, les six champs de contrôle. Vérifie dans App_Db.c les Comm ID générés et dans Cfg_PtcUds.c l'instance PtcUds et ses paramètres CAN.
3. Raccorde dans App01 un lecteur BRBL adapté au TTC2390. La référence BMS utilise ePtcUdsGetDataFromBrbl, renseigne Ram_ReleaseInfo et vérifie le statut et la longueur. La création des variables dans le PDT fournit leur stockage et leur exposition à l'outil. Leur alimentation exige le code applicatif. Si le besoin inclut une réponse UDS côté application, vérifie aussi le raccordement des callbacks d'identification en lecture seule.
4. Reconstruis **HW Debug / TTC2390**. Vérifie que le nouveau MAP, ELF et HEX correspondent à la même compilation et que la découverte hors ligne aboutit.

## 4. Générer et vérifier le profil BRBL

1. Lance Brbl/Tools/generate_test_keys.py pour un nouveau JSON de test. L'ordre des invites est **Hardware PN**, **Bootloader PN**, **BRBL PN**, puis **ECU mnemonic**. Saisis les valeurs en clair. Le script encode les DID en Base64 et génère neuf clés de test. Garde le JSON avec les clés dans Custom_Json.
2. Vérifie les trois identifiants CAN du profil. Dans Build_BRBL.cmd, l'option **2, TTC-2390** demande aussi les identifiants CAN et les trois PN. Entrée conserve les valeurs affichées. Le script traite actuellement tous les .json de Custom_Json. Vérifie lesquels sont présents avant de lancer la génération.
3. Confirme que le calculateur utilise la version de bootloader attendue. Build_BRBL.cmd compile actuellement pour **5.4.0**. La référence Bootloader PN du DID 0xFE01 est une donnée distincte.
4. Avec le certificat public prévu dans PersonCertif, vérifie que le HEX et le JSON chiffré du profil voulu sont générés sous Brbl/Output. Le pilote flash TTC2390 se trouve déjà sous Brbl/FlashDriver.
5. Sur banc, commence par un contrôle en lecture seule. Vérifie l'identité du calculateur, le logiciel installé et les quatre valeurs d'identification dans la session où elles sont exposées. Compare les octets ASCII avec le JSON choisi, ainsi que les statuts et longueurs dans Ram_ReleaseInfo si le lecteur est raccordé.

La publication des DID d'identification et la génération du BRBL couvrent cette partie du portage. La récupération Dataset sur TTC2390 et les scénarios avec écriture, reset ou coupure restent à valider avant la campagne matérielle automatisée.

## Sources locales

- [Configuration UDS générée pour App01 TTC2390](../C0_C/src/apps/App01/AUTO_CEN_TTC2390/Cfg_PtcUds.c)
- [Export PDT de 2390_Multi](../XML/C0.dbmx)
- [Notes de portage BRBL](../Brbl/PORTING.md)
- [Lecteur d'identification BMS de référence](../../BMS_MultiC/C0_C/src/apps/App01/UDS/ReadHardwareInfo.c)
- [Export PDT BMS avec Ram_ReleaseInfo](../../BMS_MultiC/XML/C0.dbmx)
- [Générateur du JSON de test](../Brbl/Tools/generate_test_keys.py)
