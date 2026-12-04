# BMS_MultiC automated bench campaign

The TTC2038 campaign validates the current App01/App02 firmware.
Scripts and host tests live in `Test_Auto/Dataset`; generated evidence lives in
`Test_Auto/Dataset/Generated` (Campaign, Results, Archives). The Excel DST remains
in `Dataset/Output`. Preserve old evidence separately; never reuse it as a new PASS. The nominal DST is the Excel macro output from
`Dataset/Calibration.BMS_MultiC.xlsm`. Preparation checks the workbook,
calibration mapping, both 4 KiB blocks, their CRC32 and pair SHA-256. It creates
complete bench FDS images with zero-filled sector tails and freezes the workbook,
HEX, ELF and DBMX in the campaign folder.

Run these commands from the repository root in PowerShell. Use Python with
`pyelftools`, `lauterbach.trace32.rcl` and `python-can` available for live runs.
TRACE32 defaults to local RCL TCP port 20000. CAN0 uses the Vector XL driver,
logical CANalyzer CH3 at 500 kbit/s. Select the corresponding physical
interface in Vector Hardware Config. If the installed Vector XL DLL is outside
the normal search path, pass its directory with `--vector-dll-dir`.

## Prepare and verify offline

Generate `Dataset/Output/DST.BMS_MultiC.hex` with the Excel macro and build the
native TTC2038 firmware to obtain `TTC2038.hex` and `TTC2038.elf`. Pass `--dst`
if the workbook saved the file elsewhere. Use a fresh output directory for
each preparation.

    python -B .\Test_Auto\Dataset\PrepareDatasetTests.py
    $env:PYTHONPATH = (Resolve-Path .\Test_Auto\Dataset).Path
    python -B -m unittest discover -s .\Test_Auto\Dataset\tests

The default main matrix is representative: nominal/alternate calibrations,
local CRC, compatibility and range faults, revision/pair mismatches and
programmed zero sectors. Use `--exhaustive` only for deliberate extended
fixture qualification; per-slot bounds, per-byte identity mutations and the
Cartesian fault matrix belong primarily in PC tests. The
manifest identifies cases requiring physical or PC-only fault injection.
For App01 failures, App02 remains unchecked because there is no validated
candidate. Each runnable case specifies the expected runtime state, DTCs,
F182 response, and available NvMem identity markers. A rejected pair must
leave the business gates and LIN disabled.

## Run on the isolated TTC2038 bench

The main runner compares the loaded MSW with the native HEX before writing
FDS. Use `--case nominal_excel` for the first programmed trial. Omit `--case`
to run the complete generated matrix. Use `--case pending` to resume only
unvalidated or failed standard HW cases (including missing CAN evidence when
`--can-check` is set). Selected runs retain unselected raw evidence. The report
separates the last selection from cumulative PASS/FAIL/PENDING and PC_ONLY,
HW_COMPLEMENTARY, BLOCKED. Complementary means a separate HW procedure exists;
its verdict is not inferred from the standard campaign. A manifest and executable
criteria fingerprint bind retained evidence; changed inputs or criteria require a
fresh campaign directory. Legacy evidence is revalidated against its frozen
manifest, not reconstructed from old console output. `--observe --case <name>` collects
evidence for an already programmed case. The TRACE32 setup may reset the
target if multicore access needs initialization.

    python -B .\Test_Auto\Dataset\RunDatasetTests.py .\Test_Auto\Dataset\Generated\Campaign --program --can-check --case nominal_excel
    python -B .\Test_Auto\Dataset\RunDatasetTests.py .\Test_Auto\Dataset\Generated\Campaign --program --can-check

`VerifyDatasetResults.py` checks RAM, programmed bytes, UDS F180/F181/F182,
DM1 and CAN0 `Message_02` evidence. `ArchiveDatasetEvidence.py` archives a
complete runnable matrix after verified nominal restoration. It requires the
CAN and MATCH error evidence for each runnable case. Case counts come from
the manifest.

The routine complementary campaign includes MSW/DST preservation, vehicle
mode, normal and fast K15 transitions, K30 restart, UDS reset, programmed-zero
FDS and interruption between sectors. `all` and `pending` exclude erased FDS,
active-write interruption and sync-loss injection. Those experimental cases
require explicit selection; they are not routine qualification. Independent
CPU resets are blocked because no native MATCH reset interface is qualified.
K15 hold/fast transition evidence applies to the temporary bench firmware,
not automatically to release firmware. It writes reports to `Test_Auto/Dataset/Generated/Results`. Without a
relay selected the operator follows the power prompts. `--case` accepts
`pending`, `blank`, `erased` or comma-separated case names.

    python -B .\Test_Auto\Dataset\RunDatasetTests.py --final-hw --program --case vehicle_mode_restart

