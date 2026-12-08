# Typed App02 Dataset writes — TTC2390

The existing single App01 UDS server (SA 0x11) forwards only the authenticated access level, DID and complete Motorola-ordered value. V2 native MATCH IPC has a dedicated read-only 256-byte area and rejects the old scalar metadata tag. The maximum usable value is 253 bytes (configured 256-byte request less SID and DID). App02 copies the payload and releases the temporary mapping before modifying its own DB. No App02 DB pointer is used by App01.

App02 resolves type/dimension/width and permission using its own generated MATCH DB. It accepts one complete scalar or array of native elements of 1–4 bytes, up to 253 total bytes, within a Dataset-managed CRC-protected NvMem list. Native range/access checks, BRBL/Dataset gates, list-store completion and request-number matching are retained. The whole list is stored by eCoreDbStoreList. All affected elements are captured before writing; rollback includes the failing element. Rollback never runs while a native server job is active. Failed RAM restoration revokes the existing Dataset gate.

DIDs 0017 (signed 16-bit enum), 0018 (TBIT2), 001A (unsigned 16-bit enum) now have a typed route. Other native types and arrays are eligible within the width/length bounds; generated read-only identity markers remain protected. No new test hook, PDT modification, BSP modification or second UDS instance. V2 requires a single consistent build of both applications.

## Validation
Native CUnit rollback suite includes both owners: existing 7 cases plus 9 typed cases per owner: signed enum byte order, unsigned enum, TBIT2, array success, array rollback after second-element range error, 4-byte rollback on failed store, malformed length / denied access / server busy, deferred rollback while another NvMem job is active, and IPC lifetime/access/sender/version/length validation. Total 32 isolated CUnit cases on the two owner builds. Run on the MATCH PC toolchain:

    python -B .vscode/Run-CUnit.py --dataset-rollback

The test doubles do not prove native IPC mapping or actual PDT enum-domain enforcement. Target build, PC-lint, measured AppRun timing and native IPC/UDS/NvMem evidence remain required. This change does not solve the broader power-loss atomicity issue between positive diagnostic acknowledgement and physical NvMem commit or establish system safety qualification. The external test engine must recognize the new TYPED_REMOTE route and its 253-byte limit before exercising it.
