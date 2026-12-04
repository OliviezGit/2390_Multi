# Match_ttc_2xxxx 0.9.14

Extension locale pour BMS_MultiC : choix PC/HW et Debug/Release, Clean, Build,
Debug et analyse PC-lint.
Le guide de la chaine est dans [../README.md](../README.md).

## Organisation des sources

`extension.js` relie les commandes de VS Code aux taches du bon projet et
maintient la barre d'etat. `auto-update.js` surveille les fichiers du paquet,
normalise leurs empreintes et serialise les mises a jour. `commit-message.js`
prepare le texte SCM depuis le diff Git ; il revalide le diff et le brouillon
apres la generation pour ne pas ecraser une saisie recente.

`test/extension.test.js` substitue les API VS Code, les processus externes et
le fichier de selection. Il verifie les commandes sans lancer de build ni de
session GDB. Les pictogrammes SVG sont choisis selon le theme ; leurs traces
graphiques et leur provenance sont conservees.

## Lecture du manifeste package.json

Le manifeste reste en JSON strict. `name`, `publisher` et `version` identifient
le paquet local ; l'installateur reprend ces valeurs dans le VSIX. `private`
marque le paquet prive, `engines.vscode` indique la version minimale acceptee,
`main` designe le module d'entree et `activationEvents` declenche son chargement
quand `.vscode/Match.ps1` est detecte dans le workspace.

`capabilities.untrustedWorkspaces.supported: false` desactive l'extension dans
les espaces non approuves. `contributes.commands` declare les commandes ; les
conditions `enablement` utilisent le contexte `matchTtcControls.active` mis a
jour par `extension.js`. `contributes.keybindings` associe les raccourcis et
leurs conditions `when`. `contributes.menus` place la commande de brouillon
Git dans les barres de titre SCM. Les champs `icon.light` et `icon.dark`
referencent les SVG ; `scripts.test` lance les regressions Node.
Pour ajouter un fichier embarque, maintenir ensemble la liste de
`Install-VsCodeControls.ps1` et `packageFiles` dans `auto-update.js` : la
construction du VSIX et son empreinte doivent couvrir les memes fichiers.

## Utilisation

Apres mise a jour, la version installee peut differer de la version encore
chargee dans la fenetre. Lancer **Developer: Reload Window** pour activer la
nouvelle version. Le canal de sortie Match_ttc_2xxxx affiche sa version au
demarrage.

Le bouton **Analyse** lance la tache workspace **TTC: Lint**, qui appelle
`Match.ps1` puis `Analyze.ps1` avec le profil courant.
La cible et la configuration sont celles du selecteur PC/HW et Debug/Release.
L'extension ne duplique pas la logique PC-lint : elle utilise les scripts et
la configuration de ce workspace.
Dans BMS_MultiC, l'analyse reprend `lint_app` pour chaque application puis
`lint_core` pour le systeme, comme les Makefiles MATCH. Aucun profil MISRA ni
modele GCC supplementaire n'est ajoute. Le resultat reste visible dans le terminal
et dans un seul rapport : `C0_C/_debug/analysis/PC-lint.txt`, remplace a chaque
analyse et ignore par Git.

La commande de brouillon ChatGPT reste disponible dans SCM et la palette,
sans bouton dans la barre du bas.

Ouvrir le dossier `BMS_MultiC` dans VS Code, installer avec
`.vscode/Install-VsCodeControls.ps1`, puis recharger la fenetre VS Code.
`-BuildOnly` prepare le VSIX sans installation. Le paquet prive est conserve
sous `.vscode/.cache/packages`; aucun registre npm n'est utilise a l'execution.

L'extension reconnait le firmware `C0_C/env/cenTtc2xxx` et `C0_C/src/_app`,
`C0_C/src/app` ou `C0_C/src/apps`
ainsi que le wrapper `.vscode/Match.ps1`. Elle lit et surveille
`.vscode/match-selection.json`. Les commandes utilisent les taches TTC du
workspace actif et refusent de concurrencer une tache/session de debug.

| Raccourci | Action |
| --- | --- |
| Ctrl+Alt+B puis M | Selection PC/HW ou Debug/Release |
| Ctrl+Alt+B puis X | Clean |
| Ctrl+Alt+B puis B | Build |
| Ctrl+Alt+B puis L | PC-lint sur le profil selectionne |
| Ctrl+Shift+B | Build par defaut |
| F5 | GDB en PC, ouverture TRACE32 en HW |

Un changement de selection actualise les profils de l'editeur. Build et Clean
selectionnent les taches natives PC/HW du workspace : Make est appele directement,
sans controle PDT ajoute et sans Clean automatique. Utiliser Clean explicitement
apres un changement de flags Debug/Release. Ctrl+Shift+B garde le Build PC Debug
par defaut; le bouton Build suit la selection PC/HW et Debug/Release.

Le profil **Release** transmet `RELEASE=YES` et **Debug** transmet `RELEASE=NO`.
`RELEASE` commande le mode MATCH utilise par `HyValidate` et `HyEnd`.
En PC, le Makefile MATCH compile avec `-O0` dans les deux profils. En HW,
**Debug** transmet `DEBUG_INFO=YES` et `COMP_OPT_LEVEL=O0`, traduit en `-Og`
par le Makefile TTC2390. **Release** transmet `DEBUG_INFO=NO` et
`COMP_OPT_LEVEL=O3`.
Pour basculer : arreter la simulation/debug, ouvrir le selecteur de la barre
d'etat (ou **Ctrl+Alt+B puis M**), choisir **Release**, puis **Clean** et **Build**.

En PC, le profil MATCH PC Debug est defini dans launch.json et utilise
preLaunchTask: TTC: Build PC Debug. GDB ne depend plus d'un build-profile.json
ni d'un controle PowerShell avant compilation. Le filtre GDB retire les messages
de selection de thread tout en conservant les evenements et journaux applicatifs.

En HW, le wrapper ouvre seulement TRACE32; la configuration de la sonde, les
symboles et le flash ne sont pas automatises par cette extension.

Dans un workspace approuve, la mise a jour locale compare le contenu des
sources au paquet installe, prepare le VSIX et propose de recharger la fenetre.
Une version du depot plus ancienne ne remplace pas une version plus recente.
L'installation initiale reste explicite avec Install-VsCodeControls.ps1.

`npm test` execute les regressions presentes sous test/, sans dependance npm.
`python .vscode/Test-Toolchain.py` depuis la racine execute egalement ces tests
avec Node ou le runtime Node livre avec VS Code. Les controles actuels portent
sur la selection, le lancement GDB et le filtrage des messages; ils ne remplacent
pas une validation interactive dans l'hote d'extensions VS Code.

La commande ChatGPT dans SCM prepare un brouillon de message dans Git sans creer
de commit ni de push. Cette fonction et ses ressources n'ont pas ete modifiees
par la revue de la chaine MATCH. Provenance des pictogrammes : ressources
blossom de l'extension OpenAI Codex Windows; notice fournisseur conservee :
https://openai.com/policies/row-terms-of-use.
