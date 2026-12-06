# Test_Dataset_TTCxxxx

Initial development scaffold (v0.1.0-dev). Portable Dataset qualification for MATCH projects on TTC2038 and TTC2390, mono- or multi-application. Python 3.10+; offline checks use the standard library.

## Status
The framework provides read-only MATCH artifact discovery, manifest validation, nominal DST auditing, offline bench scenario planning and TRACE32 observations. Physical target identity, hardware execution and recovery remain open. The TTC2038 reference verdicts apply to the original BMS_MultiC campaign.

## Usage (PowerShell)
```powershell
python -B .\RunFullCampaign.py --discover --project C:\Match\Projects\BMS_MultiC_dataset_rewrite
python -B -m unittest discover -s Tests -v
python -B .\RunFullCampaign.py --preflight --project C:\Match\Projects\BMS_MultiC_dataset_rewrite --manifest C:\path\resolved.local.json
python -B .\RunFullCampaign.py --dry-run --project C:\Match\Projects\BMS_MultiC_dataset_rewrite --manifest C:\path\resolved.local.json
```
The manifest is an intermediate output intended to be produced by native MATCH discovery, not a second source of truth. Example schema in Config/manifest.example.json is fictitious; preflight only validates structure, file hashes and selected invariants, not the correctness of the memory map against the linker. Never use it to authorize programming.

## Audit nominal commun TTC2038 / TTC2390

Depuis le dossier du framework, sélectionner explicitement le projet MATCH et son DST.

```powershell
$project = 'C:\MATCH\Projects\2390_Multi'
python -B .\RunFullCampaign.py --audit-dataset --project $project --dst "$project\Dataset\Output\DST.2390_Multi.hex"

$project = 'C:\MATCH\Projects\BMS_MultiC'
python -B .\RunFullCampaign.py --audit-dataset --project $project --dst "$project\Dataset\Output\DST.BMS_MultiC.hex"
```

L'audit utilise la sélection MATCH native et les zones FDS candidates du MAP.
Il vérifie le format BMSD v2 pour deux applications, les limites d'adressage,
les CRC32 et le SHA-256 de la paire recalculé à partir des deux payloads.
Il affiche les signatures de schéma et la compatibilité déclarées par le DST.
La conformité de ces valeurs au firmware et les limites des paramètres
restent à vérifier pour chaque projet.

Le DST de référence TTC2038 audité porte le SHA-256 indiqué dans le
[bilan de référence](Legacy/BMS_MultiC/Test_Auto/Dataset/Qualification_Baseline_20261204.md).
Les verdicts et réserves de cette campagne restent propres à BMS_MultiC.
La validation sur banc TTC2390 et le portage des scénarios matériels sont
encore ouverts.


## Migration
See MIGRATION.md. Preserve current qualification, extract existing components rather than rewrite them. Keep project contracts and bench settings outside this repository. No direct BSP integration. CCU_Famous is excluded as a qualification reference.

## Planification des scénarios de banc

Depuis le dépôt générique, reprendre les mêmes chemins que pour l'audit et remplacer
`--audit-dataset` par `--plan-bench`.

```powershell
$project = 'C:\MATCH\Projects\2390_Multi'
.\.venv\Scripts\python.exe -B .\RunFullCampaign.py --plan-bench --project $project --dst "$project\Dataset\Output\DST.2390_Multi.hex"
```

Le rapport décrit 13 scénarios `NOT_TESTED` issus de la matrice TTC2038, avec les
adresses, tailles et SHA-256 des blocs préparés en mémoire. Il couvre le nominal,
les erreurs CRC, schéma et compatibilité, les secteurs à zéro issus de l'image
native MATCH, et les divergences de révision ou d'identité de paire. Sur TTC2390,
les secteurs sélectionnés sont FDS0 et FDS2. Les attentes `expected_ttc2038` sont
des critères de référence à confirmer sur banc pour chaque build.

Le plan ne produit aucun HEX de programmation. Les valeurs de calibration hors
plage, CAN, NvMem, resets, interruptions UDS, ECC et restauration restent à porter
ou à valider. Voir [Interfaces](Interfaces/README.md) pour la dépendance TRACE32.
