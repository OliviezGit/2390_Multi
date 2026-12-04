/**
 * Regressions des controles MATCH avec API VS Code et processus simules.
 * Les tests lisent les sources locales, sans lancer Make, GDB ni l'installation du VSIX.
 * L'interface reelle et les interactions avec l'hote d'extensions restent a tester dans VS Code.
 */
'use strict';

const { test } = require('node:test');
const assert = require('node:assert/strict');
const fs = require('node:fs');
const path = require('node:path');
const vm = require('node:vm');
const { promisify } = require('node:util');

/** Active une instance isolee et expose les commandes et effets observes pour les assertions. */
function activate({ mode = 'PC', buildConfiguration = 'Debug', analysisChoice, busy = false, debugging = false } = {}) {
    const root = path.resolve(__dirname, '../../..');
    const uri = { scheme: 'file', fsPath: root, toString: () => root };
    const folder = { uri };
    const watchers = [], errors = [], executions = [], tasksRun = [], statusItems = [], commands = new Map();
    const disposable = () => ({ dispose() {} });
    let provider, tracker;
    const execFile = () => {};
    execFile[promisify.custom] = async (...args) => {
        executions.push(args);
        return { stdout: '', stderr: '' };
    };
    const vscode = {
        workspace: {
            workspaceFolders: [folder],
            getConfiguration: () => ({ get: () => [] }),
            createFileSystemWatcher(pattern) {
                watchers.push(pattern);
                return { ...disposable(), onDidChange: disposable, onDidCreate: disposable, onDidDelete: disposable };
            },
            onDidChangeWorkspaceFolders: disposable,
        },
        window: {
            createOutputChannel: () => ({ ...disposable(), appendLine() {} }),
            createStatusBarItem: () => {
                const item = { ...disposable(), show() {}, hide() {} };
                statusItems.push(item);
                return item;
            },
            onDidChangeActiveTextEditor: disposable,
            showErrorMessage: async message => { errors.push(message); },
            showInformationMessage: async () => {},
            showQuickPick: async choices => choices.find(choice => choice.label === analysisChoice),
        },
        commands: {
            executeCommand: async () => {},
            registerCommand: (name, handler) => { commands.set(name, handler); return disposable(); },
        },
        tasks: {
            taskExecutions: busy ? [{ task: { scope: folder } }] : [],
            fetchTasks: async () => [...['PC', 'HW'].flatMap(target => [
                ...['Debug', 'Release'].map(config => ({ name: 'TTC: Build ' + target + ' ' + config, scope: folder })),
                { name: 'TTC: Clean ' + target, scope: folder },
            ]), ...['TTC: Lint', 'TTC: Run CUnit']
                .map(name => ({ name, scope: folder }))],
            executeTask: async task => { tasksRun.push(task.name); },
        },
        debug: {
            activeDebugSession: debugging ? {} : undefined,
            registerDebugConfigurationProvider: (_, value) => { provider = value; return disposable(); },
            registerDebugAdapterTrackerFactory: (_, value) => { tracker = value; return disposable(); },
        },
        StatusBarAlignment: { Left: 1 },
        Uri: { file: fsPath => ({ fsPath }) },
        RelativePattern: class { constructor(base, pattern) { this.base = base; this.pattern = pattern; } },
    };
    // Substituer la selection sans ecrire dans le vrai match-selection.json de l'utilisateur.
    const mockedFs = { ...fs, readFileSync(file, ...args) {
        if (String(file).endsWith('match-selection.json')) return JSON.stringify({ Mode: mode, Configuration: buildConfiguration });
        return fs.readFileSync(file, ...args);
    } };
    // Neutraliser les modules ayant des effets externes ; conserver les modules Node usuels.
    const sandbox = { module: { exports: {} }, require(name) {
        if (name === 'vscode') return vscode;
        if (name === 'fs') return mockedFs;
        if (name === 'child_process') return { execFile };
        if (name === './auto-update') return { startAutoUpdate() {} };
        if (name === './commit-message') return { createCommitGenerator: () => async () => {} };
        return require(name);
    } };
    vm.runInNewContext(fs.readFileSync(path.join(__dirname, '../extension.js'), 'utf8'), sandbox);
    const api = sandbox.module.exports.activate({ subscriptions: [] });
    return { api, provider, tracker, folder, watchers, errors, executions, tasksRun, statusItems, commands };
}

