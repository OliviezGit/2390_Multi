# BMS_MultiC — BRBL portage

Origine BMS_M 668e28120c4cef9c465949f2911a03eb086e8083. Les outils/scripts sont copiés à l'identique par SHA. Les certificats personnels et la table de clés du modèle ne sont pas copiés. Fournir localement les certificats destinataires et un JSON complet dans Custom_Json (ignoré Git). Le modèle .json.example ne doit pas servir à compiler tel quel (table de clés absente). GenBRBL.html est un rapport généré, non repris. Le script source cible BL 5.4.0 ; adapter CAN et paramètres au bootloader réel. Pas de flash.

App01 / CPU0 possède la seule instance UDS, sur CAN0. AppInit maintient le mode
manuel pendant la configuration, valide le BRBL, compare les trois identifiants CAN effectifs issus du PDT
et installe les callbacks. La disponibilité de SecurityAccess est publiée après
chargement complet des clés en RAM privée. AppRun publie la session, le niveau
d'accès et les trois DTC de `BrblUDSErr`. AppShutdown révoque l'état prêt et efface
les clés. L'identification DDI et la validation BRBL sont indépendantes de l'import
DST. Le modèle BRBL et le seed temporel hérité restent à qualifier sur la cible.

Les DID de version et d'identité sont en lecture seule. Le PDT initialise les
tableaux `Ram_ReleaseInfo` à 1. F182 lit les 16 octets du DST après validation locale.
F181 renvoie les 16 octets de la référence MSW configurée.

## Bascule UDS native AUTO_SA

Après configuration complète et lecture réussie des clés, AppInit appelle
`ePtcUdsConfigureBootloaderSwitch(UDS_BLSWITCH_AUTO_SA, FALSE, TRUE)`.
Le mode manuel initial maintient la bascule désactivée pendant la configuration.
La pile MATCH valide la clé, répond à la requête et demande son Shutdown natif.
Les niveaux autorisés en session de programmation restent 5, 7, 9, 11 et 13.
Dealer et Production conservent leurs accès hors session de programmation.
Le callback de condition refuse les autres niveaux en programmation et les
callbacks seed/key réappliquent le même filtre ; aucune vérification de clé
n'est supprimée. Le format exact du callback et le déclenchement AUTO_SA avec
les niveaux applicatifs doivent être confirmés sur TTC2038/BL 5.4.0.
Le retour PDT `i16RetValSwitchToBootloader` vaut R_NOACT après activation :
aucun appel applicatif de reset ne renvoie de statut. Le retour de configuration
reste visible dans `i16RetValPtcUdsConfigureBootloaderSwitch`.

Les deux applications conservent leurs callbacks eAppShutDown. Il reste à
observer leur exécution, la bascule réelle et la conservation des zones Flash
lors des essais sur banc isolé ; aucune qualification de production n'est déduite.

## Analyse historique du chemin direct TTC2038 (non utilisé par AUTO_SA)

Analyse du HW Debug avec MATCH `10-00-06-02`, BSP TTC2038 `V_01_04` et
HighTec `HDP-v4.9.4.1-b835f90`. Le header `ItfPtcUds.h` annonce PtcUds
`3.0.2.0`. Dans l'ELF, `cptPtcUdsVersionsInfo` retourne une structure
`TVerChapCom` de version `3.0.2.0`, datée du 16/03/2026.

| Entrées de liaison HW examinées avec `tricore-nm -A --defined-only` | Résultat |
|---|---|
| `CEN_TTC2038_HW_PtcUds.lib` | `ePtcUdsSwitchToBl` est défini dans `PtcUdsHwTtc2xxx.obj`. `PtcUdsDefault.obj` fournit `ePtcUdsSwitchToBlPrgSession` et `vBootloaderSwitchOnExit`. |
| `CEN_TTC2038_HW_MasterLib.lib` | Définit `eCoreSwitchToBootloader`. |
| `CEN_TTC2038_HW_CoreBasStd.lib` | Aucun symbole de préparation UDS. |
| App01, App02, System, archives BSP et archives HighTec de la carte de liaison | Aucune définition de `ePtcUdsPrepSwitchToProgs`. `libTtc2038.a` fournit `IoStbBootModeReset` et `CddStbBootModeReset`. |

`ePtcUdsPrepSwitchToProgs` est également absent de PtcUds, MasterLib et de l'ELF
HW. L'archive PC fournit ce symbole dans `PtcUdsHwDefault.o`. L'interface
commune coexiste donc avec des exports différents selon la cible.

`tricore-objdump -dr -j .text.ePtcUdsSwitchToBl CEN_TTC2038_HW_PtcUds.lib`
montre une relocation `R_TRICORE_24REL` vers `eCoreSwitchToBootloader`.
L'ELF confirme le chemin suivant pour les arguments
`UDS_BLSWITCH_MANUAL, FALSE` :

1. `ePtcUdsSwitchToBl` vérifie le mode et transmet les arguments au Core.
2. `eCoreSwitchToBootloader` transmet le mode `STAY_IN_BOOT` à
   `IoStbBootModeReset`. Le BSP documente un reset contrôlé via un message PXROS
   synchrone et communique ce mode au bootloader TTControl.
3. Le pilote BSP sélectionne la raison de reset, désinitialise
   les pilotes et appelle `Mcu_PerformReset`. La préparation de ce reset est
   intégrée au BSP. Le chemin visible ne comporte aucun appel de préparation
   UDS ni d'attente des deux applications.

Le chemin interne `ePtcUdsSwitchToBlPrgSession` choisit entre un saut direct et
un callback après arrêt MATCH, selon la configuration de bascule. Ce symbole
est absent de l'interface publique. Il ne fournit aucun contrat public de
préparation cyclique avec `R_BUSY`.

Le [manuel MATCH C, pages PDF 85–86](../.Match/ALL-UsrMan_MATCH_C_2025b_SP1_0347.pdf)
documente l'appel de l'API Core pour le mode de maintenance `STAY_IN_BOOT`.
Le [header UDS](../C0_C/include/protocol/PtcUds/ItfPtcUds.h) demande une préparation
réussie avant la nouvelle API et s'applique à plusieurs cibles. Le
[contrat BSP](../C0_C/env/cenTtc2xxx/Hw/V_01_04/ttc2038/dist/api/IoStb.h)
établit le reset contrôlé. La confirmation HYDAC/TTControl reste nécessaire pour déterminer si cette
version TTC2038 dispense l'appelant UDS de la préparation préalable en mode
manuel direct. Ce chemin n'est plus appelé par le code applicatif ; le chemin
AUTO_SA avec Shutdown relève de la pile native MATCH.
