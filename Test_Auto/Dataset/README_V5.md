# V5 — campagne complète automatisée BENCH_ONLY

## Lancement

Depuis la racine du projet, banc TTC2038 isolé et sacrifiable, K30/K15 ON,
MSW et DST nominaux correspondant au build/Excel courant, TRACE32 et HURTM
branchés, Vector VN1640 index global 2, aucune autre campagne ou client UDS.

```powershell
python -B .\Test_Auto\Dataset\RunFullCampaign.py --execute --relay-id HURTM --can-global-index 2 --load-sweep
```

Le flag --execute autorise la campagne destructive sur ce banc uniquement.
Aucune saisie ni confirmation clavier pendant le déroulement : stdin des
sous-processus fermé, profil BRBL repris du rapport de récupération historique
exact (SHA256 vérifié), ou indiqué par --uds-key-json. Le rapport historique
fournit uniquement le nom du profil, jamais un verdict V5. Le profil et le
FDR doivent exister localement ; un fichier absent/invalide bloque avant
les essais. Si plusieurs FDR existent, indiquer --fdr explicitement.
Utiliser --can-shared uniquement si CANalyzer a déjà initialisé ce canal
à 500 kbit/s et n'émet aucune requête UDS.

## Déroulement

1. Préflight fichiers, profil autorisé, FDR, tests du lanceur et de clôture,
   relais, TRACE32 et MSW complet.
2. Préparation FDS1 physiquement effacée ; arrêt K30/K15 et contrôle VTref.
3. TRACE32 Down/TriState ; récupération DST UDS et readback intégral 32 Kio.
4. Python et CUnit natifs, 12 interruptions DST/MSW et restaurations.
5. Réinitialisation MATCH TRACE32 et comparaison MSW intégrale ; nouvelle
   matrice standard, archive, 15 complémentaires, injection de synchronisation.
6. Persistance UDS/NvMem et restauration.
7. Trois cas FDS physiquement effacées, deux cycles ECC dégradés, FD10 RO,
   revue ECC hors ligne des nouveaux rapports.
8. Avec --load-sweep : 18 000 requêtes UDS de lecture en six paliers.
9. Consolidation, vérification des preuves et nettoyage.

Aucun --resume de campagne précédente. Seuls les nouveaux rapports de
chaque étape sont acceptés. Les scripts natifs restent inchangés.

## Isolation du debugger

SYStem.Option.DOWNMODE TriState et SYStem.Down désactivent les drivers du
port selon le manuel Lauterbach TriCore Debugger and Trace, p. 96 et 102 :
https://www2.lauterbach.com/pdf/debugger_tricore.pdf
Le mode Down est contrôlé avant et entre les sous-phases UDS. La sonde
reste branchée ; il ne s'agit pas d'une séparation physique mesurée.
Cette transition n'a pas encore été qualifiée sur le banc réel. Si une
isolation physique est exigée par les exigences de qualification, il faut
un dispositif externe validé : la commande TRACE32 ne remplace pas cette
preuve. Aucun verdict Safety PASS n'est produit.

## Fichiers et nettoyage

Generated/Archives/V5-*/QualificationV5.json, QualificationV5.md,
QualificationV5.zip et .zip.sha256. Le ZIP final contient les deux synthèses,
pas les gros rapports bruts. Les logs et références originales restent
accessibles. Les dossiers Campaign_Final-* sont supprimés seulement s'ils
sont des copies byte-identiques d'une archive complète/restaurée, dont tous
les fichiers et SHA256 ont été revérifiés. Aucun nettoyage de Results,
Recovery, Diagnostics ou Archives. Une archive manquante ou un dossier
modifié/lié est conservé. Le rapport indique les octets libérés.

V5.lock empêche un second lancement V5. Après un échec matériel non résolu,
le verrou reste volontairement présent : ne pas le supprimer pour
contourner le contrôle. Inspecter le banc, résoudre la cause et confirmer
la restauration avant tout nouvel essai. Les garde-fous ne couvrent pas
les autres outils démarrés indépendamment : conserver l'exclusivité du banc.

## Validation et limites

```powershell
$env:PYTHONPATH = (Resolve-Path .\Test_Auto\Dataset).Path; python -B -m unittest discover -s .\Test_Auto\Dataset\V5Tests -v
```

17 tests V5 et 27 tests de clôture validés hors banc. Ces tests vérifient
l'orchestration simulée, les contrôles d'erreur, les rapports nouveaux,
les sous-processus non interactifs et le nettoyage sécurisé ; ils ne
valident pas les transitions électriques ni les résultats HW V5.
Le comptage physique des resets, les resets indépendants des CPU,
les coupures natives au milieu d'une écriture FLASH avec activité BUSY
mesurée, une coupure réelle du transport MATCH, le FTTI et la Safety
restent des preuves séparées non obtenues. La campagne UDS rejoue les
coupures protocolaires mais ne les assimile pas à des mesures BUSY.
Les tests de charge sont inclus dans la commande ci-dessus, pas dans
l'option minimale --execute. Les résultats REVIEW ne sont jamais
transformés en qualification Safety.

## Reprise après l'ancien blocage d'isolation hors tension

Le statut affiché par TRACE32 peut être « power down » quand STATE.POWER()
est faux. Le mode Down/TriState doit avoir été demandé sans erreur.
Lorsque la cible est de nouveau alimentée, « system down » est obligatoire.
Aucun autre état n'est accepté.

Uniquement après le stop historique « TRACE32 not Down; no further UDS operation »
survenu juste après la préparation FDS1 (aucune récupération commencée),
conserver K30/K15 OFF, V5.lock et tous les fichiers. Utiliser le rapport V5
exact de cette tentative avec --resume-prepared et les mêmes options CAN/FDR/profil.
Le runner vérifie le rapport, les logs, le SHA256 de la préparation, les références
de build, le profil/FDR, l'absence de l'ancien PID Windows et les sorties
K30/K15 OFF ainsi que VTref OFF. Il refuse un état inconnu. Il ne refait
pas l'effacement de préparation, n'efface pas le verrou manuellement et
ne lance pas une seconde récupération si une reprise a déjà été tentée.
Les nouvelles preuves restent dans un dossier V5 horodaté distinct.

## Reprise après matrice restaurée / synchronisation BLOCKED

Le blocage historique "HW matrix/sync incomplete" est repris avec
--resume-hw <QualificationV5.json>, mêmes options CAN/FDR/profil, K30/K15 ON.
Les logs, rapports, SHA256 et références natives sont revérifiés ; le verrou
d'origine reste en place jusqu'à une fin sûre. Le nominal CAN/UDS et les
readbacks MSW/FDS sont contrôlés après le redémarrage du PC. Aucun nouvel
effacement de préparation, aucun rejeu PC/UDS/matrice/complémentaires.
Le lanceur retente la synchronisation une seule fois via le resume natif,
puis continue NvMem, ECC et charge UDS si la restauration est confirmée.
Un verdict fonctionnel BLOCKED demeure BLOCKED et le bilan final REVIEW ;
un vrai FAIL ou une restauration incertaine arrête les opérations.
Les rapports de la tentative précédente restent accessibles. Ne pas supprimer
le verrou ni le marqueur HwResume.started pour forcer une deuxième reprise.
