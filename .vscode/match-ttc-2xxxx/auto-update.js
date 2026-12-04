/**
 * @file auto-update.js
 * @brief Synchronisation du VSIX local avec les sources des projets TTC-2XXX ouverts.
 * @author oba Arquus
 * @version 0.8.1
 * @date 2026-10-18
 * @par Evolution
 * - 2026-10-18 : Sources, installateur et VSIX recherches sous .vscode a la racine du depot.
 * - 2026-10-18 : Synchronisation du generateur de commit et des pictogrammes ChatGPT integres.
 * - 2026-10-16 : Verification au demarrage, surveillance des sources et installation dans le profil actif.
 */
'use strict';

const fs = require('fs');
const path = require('path');
const { createHash } = require('crypto');

// Garder cette liste coherente avec l'installateur : seuls ces fichiers constituent le VSIX.
const packageFiles = ['package.json', 'extension.js', 'auto-update.js', 'commit-message.js', 'README.md',
    'resources/chatgpt-light.svg', 'resources/chatgpt-dark.svg'];

/** Identifie un paquet TTC valide et son contenu ; ignore les metadonnees ajoutees par VS Code. */
function snapshot(directory) {
    const manifest = JSON.parse(fs.readFileSync(path.join(directory, 'package.json'), 'utf8').replace(/^\uFEFF/, ''));
    if (manifest.name !== 'match-ttc-2xxxx' || manifest.publisher !== 'ttc-local' ||
        !/^\d+\.\d+\.\d+$/.test(manifest.version)) return undefined;
    const hash = createHash('sha256');
    for (const file of packageFiles) {
        hash.update(file + '\0');
        if (file === 'package.json') {
            // VS Code reformate le manifeste et y ajoute ses metadonnees d'installation.
            const { __metadata, ...content } = manifest;
            hash.update(JSON.stringify(content));
        } else {
            hash.update(fs.readFileSync(path.join(directory, file), 'utf8').replace(/\r\n/g, '\n'));
        }
    }
    return { version: manifest.version, fingerprint: hash.digest('hex') };
}

/** Compare numeriquement les trois composantes de versions deja validees par snapshot. */
function compareVersions(left, right) {
    const a = left.split('.').map(Number);
    const b = right.split('.').map(Number);
    for (let index = 0; index < 3; index++) {
        if (a[index] !== b[index]) return a[index] - b[index];
    }
    return 0;
}