/** Fournit le minimum d'un launch.json PC pour tester la resolution du profil GDB. */
function configuration() {
    return { name: 'MATCH PC Debug', type: 'cppdbg', request: 'launch', program: 'TTC2038.exe', miDebuggerPath: 'gdb.exe', preLaunchTask: 'TTC: Build PC Debug' };
}

test('le selecteur surveille le meme fichier que Match.ps1', () => {
    const result = activate();
    assert.equal(result.api.selectedMode(result.api.currentProject()), 'PC');
    assert.ok(result.watchers.some(w => w.pattern === 'match-selection.json' && w.base.fsPath.endsWith('.vscode')));
});

test('GDB refuse le mode HW avant tout lancement', async () => {
    const result = activate({ mode: 'HW' });
    assert.equal(await result.provider.resolveDebugConfiguration(result.folder, configuration()), null);
    assert.equal(result.executions.length, 0);
    assert.match(result.errors[0], /Selectionner PC/);
});

test('GDB conserve le preLaunchTask natif sans controle PowerShell prealable', async () => {
    const result = activate();
    const resolved = await result.provider.resolveDebugConfiguration(result.folder, configuration());
    assert.equal(resolved.program, 'TTC2038.exe');
    assert.equal(resolved.stopAtEntry, true);
    assert.equal(resolved.preLaunchTask, 'TTC: Build PC Debug');
    assert.equal(result.executions.length, 0);
});

test('Build et Clean choisissent les taches natives du profil selectionne', async () => {
    for (const mode of ['PC', 'HW']) {
        for (const buildConfiguration of ['Debug', 'Release']) {
            const result = activate({ mode, buildConfiguration });
            await result.commands.get('matchTtcControls.build')();
            await result.commands.get('matchTtcControls.clean')();
            assert.deepEqual(result.tasksRun, ['TTC: Build ' + mode + ' ' + buildConfiguration, 'TTC: Clean ' + mode]);
            assert.equal(result.executions.length, 0);
            assert.deepEqual(result.errors, []);
        }
    }
});

test('le filtre GDB conserve les journaux applicatifs et les evenements stopped', () => {
    const result = activate();
    const tracker = result.tracker.createDebugAdapterTracker({ name: 'MATCH PC Debug', workspaceFolder: result.folder });
    const message = { type: 'event', event: 'output', body: { category: 'console', output: '-thread-selected,id="1"\nERR LIN\n' } };
    tracker.onDidSendMessage(message);
    assert.equal(message.body.output, 'ERR LIN\n');
    const stopped = { type: 'event', event: 'stopped', body: { reason: 'breakpoint', threadId: 1 } };
    tracker.onDidSendMessage(stopped);
    assert.equal(stopped.body.threadId, 1);
});

test('un seul bouton Analyse et aucun bouton ChatGPT en bas', () => {
    const result = activate();
    const commands = result.statusItems.map(item => item.command);
    assert.ok(commands.includes('matchTtcControls.analyse'));
    for (const name of ['lint', 'commitMessage']) {
        assert.ok(!commands.includes('matchTtcControls.' + name));
        assert.ok(result.commands.has('matchTtcControls.' + name));
    }
});

test('Analyse lance uniquement PC-lint avec la selection HW ou PC', async () => {
    for (const mode of ['PC', 'HW']) {
        const result = activate({ mode });
        await result.commands.get('matchTtcControls.analyse')();
        assert.deepEqual(result.tasksRun, ['TTC: Lint']);
        assert.equal(result.executions.length, 0);
        assert.ok(!result.commands.has('matchTtcControls.cppcheck'));
        assert.ok(!result.commands.has('matchTtcControls.cppcheckMisra'));
    }
});

test('le bouton CUnit lance la tache PC CUnit du projet', async () => {
    const result = activate();
    const command = 'matchTtcControls.cunit';
    assert.ok(result.statusItems.some(item => item.command === command));
    await result.commands.get(command)();
    assert.deepEqual(result.tasksRun, ['TTC: Run CUnit']);
});

