# Interfaces

Pour les outils TRACE32, installer la dépendance optionnelle dans l'environnement
du dépôt. Les commandes suivantes partent de la racine du dépôt générique.

```powershell
python -B -m venv .venv
.\.venv\Scripts\python.exe -B -m pip --no-cache-dir install -r Interfaces/requirements-trace32.txt
.\.venv\Scripts\python.exe -B -c "import lauterbach.trace32.rcl"
.\.venv\Scripts\python.exe -B -m Interfaces.Trace32Probe
```

Pour une installation hors ligne, utiliser la roue `lauterbach_trace32_rcl`
fournie avec TRACE32 dans `demo/api/python/rcl/dist`. [Documentation Lauterbach](https://pyrcl.readthedocs.io/en/latest/sub/installation.html)

TRACE32 status-only adapter: `python -B -m Interfaces.Trace32Probe` from the framework root. Default localhost TCP 20000 matches the existing BMS bench runner. Explicit --port and --protocol allow the existing local RCL endpoint. Requires lauterbach.trace32.rcl and an already running PowerView session. No debugger startup, command execution, attach, reset, core selection, FLASH writes or memory reads. Status observations are not physical ECU identity and never authorize hardware execution. The adapter deliberately rejects non-running states rather than altering them.

Provenance: OliviezGit/BMS_MultiC at faa6101dfa698a5f848080ce1243bd8bbec01312, Test_Auto/Dataset/RunDatasetTests.py (target_power, target_state, connect_trace32) and RunFullCampaign.py (require_flash_idle). The TTC2390 native CMM configures TC397X and calls SYStem.Up, so it is not used as a read-only identity probe. A validated silicon/product identifier is still required. Remaining Vector CAN, UDS and USB relay adapters are pending.

## Silicon and MSW evidence
From the framework root, run `python -B -m Interfaces.Trace32Readback --silicon` against an existing running session. To compare the exact compiled MSW, supply `--artifacts <native-build-directory>` instead. This explicit read-only mode does not imply the native VS Code configuration matches the chosen artifact directory. It requires a clean MAP/ELF/HEX audit, compares the MAP bank size to the silicon FSIZE, excludes FDS and reads only represented HEX bytes through the uncached PFLASH alias, in 4 KiB chunks. It does not claim that HEX holes or the rest of FLASH match. All failures block; no programming or recovery. A mismatch or read error requires investigation, not automatic retry. Product identity remains NOT_VERIFIED.

Source: native MATCH V_01_04 tc36x.cmm and tc39x.cmm ReadChipId (SCU_CHIPID 0xF0036140, CHREV bits 5:0, FSIZE bits 27:24) and FLASH Declaration; BMS_MultiC pinned baseline read_bytes, runs, confirm_msw, decode_integer. Native PREPAREONLY resets the target and disables watchdogs; it is deliberately not called by this read-only tool. No automated initialization or campaign execution is enabled.
