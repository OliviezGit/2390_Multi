# MATCH target and memory discovery (proposed, not implemented)

Native evidence reviewed: BMS_MultiC at faa6101dfa698a5f848080ce1243bd8bbec01312, C0_C/env/cenTtc2xxx/Hw/main_cen_ttc2xxx_hw.mk. ECU_TYPE selects TTC2038 or TTC2390 (lines 196 and 429). TARGET_BIG follows selected ECU_TYPE. Line 524 derives _map_file from _elf_file; line 895 calls HYMAPSCAN with map file and TARGET_BIG; line 1025 passes -Wl,-Map=$(_map_file),--cref to the linker.

1. Resolve the effective native MATCH build configuration and ECU_TYPE, MATCH version and selected build variant; reject ambiguity. Do not select target by scanning all conditional branches of the generic Makefile.
2. Select the corresponding MAP and ELF from the same build. Investigate existing HYMAPSCAN output and reuse native information if suitable, rather than duplicate its functionality. MAP is the primary candidate for resolved linked section/symbol addresses; use native linker declarations for reserved or unused regions not shown in MAP; cross-check ELF, HEX and DBMX. Derive actual app/core mapping, FDS/MSW bounds, aliases, protected regions and provenance. Do not confuse physical core count with active apps. No direct BSP integration. No map sample was found in the pinned tracked source tree; real output and native tool behavior must be inspected before parser implementation.
3. Separately, on an authorized isolated bench, identify silicon using documented read-only native MATCH/TRACE32 facilities and product/revision via documented UDS/BRBL identification. Neither CPU alone nor CAN IDs prove ECU identity. No reset, switching, programming or SecurityAccess for detection. Missing required proof => BLOCKED.
4. Expected and observed target identity must agree. Check memory geometry, protected regions, recovery compatibility, image provenance and all remaining safety gates separately. Matching identity alone does not authorize programming.
5. Generate a resolved manifest from actual MATCH evidence rather than maintaining a second static configuration. Preserve evidence paths and hashes, target expected/observed, app/core mapping, memory ranges and blocking reasons. No keys in reports.
6. Validate actual TTC2038 and TTC2390 build configuration and native interfaces before implementation. CCU_Famous excluded from qualification. --discover remains offline; --execute and --resume remain blocked.

## Native MAP parser — first implementation

Run read-only from the repository root:

    python -B -m MATCH.MapParser C:\path\TTC2390.map
    python -B -m MATCH.MapParser C:\path\TTC2390.map --ecu-type TTC2390

The optional --ecu-type is a cross-check against the effective MATCH build selection. The parser derives the hardware package and target from linked package paths and reads the extended MAP memory and symbol tables. Seven target identifiers are recognized; only TTC2038 and TTC2390 MAP formats have been exercised with real samples. It excludes unavailable banks and their subregions, identifies linked APP libraries and actual PFLASH placement, and reports candidate FDS rather than assuming app number equals core number. No hardware commands.

Real-file observations: TTC2038, 2 physical banks, App01 slot 0, App02 slot 1; TTC2390, 6 physical banks, App01 slot 0, App02 slot 2. On the supplied TTC2390 ELF/HEX pair, 24 differing bytes in file-backed PT_LOAD data are located at the first four bytes of the six TASKCFG regions; HEX additionally contains APDB/padding and no FDS bytes. This is a manual offline comparison, not a feature of the MAP parser. Native post-processing must be verified before an equivalence gate is implemented.

The parser is deliberately independent of the legacy runner. It does not resolve native build configuration automatically, establish core scheduling, prove Dataset-to-FDS mapping, verify ELF/HEX, invoke HYMAPSCAN, or authorize programming. The raw input artifacts are not committed.

## Cross-check MAP / ELF / HEX (implemented, offline only)

    python -B -m MATCH.Discovery --artifacts .\tmp

