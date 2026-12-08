# Remote Dataset DID reads — candidate qualification

Single UDS instance App01, SA 0x11. No App02 UDS instance, no changes to PDT, Excel, native Core or BSP. App02 remains the owner and the existing owner write/commit path is untouched.

The App01 diagnostic callback exposes a statically mapped subset of the native read-only synchronized lists. It uses the generated access masks via boCoreCheckVarPermission, preserves local COM-ID precedence, never forwards App02 pointers, does not alter the safety gate, and does not write or store either DB. The snapshot is private to the diagnostic read path.

A single nonblocking eDatasetSync step can run per 10 ms cycle, after the existing mandatory Dataset sync. Refresh starts after 5 cycles and expires at 20 cycles (engineering choices, not validated safety timing limits). Write-in-progress, loss of Dataset readiness and lifecycle transitions invalidate the snapshots. A read until fresh evidence is available returns NRC 22, not a stale value. The existing positive 2E response remains the owner store confirmation; the read gateway does not redefine the commit point. Revalidate timing/resource interference on target before merging.

Run python -B Dataset/GenerateRemoteReadMap.py --check before building. Regenerate the map after any PDT/DB change and review the diff. The current generator admits the 17 scalar fields of the two shared App02 calibration lists; arrays or other remote lists require an explicit extension, not silent exposure. The existing remote write route still supports scalar U8 only.

Target smoke test: CAN request 18DA11F4 / 03 22 00 0E CC CC CC CC, expected 18DAF411 / 04 62 00 0E 15 CC CC CC, once both applications are Ready and the current DST sets 21. Check 0013 too. After a confirmed write, verify the owner RAM and persistence, never accept stale data. Test App02 loss while App01 remains active, reset, invalid DID, access denial, and measure App01 WCET/DB sync availability. No hardware qualification or safety approval is claimed by this change.

## Host regression and safety review

Run `python -B Dataset/Tests/RemoteRead/run.py` (GCC or explicit --cc). It copies the production include and generated map into an isolated temporary directory and compiles with host doubles in short- and normal-enum modes. This is not a test firmware modification. It does not replace the real MATCH PC/HW builds, PC-lint or a target test.

MATCH Safety Manual ALL-SafeMan_0327 (20 March 2026), TTC2300 requirement 11088862 (p.256) limits memory access to intended areas; 11070636 (p.278) requires timely and correct execution of safety-related tasks and warns against potentially blocking inter-task communication. Section 8, p.89 warns against individual native list-element stores via UDS 2E in safety-critical applications because the list CRC becomes NULL. Preserve existing custom full-list owner store, no direct App02 memory access, no new MPU access, no blocking IPC, and no new safety gate dependency. Measure App01 cycle WCET/overruns and demonstrate the existing pair synchronization remains within its deadline when App02 is busy, unavailable or restarting. No claim of safety approval until those checks and actual vendor compilation pass.
