# TTC2038 Dataset V6 — clôture de la campagne V5 figée

Référence logicielle : faa6101dfa698a5f848080ce1243bd8bbec01312
(branche qualification/dataset-v5-20261204).
Périmètre : Dataset TTC2038, profil BMS_MultiC. Aucun changement de code
embarqué, BSP, MATCH, critères natifs ni données de V5.

## Contrat V6

V6 consolide la campagne réalisée du 4 décembre 2026. Elle ne relance
ni le banc ni V5. Elle contrôle le rapport consolidé exact identifié par
SHA256, puis chaque fichier référencé, les critères et images natifs,
la restauration, la matrice, NvMem, ECC et chaque transaction UDS.
Les 70 repères du plan générique sont indexés dans Dataset_Requirements.md.
La correspondance par famille de preuves n'est pas une déclaration
automatique de conformité de chacune des 70 exigences.

Les trois observations fonctionnelles REVIEW (deux demandes d'effacement
et MSW avant validation) sont conservées. Les 12 récupérations et
restaurations sont PASS. L'état physique de la FLASH au point de coupure
n'a pas été mesuré. Les résultats d'invalidation RAM, d'ECC et de
protection FD10 ne sont pas extrapolés au-delà de leur observation.

Les huit BLOCKED historiques sont réconciliés dans une table distincte.
Les secteurs absents et les contrôles DTC/UDS disposent de preuves
fonctionnelles séparées. Le traceur d'exécution métier et le reset
indépendant des cœurs ne constituent pas de nouveaux essais imposés.
La preuve HW du rejet sans écriture (snapshot pré-import) et des
cas stale/counter-wrap reste incomplète. Les critères historiques
ne sont pas modifiés pour transformer ces points en PASS.

Les limites instrumentales sont séparées des verdicts. La qualification
globale du véhicule (FTTI, sorties physiques, approbation Safety) n'est
pas évaluée dans cette clôture Dataset. Aucun nouveau chantier automatique.

## Exécution

Depuis le checkout original BMS_MultiC_dataset_rewrite, après intégration
de main sans écraser de modifications locales. Conserver les fichiers
Generated à leurs emplacements et les références build/Excel inchangées.

    python -B .\Test_Auto\Dataset\RunFullCampaignV6.py --v5-report .\Test_Auto\Dataset\Generated\Archives\V5-20261204-073210-662498\QualificationV5.json

Les 11 tests PC du nouveau lanceur sont exécutés automatiquement.
Le mode --summary-only ne vérifie que les deux rapports transmis et
ne constitue jamais une validation intégrale des preuves natives.
Les tests de régression utilisent des fixtures sans accès matériel.

## Sortie et verdict

Generated/Archives/V6-<horodatage>/ : QualificationV6.json et .md,
Dataset_Traceability.csv (Excel, UTF-8 BOM, séparateur point-virgule),
V6Tests.txt et ZIP de synthèse avec inventaire SHA256. Les fichiers de
preuve bruts restent dans leurs répertoires originaux. Aucun effacement.
Le CSV et Markdown évitent de nouvelles dépendances Windows. PDF et XLSX
ne sont pas générés par ce lanceur.

CLOSED_WITH_REVIEW : vérification complète des preuves natives et clôture
documentaire de la campagne, observations REVIEW historiques conservées
(code 3). SUMMARY_REVIEW : vérification de la paire de rapports seulement
(code 3). INCOMPLETE (code 2) : preuve absente ou incohérente. Aucune
autorisation automatique de nouvelles opérations FLASH. Ces codes ne
constituent pas un nouveau verdict Safety ni un PASS des 70 exigences.

Validation de développement : 11/11 tests hors ligne sur fixtures,
18 000 transactions réelles revérifiées avec les deux rapports transmis.
La vérification complète des fichiers liés s'exécute sur le poste
Windows original ; elle n'a pas été exécutée à distance.
