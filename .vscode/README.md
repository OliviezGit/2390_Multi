# Developpement MATCH TTC2038 sous VS Code

Ouvrir le dossier `BMS_MultiC` dans VS Code. Le firmware est dans `C0_C`; les
fichiers IDE et les commandes sont sous `.vscode` a la racine.

## Role des fichiers du dossier

Les scripts sont commentes au niveau des fonctions et des choix qui influencent
la cible, les outils ou les fichiers ecrits. Les fichiers JSON restent en JSON
strict : ils sont aussi lus par Python et PowerShell. Leurs champs sont expliques
ci-dessous pour que la documentation survive aux regenerations de profil.

| Fichier | Role et points de maintenance |
| --- | --- |
| `Match.ps1` | Commandes CLI et enregistrement de la selection ; ne pas confondre `-Mode`, ponctuel, et `-SelectMode`, persistant. |
| `Match-Profile.ps1` | Fonctions partagees pour lire Make et generer IntelliSense ; charger par dot-sourcing. |
| `clean.mk` | Complete le `clean` fournisseur en supprimant le rapport PC-lint genere par VS Code. |
| `analysis.mk` | Lecture du profil `vscode-analysis` et analyse native MultiC `vscode-lint`, apres le Makefile fournisseur. |
| `Analyze.ps1` | Selection depuis `match-selection.json` (ou la CLI), lancement des macros lint natives MATCH MultiC et rapports ; `-Plan` affiche les commandes sans analyse. |
| `Install-VsCodeControls.ps1` | Construction du VSIX local et installation eventuelle ; `-BuildOnly` prepare seulement le paquet. |
| `Test-Toolchain.py` | Controles de configuration et regressions de l'extension, sans compilation applicative ni changement de selection. |
| `match-selection.json` | Etat persistant du selecteur : cible et niveau d'optimisation. |
| `c_cpp_properties.json` | Profils IntelliSense App01 et App02 generes depuis la selection et Make. La selection suivante remplace les editions manuelles. |
| `settings.json` | Reglages du dossier ; conserves lors des changements de profil. |
| `tasks.json` | Commandes executables par VS Code, leurs dossiers de travail et leurs collecteurs de diagnostics. |
| `launch.json` | Configuration GDB de la simulation PC ; la configuration de TRACE32 reste dans le parcours HW du wrapper. |
| `extensions.json` | Recommandations d'extensions ; ce fichier n'installe pas les compilateurs. |
| `match-ttc-2xxxx/package.json` | Manifeste de l'extension : activation, commandes, menus, raccourcis et ressources. |
| `match-ttc-2xxxx/extension.js` | Detection du projet actif, boutons, selection, taches et integration GDB. |
| `match-ttc-2xxxx/auto-update.js` | Comparaison des versions/empreintes et mise a jour locale du VSIX. |
| `match-ttc-2xxxx/commit-message.js` | Lecture du diff Git et preparation du brouillon de commit, sans commit ni push. |
| `match-ttc-2xxxx/test/extension.test.js` | API VS Code simulee et assertions sur selection, taches et evenements GDB. |
| `match-ttc-2xxxx/resources/chatgpt-light.svg` | Pictogramme noir pour theme clair, reference dans le manifeste. |
| `match-ttc-2xxxx/resources/chatgpt-dark.svg` | Pictogramme blanc pour theme sombre, reference dans le manifeste. |
| `match-ttc-2xxxx/README.md` | Guide utilisateur et architecture de l'extension locale. |
| `README.md` | Guide de maintenance du dossier, configurations et commandes usuelles. |
| `.gitignore` | Exclusion des caches recreables, des repertoires `__pycache__/` et du bytecode Python. |

## Lecture des configurations JSON

### Selection et IntelliSense

`match-selection.json` contient `Mode` (`PC` ou `HW`) et `Configuration`
(`Debug` ou `Release`). Le selecteur appelle `Match.ps1`, qui genere le profil
editeur pour chaque application puis enregistre la selection. Build et Clean lisent cette selection ;
les taches nommees explicitement PC/HW restent attachees a leur propre cible.

Dans `c_cpp_properties.json`, `version: 4` designe le schema du fichier,
et `configurations` contient les profils App01 et App02 de la selection courante.
Choisir le profil de l'application dans le selecteur IntelliSense de VS Code.
Chaque profil contient les chemins communs et ceux de sa propre application.

