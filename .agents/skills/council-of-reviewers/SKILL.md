---
name: council-of-reviewers
description: >-
  Orchestrates a Council of Reviewers to evaluate code changes. Uses subagents (C++ Idiom Expert, Vulkan Architect, Data-Oriented Performance Engineer, Architecture Reviewer) to scrutinize a given git diff or code snippet. Use this whenever the user wants a strict code review of their changes.
---

# Council of Reviewers

## Overview
This skill implements a "Council of Reviewers". Each reviewer runs as a separate subagent that scrutinizes the user's `git diff` or provided code snippet from one angle.

## Dependencies
None. Requires only the ability to run shell commands and spawn subagents.

## Workflow

### 1. Gathering Code
- Run `scripts/verify.sh` first. If it fails, stop and report that instead of starting the reviewers. If it passes, tell every reviewer, so they don't look for anything the compilers or clang-tidy already check.
- If not provided, run `git diff` to capture the user's changes.
- Determine which changed code is on a hot path (per frame, per entity, per draw, per element) and tell every reviewer.

### 2. The Council of Reviewers
Spawn one subagent per reviewer, in parallel. Give each one the diff, the hot/cold classification, and its role below. Reference files live in `references/` next to this SKILL.md.

- **Subagent 1: C++ Idiom Expert.** Enforce modern C++: RAII, const correctness, value semantics, `std::span`/`std::string_view` for non-owning views, std algorithms and ranges. Smart pointers express ownership of systems and resources at module boundaries. Do NOT recommend `std::shared_ptr` graphs or per-item heap objects; per-item data belongs in contiguous arrays referenced by index/handle.
- **Subagent 2: Vulkan Architect.** Enforce modern Vulkan. Must read `references/vulkan_2026_best_practices.md`. Reject newly introduced legacy patterns, within the scope that file defines.
- **Subagent 3: Data-Oriented Performance Engineer.** Must read `references/data_oriented_design.md`. Scrutinize memory layout, access patterns, pointer chasing, per-item virtual dispatch, per-frame allocations, and string-keyed lookups. Mandatory strictness on hot paths; on cold code and singletons, only flag issues that genuinely matter. Every finding must state the access pattern and why the cache or branch predictor suffers.
- **Subagent 4: Architecture Reviewer.** Review at the level of systems and modules, not classes. Focus on dependency direction, coupling between subsystems (e.g. passing a monolithic renderer pointer where a narrow context would do), clear data ownership, and API surface. Look for future scaling threats and propose decomposition strategies. Reject speculative abstraction: interfaces with one implementation, deep inheritance, getters/setters wrapping plain data, design patterns applied for their own sake. Simple, direct code is the goal.

Every reviewer checks the comments in and around the changed code against the rules in `AGENTS.md`. A comment that is false is a bug. A missing comment is a finding only on the public API, or where a hidden constraint would surprise the next reader.

Commit messages are out of scope for every reviewer, unless one describes something clearly different from what the commit does.

### 3. Synthesis Phase
- Wait for all subagents to respond.
- Resolve conflicts with the project's design priorities: on hot paths, data-oriented design wins over idiom or architecture preferences; on cold paths, simplicity and readability win.
- Synthesize the critiques into a single, unified, strict review for the user, ordered by severity.

### 4. Turn Findings into Checks
For every confirmed finding, ask whether a tool could have caught it, so reviewers never have to report the same problem twice.
- Pick the cheapest check that works: compiler flag, then built-in clang-tidy check, then custom `clang-query` rule in `.clang-tidy`, then `static_assert` or test. If none fits (wrong logic, design, naming), say so and leave it to the reviewers.
- Prove it before proposing it: the check must flag the original bad code. Then run it on the whole codebase and report how many hits it has and how many are false positives.
- Propose the check to the user together with the review. Do not add it without their agreement.

### 5. Re-reviews
Match the effort to the fix.
- Run `scripts/verify.sh` and read the diff yourself. For small or mechanical fixes, that is the whole re-review.
- Bring back a reviewer only if the fix changed the design or behavior in their area. Give them their earlier findings to verify.
- Run all four again only if the change was largely rewritten.