/** Surveille les sources locales et serialise les mises a jour dans un workspace approuve. */
function startAutoUpdate(context, { vscode, getProjects, executeFile, output }) {
    // Le mode de developpement utilise directement les sources sans copie installee.
    if (!context.extensionPath || !vscode.workspace.isTrusted || context.extensionMode === vscode.ExtensionMode?.Development) {
        return { async check() {}, dispose() {} };
    }
    let installed = snapshot(context.extensionPath);
    let disposed = false;
    let timer;
    let running;
    let pending = false;
    const watchers = [];

    /** Prepare le meilleur candidat sans retrogradation, puis installe si ses sources sont stables. */
    async function update() {
        if (disposed || !installed) return;
        let candidate;
        for (const project of getProjects()) {
            const repositoryRoot = path.basename(project.root).toLowerCase() === 'c0_c' ? path.dirname(project.root) : project.root;
            const directory = path.join(repositoryRoot, '.vscode', 'match-ttc-2xxxx');
            if (path.resolve(directory) === path.resolve(context.extensionPath)) continue;
            try {
                const local = snapshot(directory);
                if (!local || compareVersions(local.version, installed.version) < 0) continue;
                if (!candidate || compareVersions(local.version, candidate.version) > 0) {
                    candidate = { ...local, project, directory, repositoryRoot };
                }
            } catch (error) {
                // Un checkout Git peut presenter des fichiers incomplets pendant un instant.
                output.appendLine('Verification de mise a jour differee : ' + error.message);
            }
        }
        if (!candidate || candidate.fingerprint === installed.fingerprint) return;
        output.appendLine('Preparation automatique de Match_ttc_2xxxx ' + candidate.version + ' : ' + candidate.directory);
        const result = await executeFile('powershell.exe', ['-NoProfile', '-ExecutionPolicy', 'Bypass', '-File',
            path.join(candidate.repositoryRoot, '.vscode', 'Install-VsCodeControls.ps1'), '-BuildOnly'],
        { cwd: candidate.repositoryRoot, windowsHide: true });
        if (result.stdout) output.appendLine(result.stdout);
        // Ne pas installer un paquet dont les sources ont change pendant sa preparation.
        if (disposed) return;
        if (snapshot(candidate.directory)?.fingerprint !== candidate.fingerprint) {
            pending = true;
            return;
        }
        const vsix = path.join(candidate.repositoryRoot, '.vscode', '.cache', 'packages', 'match-ttc-2xxxx-' + candidate.version + '.vsix');
        await vscode.commands.executeCommand('workbench.extensions.installExtension', vscode.Uri.file(vsix));
        installed = candidate;
        output.appendLine('Mise a jour locale installee : ' + candidate.version + '. Recharger la fenetre pour l\'activer.');
        void vscode.window.showInformationMessage(
            'Match_ttc_2xxxx a ete mis a jour. Recharger la fenetre pour activer la nouvelle version.',
            'Recharger la fenetre'
        ).then(choice => {
            if (!disposed && choice === 'Recharger la fenetre') {
                return vscode.commands.executeCommand('workbench.action.reloadWindow');
            }
        }).catch(error => output.appendLine('Rechargement : ' + error.message));
    }

    /** Regroupe les demandes simultanees ; une modification en cours provoque un nouveau passage. */
    function check() {
        if (disposed) return Promise.resolve();
        pending = true;
        if (!running) {
            running = (async () => {
                while (pending && !disposed) {
                    pending = false;
                    try { await update(); }
                    catch (error) { output.appendLine('Echec de mise a jour locale Match_ttc_2xxxx : ' + error.message); }
                }
            })().finally(() => { running = undefined; });
        }
        return running;
    }

    /** Attend la fin d'une rafale de sauvegardes avant de recalculer l'empreinte du paquet. */
    function schedule() {
        clearTimeout(timer);
        if (!disposed) timer = setTimeout(() => { void check(); }, 1500);
    }

    /** Reconstruit les observateurs des seuls fichiers embarques dans les projets ouverts. */
    function watchProjects() {
        watchers.splice(0).forEach(watcher => watcher.dispose());
        for (const project of getProjects()) {
            const repositoryRoot = path.basename(project.root).toLowerCase() === 'c0_c' ? path.dirname(project.root) : project.root;
            const watcher = vscode.workspace.createFileSystemWatcher(new vscode.RelativePattern(
                vscode.Uri.file(repositoryRoot), '.vscode/match-ttc-2xxxx/{' + packageFiles.join(',') + '}'));
            watcher.onDidChange(schedule);
            watcher.onDidCreate(schedule);
            watcher.onDidDelete(schedule);
            watchers.push(watcher);
        }
        schedule();
    }

    context.subscriptions.push(vscode.workspace.onDidChangeWorkspaceFolders(watchProjects));
    // Rattrape aussi les changements survenus pendant que la fenetre etait inactive.
    context.subscriptions.push(vscode.window.onDidChangeWindowState(state => { if (state.focused) schedule(); }));
    const controller = {
        check,
        dispose() {
            // Un paquet en preparation ne doit plus etre installe apres la fermeture du controleur.
            disposed = true;
            clearTimeout(timer);
            watchers.splice(0).forEach(watcher => watcher.dispose());
        },
    };
    context.subscriptions.push(controller);
    watchProjects();
    return controller;
}

module.exports = { startAutoUpdate };