| Champ du profil | Signification |
| --- | --- |
| `name` | Cible, configuration et application affichees par IntelliSense. |
| `compilerPath` | MinGW en PC, HighTec en HW ; vide si l'executable attendu est absent. Ce champ ne choisit pas le compilateur du Build. |
| `intelliSenseMode` | Modele GCC Windows 32 bits ; adapte au PC, approximation pour TriCore. |
| `cStandard`, `cppStandard` | Dialectes d'analyse de l'editeur ; les options de compilation restent definies dans Make. |
| `includePath` | Dossiers issus de `-I`, dedupliques et limites aux chemins existants sur ce poste. |
| `defines` | Definitions `-D` du profil, privees du prefixe de ligne de commande. |
| `forcedInclude` | Fichier fournisseur `.ach` preinclus pour choisir les macros PC/HW independamment du dernier `autoconfig.h`. |
| `compilerArgs` | `-fshort-enums` en PC pour correspondre aux bibliotheques MATCH ; champ absent en HW. |

`${workspaceFolder}` designe la racine BMS_MultiC ouverte dans VS Code.
`c_cpp_properties.json` conserve cette variable dans IntelliSense. Les chemins de PC-lint sont resolves
avant execution pour pouvoir reproduire les commandes hors de l'editeur.

## Taches, debug et extensions

Dans `tasks.json`, `label` identifie la tache ; l'extension s'appuie sur les noms
`TTC: Build <PC|HW> <Debug|Release>` et `TTC: Clean <PC|HW>`.
`type: process` lance `command` avec le tableau `args` sans ajouter un shell.
`options.cwd` fixe le dossier courant, notamment `C0_C` pour les chemins Make.
`problemMatcher: $gcc` traduit les diagnostics au format GCC en problemes VS Code.
`group.isDefault` choisit la tache Build par defaut et `presentation`
regle seulement l'affichage du terminal.

Dans `launch.json`, `program` est le simulateur produit, `cwd` son dossier
de travail, `MIMode`/`miDebuggerPath` choisissent GDB et `preLaunchTask` compile
PC Debug avant de lancer la session. Les options de console et `logging`
reglent la visibilite des sorties. `setupCommands` configure GDB au demarrage ;
le point d'arret initial est aussi impose par l'extension pour ce profil.

