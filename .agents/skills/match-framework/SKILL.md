---
name: match-framework
description: Verify HYDAC MATCH firmware behavior against the applicable vendor API contracts, local manuals, examples, generated configuration and project templates. Use for MATCH-specific implementation, reviews, initialization, shutdown, inter-core DB synchronization, timing, functional blocks and new C/H or CUnit modules.
---

# MATCH framework

Respect AGENTS.md and the requested scope. Remain read-only for reviews. Use CBM for discovery if available, not as proof of vendor behavior.

## Sources

Read only relevant sections; do not scan all manuals on every task. Check the actual target, BSP, MATCH/PDT versions and build variant.

| Source | Purpose |
| --- | --- |
| `.Match/ALL-UsrMan_MATCH_C_*.pdf` | Application phases, API usage and vendor examples |
| `.Match/ALL-SafeMan_MATCH_*.pdf` | Safety constraints and documented guarantees |
| `.Match/ALL-UsrMan_PDT_*.pdf` | Database configuration and generation |
| `.Match/ALL-RelNot_MATCH_*.pdf` | Known issues and version-specific changes |
| `C0_C/include/core/`, `C0_C/include/library/` | Actual API signatures, return codes and block contracts |
| `C0_C/env/`, `C0_C/_doc/`, generated configuration | Target-specific build, BSP, runtime documentation and effective configuration |
| `template/` | Project coding, testing, documentation and DBMX examples |

## Project templates

Read `template/README.md` and the relevant original template before creating or reviewing a module. Use the project templates as patterns, not as proof of a vendor guarantee.

- `TemplateFr_Instantiable.c/.h`: paired module structure, context types, lifecycle, names, public contracts in headers and internal explanations in source.
- `TemplateFr_TestSuite_CUnit.c/.h`: test suite structure, setup, cleanup, assertions and test-module naming.
- `Doxygen.aliases`: existing documentation and traceability tags; preserve their intended meaning.
- `ibs_1.dbmx`, `ibs_2.dbmx`, `ibs_3.dbmx`: project-specific database examples; verify list ownership, types, access and configuration against the actual generated files and PDT documentation.

Resolve template placeholders, includes and application-specific contracts before compilation. Do not copy authors, dates, requirement IDs or unfinished examples blindly. The optional commented Create_IncorrectPhase test does not establish an implemented phase restriction. Do not edit templates, snippets or generated files merely to make a new module conform; change their source only when explicitly requested.

## Workflow

1. Identify the exact API, lifecycle phase, execution context and configured target. Locate the declaration, current callers and relevant manual pages. Compare vendor examples with the actual implementation and project templates; an example alone does not establish a mandatory requirement.
2. Verify allowed phases, parameters, return codes and retry semantics. Do not invent transient errors or retry forever on a documented configuration error. Distinguish successful configuration from successful runtime operation.
3. For inter-application DB, check ownership, sync mode, status, freshness, cache/copy behavior, publication order and shutdown visibility. Treat atomicity, coherence and cross-core scheduling as unverified unless supported by applicable evidence.
4. For timing and safety, inspect effective task/IRQ configuration, watchdogs, target/PC differences and relevant safety constraints. Never infer measured WCET or deadline compliance from configured limits.
5. Check relevant release notes and examples. If documents are unavailable, unreadable or version-mismatched, report this explicitly; do not invent page references or infer undocumented guarantees. Preserve confidential material.
6. For authorized changes, follow the relevant project template and native generation/build/test workflow. Verify the smallest relevant tests; do not flash or change hardware without authorization.

## Deliverable

Report each finding with code file/line, applicable document/version/page/section or header line, example comparison, observed behavior, contract and conclusion. Distinguish confirmed deviation, permitted behavior, potential risk and missing evidence. State whether an example has the same pattern and whether that pattern is actually allowed. Recommend a minimal correction only when justified.
