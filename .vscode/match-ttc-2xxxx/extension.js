/**
 * @file extension.js
 * @brief Boutons de barre d'etat, selecteur PC/HW et commandes rapides VS Code.
 * @author oba Arquus
 * @version 0.9.15
 * @date 2026-11-20
 * @par Evolution
 * - 2026-11-22 : Analyse native par application et systeme avec les Makefiles MultiC.
 * - 2026-11-20 : Suppression des compatibilites avec l'ancien wrapper Match.
 * - 2026-11-04 : Analyse PC-lint 9.00L suivant le profil PC/HW.
 */

'use strict';

const vscode = require('vscode');
const fs = require('fs');
const path = require('path');
const { execFile } = require('child_process');
const { promisify } = require('util');
const executeFile = promisify(execFile);
const { startAutoUpdate } = require('./auto-update');
const { createCommitGenerator } = require('./commit-message');

const PC_DEBUG_PROFILE = 'MATCH PC Debug';

/** Retire le bruit de selection de thread dans le texte affiche, sans changer les evenements DAP. */
function filterThreadMessages(message) {
    if (message.type !== 'event' || message.event !== 'output' ||
        typeof message.body?.output !== 'string' ||
        ![undefined, 'console', 'stdout'].includes(message.body.category)) return;

    // Filter displayed text only. DAP thread/stopped events and GDB/MI
    // communication remain intact, as do application logs and errors.
    message.body.output = message.body.output.replace(
        /^(?:[-=]thread-selected,id="\d+"|\[Switching to [Tt]hread [^\r\n\]]+\])[ \t]*(?:\r?\n|$)/gm, '');
}

/** Repere les dossiers MATCH ouverts depuis la racine du depot ou depuis le firmware. */
function projects() {
    const found = [];
    for (const folder of vscode.workspace.workspaceFolders || []) {
        if (folder.uri.scheme !== 'file') continue;
        for (const root of [folder.uri.fsPath, path.join(folder.uri.fsPath, 'C0_C')]) {
            const hasApplicationSources = ['_app', 'app', 'apps'].some(directory =>
                fs.existsSync(path.join(root, 'src', directory)));
            if (fs.existsSync(path.join(folder.uri.fsPath, '.vscode', 'Match.ps1')) &&
                fs.existsSync(path.join(root, 'env', 'cenTtc2xxx')) &&
                hasApplicationSources) {
                found.push({ folder, root });
                break;
            }
        }
    }
    return found;
}

/** Choisit le projet contenant le fichier actif ; a defaut, utilise le premier projet detecte. */
function currentProject() {
    const found = projects();
    const activePath = vscode.window.activeTextEditor?.document.uri.fsPath;
    const contains = activePath && found.filter(project => {
        const relative = path.relative(project.folder.uri.fsPath, activePath);
        return !relative.startsWith('..' + path.sep) && relative !== '..' && !path.isAbsolute(relative);
    });
    return (contains && contains.sort((a, b) => b.folder.uri.fsPath.length - a.folder.uri.fsPath.length)[0]) || found[0];
}

/** Retourne le wrapper natif du workspace. */
function matchScript(project) {
    return path.join(project.folder.uri.fsPath, '.vscode', 'Match.ps1');
}

/** Retourne le fichier de selection gere par Match.ps1. */
function selectionPath(project) {
    return path.join(project.folder.uri.fsPath, '.vscode', 'match-selection.json');
}

/** Lit et valide PC/HW et Debug/Release ; tolere le BOM ecrit par Windows PowerShell. */
function selectedProfile(project) {
    const file = selectionPath(project);
    if (!fs.existsSync(file)) return { Mode: 'HW', Configuration: 'Debug' };
    const value = JSON.parse(fs.readFileSync(file, 'utf8').replace(/^\uFEFF/, ''));
    if (!['PC', 'HW'].includes(value.Mode) || (value.Configuration && !['Debug', 'Release'].includes(value.Configuration))) {
        throw new Error('Selection invalide : choisir a nouveau PC ou HW.');
    }
    return { ...value, Configuration: value.Configuration || 'Debug' };
}
/** Expose la cible seule aux commandes dont la configuration d'optimisation n'est pas utile. */
function selectedMode(project) { return selectedProfile(project).Mode; }

