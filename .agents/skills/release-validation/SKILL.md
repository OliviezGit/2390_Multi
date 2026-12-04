---
name: release-validation
description: "Assess embedded firmware release readiness using build, tests, static analysis, configuration, traceability and hardware evidence."
---

# release-validation

Respect applicable AGENTS.md and the user's requested scope. Keep explanations in the user's language. Do not expose secrets, fabricate evidence, or modify files in read-only mode. CBM is optional; verify important claims in source and report unavailable tools.

## Workflow
1. Establish release scope, exact commit/dirty state, baseline, target(s), requirements, toolchain versions and authorized acceptance gates. Read existing release procedure rather than creating new requirements.
2. Check configuration/generation consistency, generated artifacts, build flags, version identifiers, dependency versions, diagnostics and protocol changes. Preserve native build and generated workflow.
3. Gather build/test/coverage/static-analysis results for the exact candidate; if authorized run existing commands and record exit status/artifact provenance. Mark missing or stale evidence. Review regressions, requirements links and outstanding defects/deviations.
4. Check timing, concurrency, memory/stack, watchdog, failure modes and hardware validation as applicable. Distinguish host tests, target build and real target results. Never flash, calibrate, publish artifacts, tag or release without explicit authorization.
5. Evaluate each acceptance gate as PASS/FAIL/NOT RUN/NOT APPLICABLE with justification. If required evidence is missing, classify readiness as blocked or conditional, not approved. Formal release approval belongs to authorized personnel.
## Deliverable
Candidate identity, gate table with evidence, blocking defects, known risks, missing validation and recommendation GO/NO-GO/CONDITIONAL (not formal approval). No commits, tags or release actions unless requested.