`extensions.json` recommande C/C++, PowerShell et PRACTICE. Le
manifeste `match-ttc-2xxxx/package.json` est documente dans le
[guide de l'extension](match-ttc-2xxxx/README.md).

Cppcheck Official est explicitement desactive par `cppcheck-official.enable: false`
dans `settings.json`. Retirer ses anciennes taches ne desactive pas une extension deja
installee. Si son indicateur « Running » reste affiche, executer
`Developer: Reload Window` une fois. L'analyse du projet utilise PC-lint.

Les caches `.cache` et `__pycache__` sont exclus de la recherche et de la
surveillance des fichiers, comme les sorties `_debug`. Les exclusions Git des
sorties de compilation restent definies par les fichiers du firmware.

## Choix du profil et compilation

Les taches Build et Clean appellent directement `C0_C/env/_com/make.exe`,
avec les Makefiles fournisseur TTC2xxx et `ECU_TYPE=TTC2038`, depuis `C0_C`.
Ce parcours suit le PDF HYDAC `vscode_match.pdf`, pages 1, 2 et 6. Le dossier
ouvert reste la racine BMS_MultiC; `options.cwd` adapte le dossier de travail des taches.

- `TTC: Build PC Debug` : compilation simulation, tache par defaut de Ctrl+Shift+B.
- `TTC: Build PC Release`, `TTC: Build HW Debug`, `TTC: Build HW Release` : autres profils.
- `TTC: Clean PC` et `TTC: Clean HW` : nettoyage explicite, separe du Build ; supprime aussi `_debug/analysis/PC-lint.txt` afin de ne pas conserver de diagnostics obsoletes.
- `TTC: Run Simulation` : execution PC sans debogage ni compilation prealable.
- `TTC: Run CUnit` : depuis le bouton **CUnit** ou **Tasks: Run Task**, enchaine Clean PC, build avec
  `BMS_CUNIT_TESTS`, lancement du simulateur et verification XML des trois phases. Les rapports sont ecrits
  dans `C0_C/_debug/cen_pc/TTC2038/`. Pour revenir a la simulation standard,
  utiliser **TTC: Clean PC**, puis **TTC: Build PC Debug** avant de la lancer.
- `TTC: Verify PC` : execute CUnit avec instrumentation Gcov et genere les
  rapports Gcovr de LIN. Pour PC-lint, lancer **Analyse** ou **TTC: Lint**.
  Voir [la notice d'installation](../docs/INSTALLATION.md).

Les boutons Build/Clean choisissent la tache du profil dans `match-selection.json`.
Le selecteur PC/HW et Debug/Release actualise IntelliSense avec
Match.ps1 / Match-Profile.ps1. Ces scripts ne sont pas sur le chemin des taches
Build/Clean.
Les commandes HW utilisent `-j1` pour serialiser les appels HighTec et produire
des diagnostics de licence lisibles. Les commandes PC conservent `-j4`.

En PC, IntelliSense utilise `C:/Match/Tools/MinGW/bin/gcc.exe`. En HW, il
utilise le compilateur HighTec indique par Make. Si HighTec est absent,
`compilerPath` reste vide et les includes inexistants sont omis de l'editeur;
le script signale un modele GCC 32 bits approximatif. Cela ne permet pas de
compiler le firmware HW. Apres installation de HighTec, selectionner de nouveau
HW pour actualiser le profil.

Aucun Clean automatique et aucun controle App_/Cfg_ ne precedent le Build.
Les outils HYDAC et le compilateur produisent leurs diagnostics natifs.
Arreter la simulation/GDB avant Build ou Clean. Apres changement de flags
Debug/Release, utiliser explicitement Clean puis Build : Make ne suit pas
les changements de flags comme des dependances de sources.

Le selecteur transmet aussi le parametre `RELEASE` MATCH aux Makefiles,
utilise par `HyValidate` et `HyEnd`. Ce parametre est distinct de l'optimisation
et des informations de debug :

| Profil | RELEASE MATCH | DEBUG_INFO transmis | COMP_OPT_LEVEL transmis | Optimisation GCC native |
| --- | --- | --- | --- | --- |
| PC Debug | NO | | | `-O0` |
| PC Release | YES | | | `-O0` |
| HW Debug | NO | YES | O0 | `-Og` |
| HW Release | YES | NO | O3 | `-O3` |

Les taches Build et Match.ps1 transmettent les valeurs indiquees. En PC, le
Makefile MATCH fournit `-O0` et `-g` dans les deux profils. En HW, le Makefile
traduit `COMP_OPT_LEVEL=O0` en `-Og` pour ce TTC2038.

Pour passer en Release, arreter la simulation/debug, cliquer sur le selecteur
**Match_ttc_2xxxx: PC/HW / Debug** dans la barre d'etat (ou **Ctrl+Alt+B puis M**),
puis choisir **Release**. Executer ensuite **Clean**, puis **Build** avec les
boutons de l'extension. La cible PC/HW reste celle selectionnee.
**Ctrl+Shift+B** et **F5** conservent le parcours **PC Debug**.

Exemple PC depuis C0_C :

```powershell
.\env\_com\make.exe -f env/cenTtc2xxx/Pc/main_cen_ttc2xxx_pc.mk ECU_TYPE=TTC2038 -j4 all
```

Match.ps1 -Action Build/Clean reste compatible en ligne de commande et appelle
uniquement all/clean, respectivement. -Plan affiche la commande sans l'executer.

## Verification et analyse

Le bouton **Analyse** lance PC-lint 9.00L avec le profil de compilation selectionne.

- `TTC: Check Toolchain` : `python .vscode/Test-Toolchain.py`, verification des
  profils Make, macros cible, scripts, taches natives et extension.

Les tests de l'extension sont aussi accessibles avec `npm test` depuis
`match-ttc-2xxxx`, si Node/npm sont disponibles. Le controle Toolchain peut
utiliser le runtime Node livre avec VS Code lorsque Node n'est pas dans le PATH.

## Debug PC et HW

Installer/actualiser l'extension locale apres modification de ses sources :

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File .vscode/Install-VsCodeControls.ps1
```

Puis `Developer: Reload Window`. `-BuildOnly` prepare seulement le VSIX sous
`.vscode/.cache/packages`. La version du paquet est lue dans
`match-ttc-2xxxx/package.json` ; une extension deja active sait egalement
preparer sa mise a jour locale et proposer le rechargement.

En PC, F5 lance le profil `MATCH PC Debug`. Son `preLaunchTask` est
`TTC: Build PC Debug`, comme dans le PDF HYDAC pages 7 et 8. Un echec du Build
est signale avant GDB. Aucun controle de signature ni trace issue d'un wrapper
n'est requis. Le bouton Debug en PC utilise le meme profil; en HW, il ouvre TRACE32.

`launch.json` definit l'executable et GDB MinGW. Le dossier courant C0_C est
conserve pour la NVM `C0_C/C0_Nvm.dat`. L'arret initial se fait a main et les journaux restent dans
Debug Console. Si Restart declenche un build alors que l'image est verrouillee,
arreter la session puis relancer F5.

`vAppTestStart()` selectionne `PEAK_DEVICE_VIRTUAL` pour le ServiceBus CAN_BUS0
en PC. Une simulation avec adaptateur reel necessite le choix du peripherique
approprie dans l'application. Le firmware HW utilise ses propres pilotes.

En HW, `TTC: Debug HW` ouvre seulement TRACE32 a son chemin configure dans
Match.ps1. Le script ne charge ni configuration, ni symboles et ne programme pas
la flash. Connexion, configuration sonde et validation sur calculateur restent
a effectuer avec l'outillage cible disponible.

## Analyse statique MATCH MultiC

Le bouton **Analyse** et **Ctrl+Alt+B puis L** executent `TTC: Lint`.
La cible PC/HW et la configuration Debug/Release suivent `match-selection.json`.

```powershell
# Profil selectionne dans VS Code.
powershell -NoProfile -ExecutionPolicy Bypass -File .vscode/Match.ps1 -Action Lint
# Cible ponctuelle, sans changer la selection persistante.
powershell -NoProfile -ExecutionPolicy Bypass -File .vscode/Match.ps1 -Action Lint -Mode HW
powershell -NoProfile -ExecutionPolicy Bypass -File .vscode/Match.ps1 -Action Lint -Mode PC
# Afficher les commandes natives sans executer les outils.
powershell -NoProfile -ExecutionPolicy Bypass -File .vscode/Analyze.ps1 -Plan
```

`Analyze.ps1` appelle Make avec `LINT_CHECK=YES` pour cette action seulement,
puis execute la cible `vscode-lint` de `analysis.mk`. La configuration
`LINT_PROGRAM`/`LINT_PLUS` reste celle de `env/project.mk` (actuellement PC-lint).
Aucun fichier fournisseur ni selection persistante n'est modifie.

La cible reprend le bloc d'analyse des Makefiles MultiC : `lint_app` pour
chaque application de `APP_DIRS`, puis `lint_core` pour le systeme. Les outils,
regles `LINT_RULE`, includes et listes de sources sont ceux de MATCH, avec ses
fichiers generes et son filtrage natif de `AUTO_TASKS`. Les macros natives
appellent aussi HyParser selon `HY_PARSER`, comme le build MATCH.
Cette action ne compile pas et ne regenere pas les interfaces PDT : faire un
build du profil choisi pour actualiser les fichiers generes avant l'analyse.

Aucun profil MISRA, modele GCC reconstruit, extraction de macros ou ajout de
regles locales n'est impose par VS Code. `-Scope All` reste accepte pour les
anciens appels CLI ; le perimetre est celui des Makefiles MultiC.

Le resultat est affiche dans le terminal et conserve dans un seul fichier :
`C0_C/_debug/analysis/PC-lint.txt`. Le rapport commence par le resultat, le profil,
les etapes lancees et l'heure de Paris. Les diagnostics sont comptes et regroupes
par etape ; les bannieres repetitives sont retirees. Un code Make non nul reste
un echec, meme si PC-lint n'a emis aucun diagnostic reconnu. La sortie native
complete reste dans le terminal. Chaque analyse remplace ce rapport.
Il est ignore par Git. Aucun JSON ni modele GCC n'est genere dans ce dossier.

`-Plan` affiche seulement les commandes : il n'ecrit aucun rapport et ne requiert
pas que PC-lint ou le compilateur soient installes. Le code retour Make est
transmis a VS Code ; un rapport produit ne signifie pas que l'analyse a reussi.
