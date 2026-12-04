---
name: realtime-analysis
description: "Analyze embedded real-time tasks, interrupts, multicore scheduling, shared data, concurrency, timing and WCET risks."
---

# realtime-analysis

Respect applicable AGENTS.md and the user's requested scope. Keep explanations in the user's language. Do not expose secrets, fabricate evidence, or modify files in read-only mode. CBM is optional; verify important claims in source and report unavailable tools.

## Workflow
1. Read scheduler/task/ISR configuration, generated tables, linker/memory mapping and build variants; identify actual target and execution contexts. Use CBM to discover entry points, call paths and shared globals, but verify missed and indirect calls in source.
2. Build a task table: context/core, priority, period, offset, deadline, watchdog, configured execution limit, observed time if available, activation conditions and callbacks. Distinguish configured limit from measured WCET.
3. Map shared data producers/consumers, context, read/write access, ownership, publication, synchronization, atomicity and lifetime. Inspect IRQ masking, locks, lock order, cache coherency/memory barriers, inter-core APIs and scheduler semantics. Volatile is not synchronization; do not assume a type access is atomic without target evidence.
4. Check races, torn reads, stale data, deadlock, priority inversion, blocking, reentrancy, stack/heap use, jitter, counter wraparound and overload. Consider init, reset, shutdown and fault paths. Identify missing scheduling/kernel evidence.
5. Compute timing bounds only if assumptions and measured/bounded execution times are available. Never infer deadline compliance from a configured period, graph or average. Propose host and hardware timing/concurrency tests without executing hardware actions.
## Deliverable
Task table, shared-state matrix, verified call paths, risks with file:line and scenario, assumptions, measurements needed and test plan. Read-only unless explicitly asked to implement.