/** Enregistre commandes, boutons, suivi GDB et observateurs ; VS Code gere leur destruction. */
function activate(context) {
    const items = [];
    const watchers = [];
    let selecting = false;
    const output = vscode.window.createOutputChannel('Match_ttc_2xxxx');
    context.subscriptions.push(output);

    /** Actualise la visibilite et les libelles depuis la selection enregistree, sans lancer Make. */
    function refresh() {
        const project = currentProject();
        void vscode.commands.executeCommand('setContext', 'matchTtcControls.active', Boolean(project));
        for (const item of items) project ? item.show() : item.hide();
        if (!project) return;

        let profile;
        try { profile = selectedProfile(project); } catch (_) {
            items[0].text = '$(error) TTC Controls : selection invalide';
            return;
        }
        const mode = profile.Mode;
        items[0].text = '$(circuit-board) Match_ttc_2xxxx: ' + mode + ' / ' + profile.Configuration + ' $(chevron-down)';
        items[0].tooltip = 'Choisir cible et configuration. Mode actuel : ' + mode + '. Raccourci : Ctrl+Alt+B, puis M.';
        const hints = {
            clean: 'Nettoyer les sorties ' + mode + '. Ctrl+Alt+B, puis X.',
            build: 'Compiler ' + mode + ' sans Clean automatique. Ctrl+Alt+B, puis B.',
            debug: mode === 'PC' ? 'Deboguer la simulation PC. F5.' : 'Deboguer le calculateur avec TRACE32 Lauterbach. F5.',
            analyse: 'Analyse native MATCH MultiC sur le profil ' + mode + ' / ' + profile.Configuration + '.',
            cunit: 'Nettoyer, compiler et executer les tests CUnit du simulateur PC.',
        };
        for (const item of items) {
            const hint = hints[item.command.replace('matchTtcControls.', '')];
            if (hint) item.tooltip = hint;
        }
    }

    /** Delegue la selection au wrapper pour actualiser IntelliSense. */
    async function selectMode() {
        const project = currentProject();
        if (!project) return;
        let mode;
        try { mode = selectedMode(project); } catch (_) { mode = 'invalide'; }
        const projectName = path.basename(project.root) === 'C0_C' ? path.basename(path.dirname(project.root)) : path.basename(project.root);
        const choice = await vscode.window.showQuickPick([
            { label: 'PC', description: 'Simulation Windows avec GCC/GDB' },
            { label: 'HW', description: 'Firmware du calculateur TTC-2XXX' },
            { label: 'Debug', description: 'Configuration avec symboles' },
            { label: 'Release', description: 'Configuration optimisee' },
        ], { title: projectName + ' - Mode de compilation', placeHolder: 'Mode actuel : ' + mode });
        if (!choice) return;
        if (selecting || vscode.tasks.taskExecutions.some(execution =>
            execution.task.scope?.uri?.toString() === project.folder.uri.toString()) ||
            vscode.debug.activeDebugSession) {
            await vscode.window.showInformationMessage('Terminer le build ou le debug avant de changer de cible.');
            return;
        }
        selecting = true;
        try {
            const result = await executeFile('powershell.exe', ['-NoProfile', '-ExecutionPolicy', 'Bypass',
                '-File', matchScript(project), ['PC', 'HW'].includes(choice.label) ? '-SelectMode' : '-SelectConfiguration', choice.label],
            { cwd: project.root, windowsHide: true });
            output.appendLine(result.stdout);
        } finally { selecting = false; }
        output.appendLine('Mode selectionne : ' + choice.label + ' (' + project.root + ')');
        refresh();
    }

    /** Resout la tache dans le bon dossier et refuse une execution concurrente au build/debug. */
    async function runTask(label) {
        const project = currentProject();
        if (!project) return;
        if (selecting) throw new Error('Changement de cible en cours.');
        const tasks = await vscode.tasks.fetchTasks();
        const scoped = tasks.filter(candidate => candidate.scope?.uri?.toString() === project.folder.uri.toString());
        const profile = selectedProfile(project);
        const mode = profile.Mode;
        const nativeLabel = label === 'TTC: Build'
            ? 'TTC: Build ' + mode + ' ' + profile.Configuration
            : label === 'TTC: Clean' ? 'TTC: Clean ' + mode : label;
        const task = scoped.find(candidate => candidate.name === nativeLabel);
        if (!task) throw new Error('Tache introuvable : ' + label + ' dans ' + project.root + '. Configurer les taches VS Code de ce projet TTC-2XXX.');
        const busy = vscode.tasks.taskExecutions.some(execution =>
            execution.task.scope?.uri?.toString() === project.folder.uri.toString());
        if (busy || vscode.debug.activeDebugSession) {
            await vscode.window.showInformationMessage('Une tache ou une session debug est deja en cours.');
            return;
        }
        output.appendLine(label + ' | mode ' + selectedMode(project));
        await vscode.tasks.executeTask(task);
    }

    const generateCommitMessage = createCommitGenerator(context);
    // La meme declaration alimente les commandes de palette et les boutons de barre d'etat.
    const actions = [
        ['selectMode', '$(circuit-board) Match_ttc_2xxxx', selectMode],
        ['clean', '$(clear-all) Clean', () => runTask('TTC: Clean')],
        ['build', '$(tools) Build', () => runTask('TTC: Build')],
        ['debug', '$(debug-alt) Debug', async () => {
            const project = currentProject();
            if (!project) return;
            if (selecting) throw new Error('Changement de cible en cours.');
            if (selectedMode(project) === 'HW') return runTask('TTC: Debug HW');
            if (vscode.tasks.taskExecutions.some(execution =>
                execution.task.scope?.uri?.toString() === project.folder.uri.toString())) {
                await vscode.window.showInformationMessage('Une tache ou une session debug est deja en cours.');
                return;
            }
            const configurations = vscode.workspace.getConfiguration('launch', project.folder.uri).get('configurations', []);
            const configuration = configurations.find(candidate => candidate.name === PC_DEBUG_PROFILE);
            if (!configuration) throw new Error('Aucune configuration de debug PC dans ce projet TTC-2XXX.');
            await vscode.debug.startDebugging(project.folder, PC_DEBUG_PROFILE);
        }],
        ['analyse', '$(inspect) Analyse', () => runTask('TTC: Lint')],
        ['cunit', '$(beaker) CUnit', () => runTask('TTC: Run CUnit')],
        // Garder les commandes existantes et leurs raccourcis accessibles dans la palette.
        ['lint', '', () => runTask('TTC: Lint'), false],
        // Le brouillon Git reste accessible dans SCM et la palette, sans bouton en bas.
        ['commitMessage', '$(comment-discussion) ChatGPT', generateCommitMessage, false],
    ];
    actions.forEach(([name, label, handler, showInStatusBar = true], index) => {
        const command = 'matchTtcControls.' + name;
        context.subscriptions.push(vscode.commands.registerCommand(command, async (...args) => {
            try { await handler(...args); }
            catch (error) {
                output.appendLine(String(error));
                await vscode.window.showErrorMessage('Match_ttc_2xxxx : ' + error.message);
            }
        }));
        if (!showInStatusBar) return;
        const item = vscode.window.createStatusBarItem(command, vscode.StatusBarAlignment.Left, 300 - index);
        item.name = 'Match_ttc_2xxxx ' + name;
        item.text = label;
        item.command = command;
        items.push(item);
        context.subscriptions.push(item);
    });

    context.subscriptions.push(vscode.debug.registerDebugConfigurationProvider('cppdbg', {
        async resolveDebugConfiguration(folder, configuration) {
            const project = projects().find(candidate => candidate.folder.uri.toString() === folder?.uri.toString());
            if (!project || configuration.name !== PC_DEBUG_PROFILE) return configuration;
            try {
                if (selectedMode(project) !== 'PC') throw new Error('Selectionner PC pour GDB ; utiliser Debug pour TRACE32 en HW.');
                // VS Code execute le preLaunchTask natif defini dans launch.json.
                if (configuration.type !== 'cppdbg' || configuration.request !== 'launch' ||
                    !configuration.program || !configuration.miDebuggerPath) {
                    throw new Error('Configuration MATCH PC Debug incomplete dans .vscode/launch.json.');
                }
                configuration.stopAtEntry = true;
                return configuration;
            } catch (error) { await vscode.window.showErrorMessage(error.message); return null; }
        },
    }));

    context.subscriptions.push(vscode.debug.registerDebugAdapterTrackerFactory('cppdbg', {
        createDebugAdapterTracker(session) {
            if (session.name !== PC_DEBUG_PROFILE ||
                !projects().some(project => project.folder.uri.toString() === session.workspaceFolder?.uri.toString())) return;
            return { onDidSendMessage: filterThreadMessages };
        },
    }));

    // Les marqueurs suivent uniquement les sessions GDB de cette extension, par identifiant.
    const debugMarkers = new Map();
    if (vscode.debug.onDidStartDebugSession && vscode.debug.onDidTerminateDebugSession) {
        context.subscriptions.push(vscode.debug.onDidStartDebugSession(session => {
            if (session.configuration.type !== 'cppdbg' || session.name !== PC_DEBUG_PROFILE) return;
            const project = projects().find(candidate => candidate.folder.uri.toString() === session.workspaceFolder?.uri.toString());
            if (!project) return;
            const file = path.join(project.root, '_debug', 'debug-session.json');
            fs.mkdirSync(path.dirname(file), { recursive: true });
            fs.writeFileSync(file, JSON.stringify({ ProcessId: require('node:process').pid, CreatedUtc: new Date().toISOString() }));
            debugMarkers.set(session.id, file);
        }));
        context.subscriptions.push(vscode.debug.onDidTerminateDebugSession(session => {
            const file = debugMarkers.get(session.id);
            if (file) { fs.rmSync(file, { force: true }); debugMarkers.delete(session.id); }
        }));
    }

    /** Renouvelle les observateurs quand les dossiers du workspace changent. */
    function watchProjects() {
        watchers.splice(0).forEach(watcher => watcher.dispose());
        for (const project of projects()) {
            const file = selectionPath(project);
            const watcher = vscode.workspace.createFileSystemWatcher(new vscode.RelativePattern(
                vscode.Uri.file(path.dirname(file)), path.basename(file)));
            watcher.onDidChange(refresh);
            watcher.onDidCreate(refresh);
            watcher.onDidDelete(refresh);
            watchers.push(watcher);
        }
        refresh();
    }
    context.subscriptions.push({ dispose: () => watchers.splice(0).forEach(watcher => watcher.dispose()) });
    context.subscriptions.push(vscode.workspace.onDidChangeWorkspaceFolders(watchProjects));
    context.subscriptions.push(vscode.window.onDidChangeActiveTextEditor(refresh));
    const definitionWatcher = vscode.workspace.createFileSystemWatcher('**/{main_cen.c,AppCode.c,main_cen_ttc2xxx_pc.mk,main_cen_ttc2xxx_hw.mk}');
    definitionWatcher.onDidCreate(watchProjects);
    definitionWatcher.onDidDelete(watchProjects);
    context.subscriptions.push(definitionWatcher);
    watchProjects();
    startAutoUpdate(context, { vscode, getProjects: projects, executeFile, output });
    output.appendLine('Match_ttc_2xxxx ' + (context.extension?.packageJSON?.version || 'sources') +
        ' actif. Detection par env/cenTtc2xxx et src/app, src/apps ou src/_app.');
    return { refresh, currentProject, selectedMode };
}

module.exports = { activate };
