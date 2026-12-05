# TTC2xxx — Exigences Dataset / référence V6

Reprise du plan générique V5 du 4 décembre 2026. Identifiants documentaires, non exigences contractuelles approuvées. Les DID, DTC, adresses, niveaux et valeurs de BMS_MultiC restent spécifiques à son profil. Le mot paire désigne les deux blocs de calibration propriétaires cohérents par révision, identité de livraison et acquittement ; leurs valeurs peuvent différer.

**DST-REQ-51 et DST-REQ-52 restent ouvertes pour TTC2390** jusqu'à l'obtention et à la revue de preuves matérielles liées à cette image. La qualification TTC2038 ne constitue pas une preuve TTC2390.

| ID | Exigence |
|---|---|
| DST-REQ-01 | Disposer de deux livrables indépendants : le logiciel MSW et la calibration DST. |
| DST-REQ-02 | Séparer les valeurs de calibration personnalisée de l’image MSW ; distinguer les défauts et métadonnées générés par MATCH. |
| DST-REQ-03 | Modifier uniquement les valeurs de calibration sans reconstruire le MSW si le schéma reste inchangé. |
| DST-REQ-04 | Programmer le DST seul sans modifier les octets adressés du MSW. |
| DST-REQ-05 | Programmer le MSW seul sans modifier les secteurs DST. |
| DST-REQ-06 | Réutiliser les interfaces natives MATCH et BRBL ; ne pas appeler directement le BSP TTC2038. |
| DST-REQ-07 | Pour cette architecture personnalisée, ne pas utiliser les Factory Default Settings natifs MATCH. |
| DST-REQ-08 | Préserver les mécanismes natifs de build, APDB, programmation et diagnostic. |
| DST-REQ-09 | Produire le DST à partir du classeur de calibration, indépendamment du build logiciel. |
| DST-REQ-10 | Utiliser la configuration PDT/DBMX comme source des définitions et du mapping des paramètres. |
| DST-REQ-11 | Vérifier types, dimensions, propriétaires, identifiants et limites déclarés ; refuser les types non supportés. |
| DST-REQ-12 | Réserver un secteur FDS propriétaire à chaque application ; vérifier l’indépendance des plages. |
| DST-REQ-13 | Vérifier le CRC32 de chaque bloc selon le format retenu. |
| DST-REQ-14 | Vérifier magic, version de format, cœur, nombre de paramètres, taille et révision. |
| DST-REQ-15 | Vérifier l’identité de schéma locale (SHA256 dans BMSD). |
| DST-REQ-16 | Vérifier l’identité de livraison commune des deux blocs (SHA256 dans BMSD). |
| DST-REQ-17 | Vérifier l’identifiant de compatibilité défini pour le projet et la version de format. |
| DST-REQ-18 | Refuser les valeurs hors limites et les formats incompatibles. |
| DST-REQ-19 | Attribuer à chaque application son propre Dataset, ses paramètres et son état privé de validation. |
| DST-REQ-20 | Limiter la lecture du Dataset au secteur propriétaire de l’application. |
| DST-REQ-21 | Publier le candidat App01 uniquement après validation locale. |
| DST-REQ-22 | Valider le bloc App02 et comparer les identités de livraison et révisions requises. |
| DST-REQ-23 | Acquitter la paire côté App02 et vérifier le retour frais côté App01. |
| DST-REQ-24 | Utiliser les services de synchronisation natifs MATCH. |
| DST-REQ-25 | Conserver une source de calibration unique pour les paramètres partagés ; publier une copie RAM. |
| DST-REQ-26 | Autoriser les fonctions métier dépendantes du Dataset uniquement si les conditions de validation sont réunies. |
| DST-REQ-27 | Révoquer les autorisations dépendantes lorsque la perte de validité est détectée selon le contrat de synchronisation. |
| DST-REQ-28 | Éviter l’attente active et les blocages inter-applications ; respecter le cycle et les délais configurés. |
| DST-REQ-29 | Détecter un Dataset absent, illisible, corrompu ou incompatible. |
| DST-REQ-30 | Inhiber les fonctions métier dépendantes si le Dataset est rejeté. |
| DST-REQ-31 | Maintenir les services de diagnostic prévus en mode dégradé, une fois l’application diagnosticable. |
| DST-REQ-32 | Publier les défauts locaux/distants via l’interface diagnostic définie par le projet. |
| DST-REQ-33 | Maintenir la lecture des identités logiciel et bootloader lorsque le diagnostic est disponible. |
| DST-REQ-34 | Ne déclarer une identité de calibration valide que lorsque ses conditions de validité sont réunies. |
| DST-REQ-35 | Si la calibration est invalide ou non autorisée, la lecture de son identité doit signaler cet état ou être refusée selon le contrat diagnostic du projet. |
| DST-REQ-36 | Inhiber les fonctions de communication métier dépendantes du Dataset, selon la configuration du projet. |
| DST-REQ-37 | Réutiliser les états et diagnostics existants, sans mécanisme parallèle inutile. |
| DST-REQ-38 | Importer les paramètres validés dans les listes MATCH propriétaires prévues. |
| DST-REQ-39 | Respecter les règles natives RAM/NvMem et les interfaces PDT générées. |
| DST-REQ-40 | Autoriser les modifications diagnostiques uniquement pour les paramètres configurés comme modifiables. |
| DST-REQ-41 | Respecter les droits d’accès et la session de diagnostic configurés. |
| DST-REQ-42 | Vérifier la persistance selon la politique de stockage (immédiat ou au shutdown), après les cycles applicables. |
| DST-REQ-43 | Ne jamais utiliser la seule présence de valeurs NvMem comme preuve de validité du Dataset. |
| DST-REQ-44 | Restaurer les valeurs originales et vérifier la persistance après les essais de modification. |
| DST-REQ-45 | Valider le Dataset lors des démarrages applicatifs concernés. |
| DST-REQ-46 | Respecter les phases et services du cycle de vie natif MATCH. |
| DST-REQ-47 | Gérer K15, arrêt et redémarrage rapide conformément à la politique du projet. |
| DST-REQ-48 | Gérer une coupure K30 et le redémarrage autonome. |
| DST-REQ-49 | Coordonner le redémarrage des deux applications lors du warm reset prévu. |
| DST-REQ-50 | Clore les échanges de cycle de vie et revenir à l’état IDLE après redémarrage. |
| DST-REQ-51 | Traiter la présence de secteurs FDS physiquement effacés selon la stratégie ECC retenue. |
| DST-REQ-52 | Sortir de la répétition des traps de lecture FDS et retrouver le mode dégradé diagnosticable prévu. |
| DST-REQ-53 | Utiliser le mécanisme de diagnostic de trap natif MATCH (eCoreGetEcuTrapInfo dans cette conception). |
| DST-REQ-54 | Consommer une seule fois par démarrage le record de trap depuis l’application désignée. |
| DST-REQ-55 | Inhiber les lectures concernées par le verrou ECC. |
| DST-REQ-56 | Publier les diagnostics de cause et de conséquence prévus par le projet. |
| DST-REQ-57 | Exposer les informations de trap par un diagnostic en lecture seule, selon la configuration retenue. |
| DST-REQ-58 | Conserver ou rétablir le comportement de verrouillage ECC pendant les redémarrages concernés. |
| DST-REQ-59 | Permettre la récupération du DST par le BRBL, sans programmation FLASH par le debugger. |
| DST-REQ-60 | Après récupération, retrouver le nominal : calibration valide, communications et diagnostics conformes. |
| DST-REQ-61 | Évaluer les conséquences d’interruptions de téléchargement DST aux points définis. |
| DST-REQ-62 | Évaluer les conséquences d’interruptions de téléchargement MSW aux points définis. |
| DST-REQ-63 | Récupérer et vérifier le calculateur avant toute nouvelle interruption. |
| DST-REQ-64 | Comparer intégralement les octets MSW adressés et les secteurs DST après restauration. |
| DST-REQ-65 | Mesurer la robustesse des réponses diagnostic sous charge selon le profil choisi. |
| DST-REQ-66 | Vérifier les algorithmes Dataset sur PC et le comportement sur cible. |
| DST-REQ-67 | Exécuter les essais sans saisie ou confirmation intermédiaire sur le banc autorisé. |
| DST-REQ-68 | Séparer les phases autonomes UDS de celles nécessitant un accès TRACE32 ; contrôler les transitions. |
| DST-REQ-69 | Lier les preuves à la configuration et aux images exactes par empreintes SHA256. |
| DST-REQ-70 | Conserver les preuves, reprendre uniquement les étapes autorisées, et ne supprimer que les copies archivées vérifiées. |

Le document de conception ECC du projet de référence demande au plus un reset supplémentaire par tentative de démarrage. La V5 démontre la récupération fonctionnelle, pas ce comptage. Ne pas élargir le périmètre à la qualification globale du véhicule.
