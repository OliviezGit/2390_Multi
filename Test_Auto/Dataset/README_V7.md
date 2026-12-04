# V7 — campagne Dataset TTC2038 complète

Lanceur : RunFullCampaignV7.py. Il réutilise le moteur commun et les
scripts natifs MATCH existants. Pas de modification embarquée ou BSP.

Démarrage : validation du profil BRBL local explicite, du FDR, des
tests du framework et des empreintes du MSW, ELF, Excel, DBMX et DST.
Contrôle K30/K15 ON, TRACE32 alimenté et FLASH inactive. Puis appel natif
--final-hw --program --load-msw --case warm_reset_nominal, avec contrôle
du rapport de programmation et du retour nominal avant les interruptions.
Le MSW/DST actuel est chargé explicitement : un ancien build dans l'ECU
ne provoque plus un arrêt au premier readback. Le readback reste obligatoire.

La campagne continue avec toutes les phases PC, récupération UDS, douze
interruptions, matrice et complémentaires HW, synchronisation, NvMem,
ECC et 18 000 transactions UDS. La charge UDS est systématique en V7.
Aucune réutilisation des verdicts d'une campagne précédente, aucun nettoyage
des preuves. Les critères natifs et les observations REVIEW restent inchangés.

Depuis C:\Match\Projects\BMS_MultiC :

    python -B .\Test_Auto\Dataset\RunFullCampaignV7.py --execute --relay-id HURTM --can-global-index 2 --uds-key-json .\Brbl\Custom_Json\Brbl_BMS_dedicaded_Key_1AF4.json

Si le verrou du précédent démarrage bloqué par le readback MSW existe encore,
ajouter --recover-startup-lock et le chemin du rapport de cet arrêt.
Cette option est limitée au défaut MSW avant programmation : rapport
INCOMPLETE, traces des seuls tests hôte, préflight BLOCKED, PID arrêté.
Elle ne réutilise aucun résultat de qualification. Le verrou commun
V5.lock reste utilisé pour empêcher deux versions de piloter le même banc.

Sorties : Generated/Archives/V7-*/QualificationV7.json, .md, .zip,
UDS-LOAD-V7.json et les logs. Rapports natifs dans Generated/Results.
En cas de FAIL ou INCOMPLETE, ne pas forcer une reprise ou supprimer
le verrou. Aucune saisie intermédiaire.

Tests de développement : six tests unitaires hors ligne du chargement
initial et de la reprise du verrou. La campagne matérielle complète
doit être exécutée sur le banc. Les suites Closure, V5 et V7 sont
exécutées avant toute nouvelle programmation.