The FLASH interruption verdict stays `REVIEW` until an active Flash write
is independently observed. TRACE32 VTref, a relay output state and a command
error cannot prove a physical Flash page was busy. The physical erased-sector
cases retain separate trap captures when the ECU cannot reach diagnostics.
CAN1 and LIN traffic require separate bus instrumentation. Test_Auto checks the
LIN gate through the App01 runtime state.

## USBRelay2

| Supply | Relay output | Contact | Energized |
| --- | --- | --- | --- |
| K30 (+BAT) | R1 | NO | K30 applied |
| K15 (ignition) | R2 | NO | K15 applied |

The driver targets the dcttech `USBRelay2` HID device (`16C0:05DF`), as
reported for Walfront ASIN `B082SQ6DL2`. It reads the board ID and output bits
through Windows HID. The board ID selects one relay device. The utility records
relay output readback, and the runner records target power independently
through TRACE32. [Windows HID feature API](https://learn.microsoft.com/en-us/windows-hardware/drivers/ddi/hidsdi/nf-hidsdi-hidd_setfeature)

Use `--relay-list` to find the board ID. A final HW campaign with
`--relay-id` accepts either initial output state and establishes a
fresh cold startup automatically: K15 OFF, K30 OFF, confirm VTref OFF,
hold OFF for 1 s, K30 ON, K15 ON, confirm VTref ON, settle and validate
fresh CAN/BRBL identity. The standalone relay commands remain available
for contact checks. Only use this cold startup on the isolated bench
with no other FLASH programming operation in progress.


    python -B .\Test_Auto\Dataset\RunDatasetTests.py --relay-list
    python -B .\Test_Auto\Dataset\RunDatasetTests.py --relay-id ABCDE --relay-set K30 ON
    python -B .\Test_Auto\Dataset\RunDatasetTests.py --relay-id ABCDE --relay-set K15 ON
    python -B .\Test_Auto\Dataset\RunDatasetTests.py --final-hw --program --case battery_cut_restart --relay-id ABCDE

To run the ten routine physical power-transition scenarios without manual
switching, select the board explicitly and use:

    python -B .\Test_Auto\Dataset\RunDatasetTests.py --final-hw --program --can-global-index 2 --relay-id ABCDE --case power

This profile includes Vehicle Mode, normal and Fast K15, battery restart,
both CRC restart cases, all three zero-programmed FDS cold boots and the
interruption between completed FDS commits. It excludes physically erased
sectors, independent core reset and active FLASH interruptions.
Before connecting the ECU, verify the exact HID identity, each contact and
channel independently using a meter, the DC rating/inrush of the contacts
and an appropriate fuse. Relay readback is not proof of actual K15/K30
voltage. An interrupted or failed campaign may leave outputs in their last
commanded state: inspect the bench before further FLASH operations. Never
automatically re-energize a target with uncertain FLASH state.
Fast K15 continues live phase acquisition after the relay is switched ON;
missed phases still produce REVIEW under the existing criteria.
All direct K30 power cycles (including NvMem, erased/zero FDS, recovery
and active FLASH interruption) use the same one-second discharge hold
after confirmed VTref OFF and refuse early re-energization. The report
records `k30_off_hold` with the requested duration, elapsed time and
status. K15-only cycles, including Fast K15 and Vehicle Mode, retain
their existing timing and phase criteria. Automatic relay cycles do
not request manual ON actions. All automatic relay ON confirmations use
a 10 s VTref timeout, and direct K30 OFF confirmation also uses 10 s.
Automatic K15 shutdown and Fast K15 shutdown observation use 20 s;
automatic Fast K15 RUN recovery uses 20 s. Manual power and phase
observation limits remain unchanged. After restart the DM1 wait is
20 s, and coordinated warm reset observation is 20 s. POWER and DM1
waits report start, elapsed progress every 2 s, and confirmation or
timeout. The existing physical pulse, discharge, stabilization, UDS
and native FLASH command timings are unchanged. These bench limits
must be validated with the actual application including NvMem shutdown.
Warm reset, Fast K15 recovery, shutdown, physical erase, FLASH commit
and diagnostic attach also identify their active stage. UDS verbose output includes the
response timeout; no new authentication data is printed. Timing sweeps
retain their existing rate-limited output and quiet UDS transport.

For the active FLASH interruption cases, add `--relay-flash-cut-delay` with
the intended delay in seconds from the native commit launch. The runner
cancels the planned cut if the native command returns first. A missing
delay is explicitly BLOCKED for the two active-write cases; other
selected cases still run. Normal FDS and MSW commit durations are printed
individually; use these bench measurements to select a deliberate cut
delay for each type of commit. The interruption report records the
requested delay, commit elapsed time, relay command timing (when issued),
and whether a physical OFF was observed or the cut was cancelled. A
failed or still-staged commit with no cut aborts without another write.
Neither elapsed time nor a native command error proves physical page BUSY:
active-write attempts remain REVIEW unless stronger evidence is available.
The exact board, relay wiring, VTref acquisition and cutoff timing must
be checked on the bench.

## Coverage and limitations

The existing native CUnit dataset-write tests cover separate list stores,
part number, App02 DID storage, rejection/rollback and shutdown. Host Python
unit tests validate fixture generation and selection, not ECU behavior. Do
not add a second implementation of native MATCH NvMem/IPC. Diagnostic write
persistence on real hardware remains a separate qualification requirement:
use authorized UDS access, verify readback before/after K30 and warm reset,
and distinguish a same-identity restart from a changed DST. The fixture RAM
oracle assumes the nominal calibration has not been changed by diagnostics.

The `warm_reset_*` cases send UDS `11 03` and require `51 03` followed by a
coordinated restart of App01 and App02 (`reset_scope` `App01+App02`): App01
leaves RUN through native shutdown and announces `DATASET_LIFECYCLE_WARM_RESET` (2)
in `RamSharedParameters.u8DatasetLifecycleRequest` while its validity is still
published; App02 acknowledges it in `RamDatasetStatusApp02.u8DatasetLifecycleAck`
and runs its own native `vCoreShutDownByCommand()`. App01 waits for this
acknowledgement for at most 1 s (SigDelay TON, hard limit 200 calls), withdraws
the announcement after its restart and clears its `m_boRevoked` latch only when
the exchange is closed. A K15 shutdown uses `DATASET_LIFECYCLE_SHUTDOWN` (1),
never triggers a commanded shutdown and keeps latches across Fast T15.
Each application must show 8 -> 9 -> 0..7 -> 8,
App02 entering phase 9 no earlier than App01, power stays ON (no ECU reset),
and both `m_boRevoked` latches must read 0 with the expected
`m_boReady`/Dataset state, `m_tLife.eStep` = 0 (IDLE) and lifecycle
request/acknowledgement fields = 0 in both lists. App02 remaining in RUN, or restarting without its
own phase 9, can never give a PASS. Earlier App01-only PASS results are
re-qualified as REVIEW. Qualify the cases without the temporary 3 s bench delay.

### UDS pacing and interrupted standard runs

Independent read-only UDS transactions are spaced by 200 ms after completion
or failure (experimental bench mitigation for intermittent F181 timeouts).
The 3 s response timeout, immediate ISO-TP Flow Control and strict verdicts
remain unchanged. No automatic retry hides a missing reply.

`--case pending --program --can-check` accepts an ABORTED standard run only
if nominal restoration was recorded PASS. Before any new FLASH operation it
checks the current MSW, nominal FDS readback, RAM/PDT and CAN preflight.
An uncertain restoration remains blocked. Because the executable criteria
fingerprint includes the changed runner and CAN acquisition, prepare a fresh
campaign directory; do not delete or edit the old evidence contract.

### Shared dataset identity oracle

The shared SHA256 arrays are checked byte-for-byte whenever their owner
publishes a candidate with a nonzero revision, even before application of
its parameters. With revision zero, the shared identity is not usable:
DBMX initializes these arrays to 1 and the native publisher may return
without clearing them; explicit revocation can clear them to zero. The
standard cold-start oracle therefore does not require any byte pattern for
an unpublished shared identity. Revision, validity, local status, internal
32-byte identity, synchronization, readiness and CAN/DTC checks remain
mandatory. This is a test oracle change, not a change to ECU behavior.

### Independent UDS transport diagnostic

Run on the isolated, powered bench with no other diagnostic client sending
requests. This tool reuses CanEvidence without changing campaign criteria.
It does not connect to TRACE32 or modify ECU FLASH, session or security state.

```powershell
python -B .\Test_Auto\Dataset\DiagnoseUds.py --count 100 --mode sequence --can-global-index 2 --label loaded
python -B .\Test_Auto\Dataset\DiagnoseUds.py --count 100 --mode f181 --can-global-index 2 --label loaded
python -B .\Test_Auto\Dataset\DiagnoseUds.py --count 100 --mode sequence --can-global-index 2 --label quiet
```

For the quiet comparison, stop external simulated business traffic but keep
the ECU powered and its native DM1 active. Each request is scheduled once.
Timeouts are counted, not retried. The 200 ms interval is unchanged.
The JSON in Generated/Diagnostics contains per-DID rates, observed ISO-TP
stages, raw failed transactions, all decoded ECU DM1 DTCs and native
CAN/DMx/UDS SPNs. A missing DM1 DTC does not exclude transient internal
overflow (debounce or publication may hide it). TX records represent host
send calls, not independent bus acknowledgements. For proof of actual
on-wire TX, use a passive CANalyzer trace. The tool does not read internal
MATCH buffers or certify dataset behavior.


### UDS progressive load sweep (read-only)

Archive existing HW evidence using its original verification scripts before
updating the runner, since CanEvidence.py participates in the criteria hash.
On a nominal powered isolated bench, leave external CANalyzer traffic active
but disable other diagnostic clients. The command below sends 1000 sequences
per stage, 3000 requests per stage and 18000 requests overall:

```powershell
python -B .\Test_Auto\Dataset\DiagnoseUds.py --load-sweep --count 1000 --mode sequence --can-global-index 2 --label loaded_sweep
```

Stages: 200, 100, 50, 20, 10, 0 ms after completion of each previous
transaction. No deliberate DM1 wait or per-request disk/console I/O during
these stages; the shared receive loop passively records complete DM1, even
across consecutive requests. ISO-TP FC (BS=0, STmin=0) and the response
 timeout are unchanged. Stage boundaries checkpoint JSON; abrupt host loss
can lose the active stage. Timeout samples are not retried. A CAN/transport
exception stops the sweep. A stage passes only with all scheduled positive,
stable responses, observed DM1 and no monitored native/Dataset DTC or CAN
error; absent DM1 is REVIEW if all responses were otherwise conforming.
Host timing and request rate are measured, not guaranteed CAN wire timing.
The ordinary diagnostic (including its 1.1 s DM1 windows) is unchanged.


### Vector XL shared access and load progress

Start CANalyzer measurement on the selected physical CAN channel at the
expected bitrate before using `--can-shared`. The Python port requests no
initialization access, remains able to send and receive, and does not
change channel timing. The active channel and bitrate are checked before
opening; unexpected init permission is rejected. Keep CANalyzer running
and disable its diagnostic requests while Python is testing UDS.
Omit `--can-shared` for the previous standalone connection. This option
is available to both the dataset HW runner and UDS diagnostic.

```powershell
python -B .\Test_Auto\Dataset\DiagnoseUds.py --load-sweep --count 1000 --mode sequence --can-global-index 2 --can-shared --progress-every 100 --label loaded_sweep
```

The sweep displays stage, completed requests, positive responses, timeouts,
other errors, request rate and estimated remaining stage time every 100
requests (or approximately 10 s, after a transaction completes).
There are no new sleeps, per-request disk writes or DM1 waits. Console
output may cause a small measured host timing disturbance; use
`--progress-every 0` for strict timing characterization without intermediate
output. Stage checkpoints remain unchanged.


### RAM publication loss characterization

The `sync_loss_after_ack` case uses a single live RAM write per direction.
The publisher can restore its validity bit before TRACE32 observes it.
Record the owner bit, receiver copy and receiver revocation latch; a receiver
effect yields REVIEW, and an unobserved receiver effect yields BLOCKED rather
than an ECU functional FAIL. Both directions are attempted and nominal
FLASH/RAM/CAN recovery is required after each injection. A debugger, power
or recovery error still aborts the campaign. This does not establish a
physical MATCH synchronization outage or qualify the ECU as PASS.


### Remaining qualification (exclude Fast K15)

```powershell
python -B .\Test_Auto\Dataset\RunDatasetTests.py --final-hw --program --can-global-index 2 --can-shared --case remaining
```

Seven explicit cases, in order: UDS/NvMem persistence, sync loss, active DST
and MSW interruption, three physically erased FDS cases. Existing native
MATCH UDS/NvMem paths are used. The two scalar write DIDs are 0x0016
(App01) and 0x0022 (App02); F182 and the generated Part Number are read-only.
The approved local BRBL JSON supplies the native SecurityAccess; a refusal
is BLOCKED, never bypassed. For immediate persistence, the first K30 cut
precedes any warm reset or normal KL15 shutdown. Both applications must be
in RUN at the cut. Warm reset is checked afterwards. Restore the original
values using native UDS and verify them after another direct K30 cycle.
Uncertain write or failed recovery stops the campaign; do not program over
unknown NvMem state.
Manual K30 cuts remain experimental; late cuts do not demonstrate active
Flash interruption. Sync injection now uses a bounded repeat at the owner
publication, not the consumer. Erased-sector diagnostics resolve base
symbols independently so one unavailable DWARF symbol cannot hide all RAM.


### Local BRBL SecurityAccess for NvMem persistence

The remaining profile loads the local BRBL JSON from `Brbl/Custom_Json`.
It lists every local JSON filename in alphabetical order, including when
only one file exists, and prompts for its number. Choose 0 to cancel
only the persistence test (BLOCKED); invalid selections prompt again.
For unattended runs, pass `--uds-key-json .\Brbl\Custom_Json\<actual-name>.json`
to skip the menu. The selected key table is reused for reauthorization
after K30 without another selection.
The key table schema is the existing generator's nine entries, four
uint32 words per sec_key. The default configured level is 0x0D; the
native application must accept it, otherwise the test is BLOCKED.
Only extended session 0x03 is requested, never programming session.
The XTEA algorithm and wire word order follow App01 UdsMngt.c. Secret
keys, seed and SendKey bytes are not retained in the Python report.
The external CANalyzer trace can still contain the authentication
exchange: keep that trace private. No automatic retry of a refused key.
After K30, authorize again before restoring any changed values.


The numbered BRBL menu is displayed before HW fixtures are generated.
The absolute search directory is derived from the location of
`Test_Auto/Dataset/UdsBenchSecurity.py`, never the current directory or
the temporary HW fixture directory. Only the selected JSON filename and
directory are recorded, not its contents. Cancellation or an empty
directory marks persistence BLOCKED while the other selected cases continue.


### Recover the original UDS test values after an interrupted trial

App01 explicitly waits for confirmation of its local Dataset list store;
App02 likewise confirms its own store for remote Dataset writes. A positive
UDS response requires the corresponding successful NvMem completion.
For recovery with the new immediate-store software, use a direct K30
OFF/ON with KL15 maintained ON, not a normal shutdown, then verify the
autonomous RAM/FLASH/CAN state. The recovery flag below accepts only a mismatch in the two
known test U8 values at entry, with all other RAM/PDT checks and
the reference MSW/FDS required to match. It restores the values
from the nominal manifest using the authorized native UDS path.

```powershell
python -B .\Test_Auto\Dataset\RunDatasetTests.py --final-hw --program --can-global-index 2 --can-shared --case remaining --restore-uds-nvm
```

This does not reprogram MSW/FDS for initial recovery. If direct K30
readback cannot restore nominal, abort; do not mask the persistence error.
Subsequent selected tests may program FLASH as already authorized by
their own cases.

First qualify the new MSW on its own, using the USB relay board's exact ID:

```powershell
python -B .\Test_Auto\Dataset\RunDatasetTests.py --final-hw --program --can-global-index 2 --can-shared --relay-id HURTM --case uds_nvm_persistence
```

Compile and load the matching new MSW before running the test. The test
must not be used to qualify the old App01 shutdown-only persistence.


Relay-controlled final HW startup is independent of the initial relay outputs.
A failed OFF or ON confirmation aborts before any FLASH programming.
The initial power transition is logged as `initial_relay_power`; it is
setup evidence, not the verdict of a lifecycle test. Manual campaigns
retain their original power-on prerequisite.


### Targeted retained-trap diagnostic (exact supplied TTC2038 ELF)

The physical erased-FDS cases additionally capture both private TTC2038
V_01_04 retained trap records in DLMU RAM: nominal baseline, immediately
after the autonomous diagnostic hot attach, and after the existing separate
debugger reproduction when performed. The capture is restricted to the
validated ELF SHA256 `31474777c1ee6a06cda8d4968ade51bed22b34dccbd8d7d9a836e4fc4955ef15`.
For a different ELF it is explicitly skipped; revalidate the addresses,
sizes and private record layout before enabling it for another build.
Each record is read twice; raw bytes, marker complement, candidate prefix,
and comparison to the nominal baseline are retained in the JSON report.
A candidate is not proof of a new trap or of an ECC cause; the complete
record, context, reset history and faulting instruction require review.
No FLASH read, BSP function call, trap clear, extra reset, breakpoint,
or change to the CAN/UDS qualification verdict is introduced. A missing
or unstable record does not change the existing test result. The
capture after hot attach is not a trace of the first fault.


### Verified hot attach and controlled first-trap reproduction

An Attach command alone is not evidence of debug access. Check target
state and both silicon CORE_IDs; retry DAP2 for up to 2 s (between RCL
calls), then JTAG with the same retry window. No reset in this stage.
If the erased-FDS functional diagnosis fails and no fresh class 4/TIN 6
record from the expected owner was obtained, or if both DM1 and UDS
liveness are absent, freeze the autonomous evidence then run a separate
controlled debugger reproduction. The exact ELF hash guard also applies
to the instruction addresses. On-chip program breakpoints on the owner
track before/after the copy, trap handler entry and its post-record
debug function, with at most two active at once. The observation window
is 20 s after Go; the existing native setup timeout is unchanged.
The JSON `controlled_reproduction` includes stop PCs, context, register
snapshots, retained records and cleanup errors. Only a confirmed stopped
PC at an armed address is labelled a hit. No software-breakpoint fallback.
Remove all attempted diagnostic breakpoints before native FLASH restoration;
if removal is uncertain, abort and require manual inspection. Use the
dedicated bench without pre-existing breakpoints at these addresses.
The separate reproduction never modifies the autonomous CAN/UDS verdict.


### Separate preparation for CAN-only industrial recovery (bench only)

Use a known nominal isolated ECU, with USB relay and an independent
UdsDownloader available. For example:

```powershell
python -B .\Test_Auto\Dataset\RunDatasetTests.py --final-hw --program --can-global-index 2 --can-shared --relay-id HURTM --case erased_FDS1 --prepare-can-recovery
```

The same mode accepts exactly one explicit erased_FDS0 or erased_FDS0_FDS1
case as well. Normal baseline RAM, FDS, MSW and CAN checks must pass. Before
erasing, the script exports the hash-verified full nominal DST to
`Generated/Recovery-<timestamp>/DST.BMS_MultiC.hex`. Erase is restricted
to the selected FDS sectors using the existing native TRACE32 adapter.
The script then leaves TRACE32 Down, sets K15 and K30 OFF, verifies both
relay states and VTref OFF, holds discharge for the normal 1 s, and exits
without restoring or restarting. The JSON report is named Recovery-*.json,
not HW-*.json, and records AWAITING_CAN_RECOVERY / NOT_RUN; PREPARED is not a
functional PASS. Never run ordinary tests until nominal recovery is complete.
Disconnect the TRACE32 probe, select only the exported DST as factory
settings in the authorized UdsDownloader, start its bootloader connection
procedure, and restore K30/K15 when requested. Preserve the downloader log.
No assumption is made that CAN recovery will succeed. If it fails, stop and
inspect the ECU before an explicitly authorized TRACE32 restoration.


### ECC remaining campaign (DIAG-B4/B5/B7/B8)

Run only the remaining lifecycle and RO cases, using the already programmed
new MSW. Do not rerun DIAG-B1/B2/B3 or their 60-second observations.

```powershell
python -B .\Test_Auto\Dataset\RunDatasetTests.py --final-hw --program --can-global-index 2 --can-shared --relay-id HURTM --case ecc_remaining
```

This selects `ecc_degraded_FDS0,ecc_degraded_FDS1,ecc_fd10_ro`. Each
degraded lifecycle case erases only its own FDS once, verifies autonomous
FD10/DM1, then reuses that fault for native UDS 11 03, Fast T15 and cold K30.
A live debugger attach is attempted only after the initial autonomous
evidence. It is never repaired by a forced Go/reset. Fast T15 reuses
the native phase observers with Ready=0. R_EMPTY after a soft restart
is allowed only with the same cached record and inhibit mask; a cold
restart must show a new R_OKAY. Each case restores nominal DST and
checks FD10 R_EMPTY, DM1 and business CAN. B5 stays REVIEW even if its
functional verdict passes: the physical reset count is not measured.
An incomplete phase trace is REVIEW, not PASS. No erased FLASH read.

The FD10 RO case uses the local BRBL JSON selection and existing native
SecurityAccess. It sends exactly the previously read 20 data bytes with
a full ISO-TP request, and requires NRC 31 or 33 after successful native
SecurityAccess and unchanged readback. This proves denial at the tested
security level; review generated PDT access rights separately. No arbitrary
DID writes are enabled.
Select `ecc_fd10_ro` alone to retry without erasing any FDS.

### DIAG-B6: independent downloader recovery verification

Use the existing explicit `--prepare-can-recovery` procedure above with
the new MSW. It leaves the target OFF and exports the known-good DST.
Use UdsDownloader to program only that DST with the debugger disconnected.
After the actual downloader completes, cold-cycle the ECU and use:

```powershell
$r=(Get-ChildItem .\Test_Auto\Dataset\Generated\Results\Recovery-*.json | Sort-Object LastWriteTime -Descending | Select-Object -First 1).FullName; python -B .\Test_Auto\Dataset\RunDatasetTests.py --verify-can-recovery "$r" --can-global-index 2 --can-shared
```

Optionally add `--downloader-log <path>` to bind the actual tool log by hash.
Verification is CAN-only, with the nominal reference taken from the
preparation report and the exported DST hash checked. FD10, F180/F181/F182,
DM1 and cyclic business CAN must be nominal. It does not automate or infer
the actual UdsDownloader write, verify FLASH bytes or count physical resets;
review the industrial tool log separately. Result: RecoveryVerification-*.json.


### Offline review of Fast T15 activation and FD10 rejection

Fast T15 initially restarts native diagnostics; two empty DM1s preceded
the correct BAM DM1s in the 2026-12-03 bench report. Only Fast T15 permits
an empty prefix, with the first expected complete DM1 within 5 s after
observed RUN and at least two expected DM1s. The same existing DM1 decoder
replays the recorded raw CAN frames; unexpected or disappearing diagnostics,
business CAN, wrong FD10, and CAN errors still fail. No tolerance is added
to other cases. An existing complete report can be re-evaluated without
power switching or FLASH:

```powershell
python -B .\Test_Auto\Dataset\RunDatasetTests.py --review-ecc-report .\Test_Auto\Dataset\Generated\Results\HW-20261203-205640-527830.json
```

The original report is untouched. A separately timestamped .ecc-review
JSON retains its hash and the revised sub-verdicts.


### DIAG-B6 : programmation UDS autonome du DST

Alternative autonome a UdsDownloader (aucun lien avec son executable, ses DLL
ou son depot). Le FDR TTC2038 est celui du paquet bootloader courant, sous
`Brbl/`. Le fichier initial fourni est
`Brbl/TTC_2038_Flash_Driver_Celestial-5.0.2.hex` (16 Kio en RAM 0x70104000).
Le mettre a jour avec le paquet TTControl lors d'un changement de bootloader ;
ne pas copier dans Test_Auto. Si plusieurs versions existent, selectionner
`--fdr` dans Brbl. Le JSON local est selectionne comme dans les tests UDS
existants, mais la cle boot de niveau 1 est utilisee, avec les sous-fonctions
et les CAN-ID boot lus dans ce JSON. Pas de secrets dans les journaux.

Apres preparation FDS (Recovery-*.json, TRACE32 debranche), lancer :

```powershell
python -B .\Test_Auto\Dataset\RunDatasetTests.py --recover-dst-uds .\Test_Auto\Dataset\Generated\Results\Recovery-20261203-210752-203658.json --program --can-global-index 2 --can-shared --relay-id HURTM
```

Le runner valide les HEX, leurs plages exactes et le hash du DST avant
d'activer les relais. Il connecte le boot via F518, identifie TTC2038/FD03,
ouvre la session programmation, authentifie le niveau 1, charge et valide
le FDR en RAM puis efface et programme uniquement les deux secteurs FDS.
Il exige la validation boot TTControl avant le reset. Ensuite cycle K30/K15
et verifie les DID F180/F181/F182/FD10, DM1 et CAN metier avec les CAN-ID
application. En cas d'erreur, aucune autre programmation ni reset automatique.
Le rapport RecoveryUDS-*.json conserve les preuves. Les readbacks des relais
ne constituent pas une mesure physique VTref. La compatibilite FDR/version
boot est assuree par le paquet TTControl choisi et l'acceptation du FDR par
le bootloader, pas par le nom du fichier. Pas de comparaison FLASH octet par
octet ni de comptage physique des resets. Premier essai HW a qualifier.

Le flag BRBL `dynamic_addr_enable` est accepte : le runner essaie uniquement
les CAN-ID exacts du JSON et exige une identification boot positive. Aucun
calcul de Node-ID, balayage, changement d'adresse ou tentative de cle
alternative. Si les pins modifient l'adresse effective et que F518 ne
repond pas, la connexion echoue sans programmation. Les erreurs de
validation JSON identifient le champ fautif sans afficher les cles.

### DIAG-B6-R : comparaison FLASH indépendante sans reprogrammation

Après un rapport `RecoveryUDS-*.json` COMPLETED / PASS, utiliser
`--verify-dst-flash-uds REPORT --relay-id HURTM --can-global-index 2 --can-shared`
(sans `--program`). La vérification rejoint le bootloader via F518, vérifie
le même numéro de série et le même profil BRBL, authentifie puis lit 32 Kio
avec 35/36/37 en fenêtres de 2 Kio, sans charger le FDR et sans effacement
ou téléchargement. Elle compare chaque octet aux deux secteurs du DST
préparé et enregistre les SHA256 et le premier écart dans `RecoveryReadback-*.json`.
Elle redémarre ensuite et contrôle de nouveau le nominal. Ce nouvel essai
n'est pas une lecture instantanée après programmation : il vérifie la FLASH
persistante après la récupération précédente. En cas de refus UDS ou d'erreur,
aucune reprogrammation automatique. Le reset physique reste non mesuré.

La lecture indépendante commence avec K30/K15 ON et le nominal vérifié par
CAN. Avant de couper K30, elle demande K15 OFF et attend le silence DM1
(maximum 20 s), qui n'est pas une preuve physique de fin de shutdown.
Après la lecture, le reset UDS 11 01 est demandé sans nouvelle coupure K30.
Voir [ECC_Qualification.md](ECC_Qualification.md) pour les résultats consolidés
et les preuves encore nécessaires à la qualification Safety.

### Qualification finale — interruption UDS (banc sacrifiable)

`QualificationFinal.py --readback REPORT` consolide la référence sans action
matérielle. Ajouter `--execute-uds --relay-id HURTM --can-shared` pour les
coupures DST/MSW avec le FDR courant et le JSON du rapport. TRACE32 doit être
débranché. `--kind DST` et `--cut fdr` permettent un premier essai limité.
Les six points sont : après validation FDR, après soumission de la requête
d'effacement (avant lecture de la réponse), après blocs acquittés franchissant
10/50/90 %, avant validation finale. Ces points sont des événements hôte,
pas des instants physiques d'écriture. Le MSW est limité aux segments natifs
validés et pages autorisées ; aucun accès aux trous ECC, FDS conservées pour
MSW. Avant et après chaque essai, comparaison des octets adressés MSW et des
32 Kio FDS, même série, nominal CAN. Après une coupure intentionnelle
confirmée par les relais et silence CAN, seule l'image interrompue est
reprogrammée. Une erreur inattendue stoppe le runner. Les verdicts restent
REVIEW pour la preuve FLASH BUSY, et aucun verdict Safety n'est déduit.
Le point 4 utilise le runner existant `--case sync_loss_after_ack` ; point 5
nécessite une trace de reset qualifiée, point 6 campagnes PC/HW séparées.

Le programme `QualificationFinal.py` accepte aussi `--execute-pc` (tests
Python et CUnit natifs) et `--execute-hw` (sonde reconnectée, matrice fraîche,
archive, complémentaires et injection sync renforcée). Séparer UDS et
TRACE32 en deux phases physiques ; le même `--readback` et `--resume` lient
les résultats. Un retour 0 signifie que les étapes demandées ont été
exécutées, non que la qualification Safety est PASS. `--resume` refuse un
rapport ABORTED. La perte réelle du transport et le comptage de resets
restent des preuves externes à obtenir ; le runner n'invente pas de PASS.

Exécution conseillée : lancer d'abord `--execute-uds --kind DST --cut fdr` ;
si la restauration est PASS, reprendre le rapport `QualificationFinal-*`
avec `--resume` et `--execute-uds` sans filtres pour les autres scénarios.
Les empreintes du FDR, du rapport de lecture, du rapport de récupération
et des scripts de décision doivent rester identiques pour reprendre une
campagne. Une reprise ne supprime pas de preuves et ne rejoue pas un
scénario déjà restauré avec verdict fonctionnel PASS. Ne pas reprendre
un rapport ABORTED. `qualification_status` est distinct du statut de
l'exécution. En cas d'incertitude sur le contenu ou la tension, arrêter.
