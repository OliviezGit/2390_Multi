---
name: embedded-c-review
description: "Perform a read-only embedded C/C++ code review or independent second review of a specified change, diff or module."
---

# embedded-c-review

Respect applicable AGENTS.md and the user's requested scope. Keep explanations in the user's language. Do not expose secrets, fabricate evidence, or modify files in read-only mode. CBM is optional; verify important claims in source and report unavailable tools.

## Workflow
1. Remain read-only, including generated files. Establish scope, base/head, existing edits, target configuration and relevant requirements. For independence, use a fresh context and inspect the diff before reading developer rationale.
2. Use CBM for impact discovery if available; verify source, macros, configuration, callers and index gaps. Review actual control/data flow, not graph alone.
3. Check functional correctness, error paths, initialization/shutdown, timeout/invalid data, arithmetic, bounds, pointers, UB, shared state, ISR/task interactions, API/ABI, resources and tests. Check actual protocol and hardware configuration when relevant.
4. Check local file/function header and useful comment-density rules; separate maintainability findings from functional defects. Verify each finding with a concrete scenario, evidence and expected behavior. Do not invent issues or require unrelated changes.
5. Run only explicitly permitted non-mutating checks; builds/tests that create files require permission when user requests no modifications. Never flash.
## Deliverable
Findings ordered Critical/High/Medium/Low with confidence (confirmed/risk/unverified), file:line, reasoning or reproduction, effect and proposed fix. If no supported finding, say so. List reviewed scope, untested variants and residual validation gaps. Do not fix or commit.
