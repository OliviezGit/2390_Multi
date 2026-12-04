---
name: static-analysis
description: "Run or interpret embedded C static analysis, PC-lint Plus or other configured analyzers, and triage warnings."
---

# static-analysis

Respect applicable AGENTS.md and the user's requested scope. Keep explanations in the user's language. Do not expose secrets, fabricate evidence, or modify files in read-only mode. CBM is optional; verify important claims in source and report unavailable tools.

## Workflow
1. Identify installed/configured analyzer and actual target compiler flags, includes, macros, language dialect and configuration. Prefer the project's native invocation; do not invent or replace it.
2. Establish scope and baseline; distinguish handwritten, generated and third-party files. Run only if authorized and tooling available; otherwise analyze supplied reports and state their scope/date.
3. Triage diagnostics by ID, file:line, target variant, severity and concrete impact. Check UB, integer conversions, bounds, pointer/null/lifetime, initialization, control flow, concurrency assumptions and coding rules. Validate against real source and preprocessing; flag uncertain diagnostics.
4. Compare new warnings against baseline where possible. Fix root causes only if implementation is requested; preserve toolchain and behavior. Never suppress a warning merely to produce a clean report; any approved deviation needs documented rationale and evidence.
5. Re-run relevant analyzer/build/tests after authorized changes; report missing tools, incomplete runs and false-positive hypotheses separately.
## Deliverable
Diagnostic table with ID, severity, evidence, root cause, suggested fix or justified deviation, status, and actual commands/results. No claim of MISRA compliance without applicable rule set and verified evidence.
