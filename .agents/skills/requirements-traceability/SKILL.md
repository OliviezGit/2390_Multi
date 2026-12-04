---
name: requirements-traceability
description: "Build or review traceability between Polarion or supplied requirements, embedded C code and verification tests."
---

# requirements-traceability

Respect applicable AGENTS.md and the user's requested scope. Keep explanations in the user's language. Do not expose secrets, fabricate evidence, or modify files in read-only mode. CBM is optional; verify important claims in source and report unavailable tools.

## Workflow
1. Establish authoritative specification/export version, requirement IDs and scope. If unavailable, report missing input; never invent IDs or normative wording. Do not upload confidential material or access external systems without authorization.
2. Identify existing traceability conventions and links in source/tests. Use CBM for discovery where helpful; inspect actual code, generated configuration and tests.
3. For each requirement record its exact ID, source reference, implementation location, verification case, evidence and status. Split compound requirements into verifiable aspects without changing the source requirement. Distinguish explicitly linked, inferred candidate, missing, ambiguous and not applicable with justification.
4. Check both directions: requirements without implementation/tests and implementation/test references without known requirements. Flag duplicate/stale IDs and conflicting requirements. An annotation is not proof of conformance; test existence is not a passing result.
5. If asked to add traceability, use established annotation format and only verified IDs. Do not alter requirements, generated files or Polarion without explicit authorization.
## Deliverable
Traceability matrix and gap list with source version, evidence, actual test results if available and unknowns. Separate reverse-engineered candidate requirements from approved requirements.
