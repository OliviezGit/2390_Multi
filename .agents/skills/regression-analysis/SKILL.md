---
name: regression-analysis
description: "Analyze functional regressions and change impact between Git revisions, branches or local diffs for embedded firmware."
---

# regression-analysis

Respect applicable AGENTS.md and the user's requested scope. Keep explanations in the user's language. Do not expose secrets, fabricate evidence, or modify files in read-only mode. CBM is optional; verify important claims in source and report unavailable tools.

## Workflow
1. Establish exact baseline and target refs/SHAs or working-tree scope. Inspect status and diffs without changing branches or discarding edits. Distinguish staged, unstaged, untracked and committed changes.
2. Identify changed contracts, data layout, generated config, build flags, dependencies, tests and documentation. Use CBM for current-version callers/dependencies if available; use Git to inspect prior source. Do not treat current graph as baseline evidence.
3. Trace observable changes through callers, lifecycle, state machines, protocols, timing and concurrency; check failure paths and target/host divergence. Reproduce defects with minimal scenarios and distinguish intentional changes from unintended regressions.
4. Identify missing tests and validation; run only authorized existing tests/builds. No merge, rebase, checkout changes, bisect that alters working tree, or hardware actions without permission.
## Deliverable
Baseline/target, changed behavior matrix, findings with severity and file:line, impacted modules, reproduction or reasoning, regression test plan and limitations. Remain read-only unless explicitly asked to fix.
