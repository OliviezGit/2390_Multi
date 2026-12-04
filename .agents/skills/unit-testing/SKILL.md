---
name: unit-testing
description: "Design, implement or run embedded C unit tests using the existing harness, including CUnit and coverage tools when present."
---

# unit-testing

Respect applicable AGENTS.md and the user's requested scope. Keep explanations in the user's language. Do not expose secrets, fabricate evidence, or modify files in read-only mode. CBM is optional; verify important claims in source and report unavailable tools.

## Workflow
1. Identify the unit, requirement/contract, existing test conventions, build variants, test runner, mocks and reset mechanisms from repository evidence. Do not assume CUnit or gcov exists.
2. Derive cases before implementation: nominal, boundaries, invalid inputs, timeouts, state transitions, init/shutdown/reinit, wraparound, failure injection and regression reproduction where relevant. Document expected results and requirement IDs only if real.
3. Isolate the unit with established stubs/mocks; avoid changing production behavior solely to make tests pass. Reset all relevant state between cases; use deterministic stimuli and explicit assertions.
4. If authorized to edit, add minimal tests with local naming/header conventions. Use existing build commands and smallest relevant tests first; record command, exit status, assertions and artifacts. No invented results. Do not flash hardware.
5. Use gcov/gcovr or existing coverage tools only when configured. Report line/branch coverage with exact scope, variant and exclusions; distinguish structural coverage from requirements coverage and actual hardware validation. Do not change optimization/toolchain to inflate coverage.
## Deliverable
Case matrix (stimulus, precondition, expected, actual, status), files changed, actual run commands, coverage and untested failure paths. For a read-only test plan do not edit or execute write-producing commands.