Select a directory containing exactly one hardware MAP and its same-stem ELF and HEX. The optional --ecu-type checks an explicitly known build selection. The effective MATCH build selection is not yet resolved automatically. The ELF reader validates TriCore ELF32 headers, file-backed PT_LOAD ranges and linked application text sections. HEX parsing reuses the existing legacy reader without duplicating it. It reports byte-level comparison, missing bytes, differences, FDS occupancy, and addresses outside MAP PFLASH. Extra HEX bytes are reported, not accepted as authorized content. This does not prove scheduling/core identity, Dataset/FDS association or safe programming ranges.

Exit codes: 0 artifact evidence only; 2 blocked (invalid/missing/conflicting input); 3 review (differences or unexpected ranges/FDS content). No code authorizes hardware. Tested offline with the supplied TTC2390 artifacts: 1,327,104 HEX bytes; 1,140,348 compared ELF bytes; 0 missing; 24 differences, all in first four bytes of TASKCFG regions; 186,756 HEX-only bytes; no HEX outside declared banks; no HEX bytes in FDS. Differences are not silently accepted. Native post-processing and exact protected-region permissions still need verification. Only the TTC2390 complete artifact set has been exercised; TTC2038 MAP alone is previously tested.

## TASKCFG CRC verification

Native MATCH Makefile (BMS_MultiC, faa6101dfa698a5f848080ce1243bd8bbec01312, C0_C/env/cenTtc2xxx/Hw/main_cen_ttc2xxx_hw.mk) uses SREC -CRC32_Little_Endian after cropping the four-byte CRC field, with zero padding to the TASKLIST end. Recalculation with zlib.crc32 of the entire stored body confirmed all six CRCs on the supplied TTC2390.hex (SHA256 6cee9be5d342c4763506806ae99b2d12617c5616f21215d26ded36533b2cb6cd). The inspection now explains only differences in CRC fields with verified CRC values. Missing/invalid CRCs or any other differences remain REVIEW. A correct CRC does not validate APDB signatures, extra HEX contents, physical identity or the safety of programming. No hardware allowed. The five other ECU types still require real MAP samples, notably the virtual PFLASH2 layout for TTC2310/2380/2385 documented by the native Makefile.

## APDB message and code CRC audit

The original TTC2038 BenchImage wire decoder is reused. The MAP supplies APDB, code and protected regions. No fixed application count or address. Supported observed envelope: zero word at offset 4, little-endian message length at offset 8, SHA256 at offset 12, message at offset 44, repeated field 9 descriptors (address, length, CRC32). Validate message hash, one bounded descriptor per available code slot, CRC32 with zero-filled holes, and no HEX bytes outside covered code/APDB/TASKCFG. Native MATCH AddAPDB is the generator; no replacement generator implemented. TTC2390 real HEX (SHA256 6cee9be5d342c4763506806ae99b2d12617c5616f21215d26ded36533b2cb6cd) has a 154-byte message and six matching code CRCs; all actual HEX bytes lie within these ranges or APDB/TASKCFG. TTC2038 complete artifact set still needs regression; other targets are deliberately REVIEW until layout confirmed, especially virtual PFLASH2. Header CRC and signature/authenticity NOT_VERIFIED. No hardware allowed. New synthetic tests require execution after checkout.

## Native VS Code project discovery
From the MATCH project root: python -B .\Test_Auto\RunFullCampaign.py --discover
Find C0_C/env; read .vscode/match-selection.json (HW Debug/Release), the corresponding native tasks.json HW Make task, ECU_TYPE and RELEASE; cross-check literal ECU_TYPE in Match-Profile.ps1 if present. Inspect only C0_C/_debug or _release/cen_hw/<ECU_TYPE>/<ECU_TYPE>.(map,elf,hex). No recursive Dataset search or newest-file selection. Missing selected build reports complete alternative target directories without selecting one. No compiler calls or hardware access. Unsupported selection formats fail closed. Legacy standalone artifact inspection remains available. MATCH version, Dataset/FDS association and physical identity are unresolved; no manifest is emitted yet. On 2390_Multi main, native VS Code tasks and profile still specify TTC2038 despite a TTC2390 build directory; discovery must not infer that the selected target is TTC2390. No changes made to that project.
