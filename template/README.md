# Modeles Eclipse dans VS Code

## Creation depuis l'explorateur (recommande)

Avec l'extension locale **Match_ttc_2xxxx 0.9.11** :

1. Faire un clic droit sur le dossier de destination dans l'explorateur VS Code.
2. Choisir **MATCH: Nouveau fichier C depuis un modele...**,
   **MATCH: Nouveau fichier H depuis un modele...** ou
   **MATCH: Nouveau module C + H depuis un modele...**.
3. Choisir le modele, puis saisir un nom comme `Capteur`.

Les fichiers sont crees, enregistres et ouverts avec le nom, la date, les
fonctions, les structures et les protections d'en-tete remplis automatiquement.
Les constantes utilisent le nom en majuscules : `capteur.c` et `capteur.h`
produisent `MAX_NAME_SIZE_CAPTEUR`.
La paire utilise le meme nom et la meme date pour le C et le H. Les fichiers
existants et les saisies non enregistrees sont proteges : la commande refuse
de les remplacer. Le nom doit etre un identifiant C sans chemin ni espace.

Ces commandes sont aussi disponibles dans `Ctrl+Shift+P` en cherchant
`MATCH: Nouveau`. Depuis la palette, choisir d'abord le dossier de destination.

Les modeles sont lus directement dans `template/` a chaque creation : enregistrer
une modification du modele suffit pour la prochaine utilisation. Les nouveaux
`Template*.c` / `Template*.h` sont detectes automatiquement ; la creation d'une
paire propose uniquement les modeles disponibles dans les deux extensions.

Pour CUnit, saisir par exemple `TestMngt_Capteur` comme nom de fichier, puis
`Capteur` comme **Nom du module teste**. Les marqueurs
`!!!ToDelete!!!${file_base}` sont remplaces par `Capteur`, tandis que l'include
du fichier de test reste `TestMngt_Capteur.h`. Les zones `...` et les includes
applicatifs particuliers restent a adapter.

Si les commandes sont absentes, mettre a jour l'extension depuis la racine :

```powershell
.vscode/Install-VsCodeControls.ps1
```

Puis lancer **Developer: Reload Window** dans la palette VS Code.
Cette etape charge le nouveau generateur : une version installee ne remplace
pas immediatement celle deja en cours d'execution dans la fenetre.

## Alternative native par snippets

Les quatre modeles `.c` et `.h` sont aussi disponibles via le fichier
[match-templates.code-snippets](../.vscode/match-templates.code-snippets).
Ils utilisent les [modeles de fichier natifs de VS Code](https://code.visualstudio.com/docs/editing/userdefinedsnippets#_file-template-snippets).

1. Dans l'explorateur VS Code, creer un fichier avec son nom definitif,
   par exemple `Capteur.c` ou `Capteur.h`, puis l'ouvrir.
2. Ouvrir la palette avec `Ctrl+Shift+P`.
3. Lancer **Snippets: Fill File with Snippet** (chercher `snippet` si
   l'interface est traduite).
4. Choisir **MATCH: Instantiable (C)** ou **MATCH: Instantiable (H)**.
   Les deux modeles **MATCH: TestSuite CUnit (C/H)** sont aussi disponibles.
5. Enregistrer le fichier.

Le nom, les noms des fonctions et des structures, l'include et la date sont
remplis a l'insertion. Pour `Capteur.h`, la protection devient `CAPTEUR_H`.
Choisir le modele C pour un `.c` et le modele H pour un `.h`.
La commande remplace le contenu du fichier actif : l'utiliser sur un nouveau
fichier vide. Une creation de fichier ordinaire reste vide tant que le modele
n'est pas choisi. Renommer le fichier apres insertion ne recalcule pas son contenu.

Les auteurs, commentaires et zones a completer (`...`, `!!!ToDelete!!!`)
proviennent des modeles d'origine et restent a adapter au nouveau module.

## Commentaires et documentation

Les modeles utilisent `/** ... */` pour la documentation Doxygen des fichiers
`.c` et `//!` dans les `.h`. Le contrat public des fonctions instanciables est
documente dans le `.h` ; le `.c` decrit les etapes internes.
Les commentaires ordinaires utilisent `/* ... */` sur plusieurs lignes et
`//` pour les explications courtes dans le code.
Une ligne vide separe deux blocs de commentaires et les etapes du traitement.
Les fichiers utilisent UTF-8, des fins de ligne CRLF et aucun espace de fin de ligne.

Pour generer la documentation depuis la racine du projet, inclure dans le
`Doxyfile` les alias des sept balises de tracabilite conservees dans les `.h` :

```text
@INCLUDE = template/Doxygen.aliases
```

Les modeles restent des squelettes a completer : structures vides, zones `...`,
arguments MATCH supplementaires et tests applicatifs doivent etre adaptes avant
compilation. Les tests de sorties et de fonctionnement desactive doivent verifier
la politique definie par l'application.
Le scenario optionnel `Create_IncorrectPhase` reste commente : il suppose un
refus hors phase de demarrage qui n'existe pas actuellement. Son activation
necessite de definir puis d'implementer ce contrat. Aucune verification de phase
n'est ajoutee par les modeles actuels.

## Regenerer les snippets apres modification des modeles

La creation depuis l'explorateur lit directement les originaux et ne necessite
pas cette etape. Pour actualiser egalement l'alternative native par snippets,
modifier les originaux `TemplateFr_*.c` / `TemplateFr_*.h` dans ce dossier,
puis executer depuis la racine du projet :

```powershell
python .vscode/Update-Templates.py
```

Le script regenere les snippets et convertit `${file_name}`, `${file_base}`,
`${d:date('dd.MM.yyyy')}` et `${include_guard_symbol}`. La date conserve le
format `dd.MM.yyyy`. Le nom utilise pour la protection est le nom complet du
fichier en majuscules, avec la ponctuation remplacee par `_`.
Les constantes `MAX_NAME_SIZE_${file_base}` sont converties en majuscules par
le generateur et les snippets, tout en gardant la syntaxe Eclipse d'origine
dans les fichiers modeles. La variable `${file_base_upper}` reste acceptee par
le nouveau generateur pour les modeles personnalises.
Les snippets generes sont partages avec le projet, sans extension supplementaire.
