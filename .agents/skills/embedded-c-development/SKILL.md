---
name: embedded-c-development
description: "Implement or fix embedded C/C++ firmware; use for requested functional changes, not independent read-only reviews."
---

# embedded-c-development

Respect applicable AGENTS.md and the user's requested scope. Keep explanations in the user's language. Do not expose secrets, fabricate evidence, or modify files in read-only mode. CBM is optional; verify important claims in source and report unavailable tools.

## Workflow
1. Read applicable AGENTS.md and the actual requirement, scope and target/PC variants. Inspect git status and diff; preserve existing edits. If behavior is unspecified, distinguish assumption from requirement; ask before safety-critical behavior changes.
2. Discover affected symbols, callers, data and configuration using CBM if available and fresh; verify source, headers, macros, generated configuration and compiler flags. Inspect index gaps. Do not block on CBM.
3. Define expected behavior, invariants, units, types, ranges, failure states, initialization, shutdown and timing. Map affected interfaces and tests before editing.
4. Implement the smallest change consistent with local style, ABI, typedefs, memory ownership and documented lifecycle. Avoid new dependencies, generated-file edits and unrelated refactors. Check arithmetic overflow, signedness, conversions, bounds, pointer lifetime, uninitialized values, undefined behavior, reentrancy and resource use. Respect project header/comment requirements.
5. If tasks, interrupts or communications are involved, analyze scheduling, synchronization, validity, timeouts, byte order, scaling and fail-safe paths. Do not assume volatile is sufficient.
6. Identify actual build/test commands; run relevant authorized host tests, target builds and static analysis where available. Do not flash or perform hardware actions. Compare git diff with scope and check whitespace errors. If blocked, report evidence rather than inventing a pass.
## Deliverable
Summarize requirement, changes with file/symbol references, tests with commands/results, compatibility and outstanding risks. Do not commit or push without explicit authorization.
