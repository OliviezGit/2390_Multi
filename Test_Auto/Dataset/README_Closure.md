# Clôture BMS_MultiC — BENCH_ONLY

Ce complément n'écrase aucun script existant et ne modifie aucun critère de QualificationFinal.py. Il ne lance pas d'opération matérielle par défaut. Ne pas l'installer ni l'exécuter sur un banc en cours d'essai.

## Après les 12 interruptions UDS

1. Vérifier la restauration nominale et K30/K15 ON. Reconnecter TRACE32, vérifier RCL, arrêter tout autre client diagnostic et toute autre campagne.
2. Depuis la racine du projet, renseigner explicitement le chemin du rapport UDS terminé et celui du readback. Ne pas sélectionner automatiquement le dernier fichier si plusieurs campagnes existent.
3. Lancer l'orchestrateur (banc isolé et sacrifiable uniquement):

```powershell
python -B .\Test_Auto\Dataset\FinishQualification.py --readback $r --resume $q --execute-hw --relay-id HURTM --can-global-index 2
```

Avant une nouvelle matrice HW, le complément vérifie K30/K15 et VTref, réinitialise TRACE32 avec la procédure MATCH native (un reset, aucune écriture FLASH), vérifie les deux CORE_ID et compare le MSW complet. Un échec bloque la matrice et reste dans le rapport; aucune relance automatique de programmation. TRACE32 PowerView doit être ouvert sur RCL TCP 20000.

Il délègue à QualificationFinal.py la matrice, l'archive standard, les 15 cas complémentaires et la caractérisation de synchronisation. Il lance ensuite séparément le test natif `uds_nvm_persistence` si aucune preuve explicite n'est fournie. Avant toute nouvelle opération HW, le profil local BRBL est repris du rapport de récupération lié par SHA256, ou explicitement indiqué avec `--uds-key-json`. Le contrôle du format au niveau 13 utilise `UdsBenchSecurity.load_key`; l'authentification réelle reste au runner natif. Aucun choix interactif, aucune recherche de clé alternative; profil manquant/invalide = blocage avant reset. Les sous-processus n'ont pas d'entrée console. Aucun fichier de clé n'est copié. Pour réutiliser un essai NvMem déjà réalisé, donner `--nvm-report` avec le rapport natif exact, complet, restauré et de mêmes références. Il n'y a pas de contournement des critères, ni de reprogrammation automatique suite à un état incertain.

## Rapport seul

Même commande sans `--execute-hw`: aucun accès au banc. Produit un état consolidé, éventuellement incomplet. Les fichiers sources doivent rester accessibles. Les preuves historiques ECC sont vérifiées par empreinte par rapport au document ECC_Qualification.md; aucune nouvelle campagne d'effacement n'est lancée. Le ZIP final contient les deux rapports synthétiques et leur inventaire SHA256, pas les gros rapports bruts ni les secrets; conserver les preuves originales et l'archive standard à leurs emplacements.

## Sorties

`Test_Auto/Dataset/Generated/Archives/Closure-*/QualificationClosure.md`, `.json`, `.zip`, `.zip.sha256`.

Codes retour: 0 = COMPLETE_WITH_RESERVATIONS, 1 = FAIL, 2 = INCOMPLETE, 3 = REVIEW. Aucun verdict Safety PASS. Un résultat REVIEW ou INCOMPLETE doit être analysé et ne donne pas une autorisation de mise en service. Les critères natifs ne sont pas modifiés; un échec natif arrête la poursuite. Pour une reprise après un blocage, identifier explicitement le rapport restauré et résoudre le blocage avant de relancer. Ne pas utiliser un rapport ABORTED comme autorisation de nouvelles écritures.

## Tests du complément (PC uniquement)

```powershell
python -B -m unittest discover -s .\Test_Auto\Dataset\ClosureTests -v
```

Ces tests sont séparés de la découverte Python de la campagne en cours. Ils vérifient les verdicts et garde-fous du complément, pas les opérations physiques.

## Clôture de la campagne du 3–4 décembre 2026 (sans HW)

Les essais déjà acquis ne doivent pas être rejoués. Voir `Qualification_Baseline_20261204.md` pour le bilan des rapports transmis et les réserves. Depuis la racine du projet, en conservant tous les fichiers Generated de la campagne :

```powershell
python -B .\Test_Auto\Dataset\FinishQualification.py --readback .\Test_Auto\Dataset\Generated\Results\RecoveryReadback-20261203-214916-645530.json --resume .\Test_Auto\Dataset\Generated\Results\QualificationFinal-20261203-233110-853162.json --nvm-report .\Test_Auto\Dataset\Generated\Results\HW-20261204-001319-023955.json
```

Ne pas ajouter `--execute-hw` à cette commande. Elle revalide les liens locaux, les SHA256 et l'archive standard sans CAN, TRACE32 ni relais. Un résultat REVIEW/INCOMPLETE indique qu'une preuve est manquante ou non conforme; préserver les fichiers d'origine et traiter le blocage, sans changer les critères. Les archives Generated sont ignorées par Git. Ne pas supprimer les rapports ou logs référencés.
