# Overheaven

A high-performance C++ game engine with a modern Vulkan renderer.

## Design Priorities
When these conflict, the higher one wins:

1. **Data-Oriented Design.** Mandatory on hot paths (anything that runs per frame, per entity, per draw, or per element). Elsewhere, apply it where it makes sense. Singletons and cold code (init, config, tooling) may stay simple. Rules: `.agents/skills/council-of-reviewers/references/data_oriented_design.md`.
2. **Modern Vulkan.** No new legacy API patterns. Rules: `.agents/skills/council-of-reviewers/references/vulkan_2026_best_practices.md`.
3. **Simplicity.** Use the most direct code that solves today's problem. Don't add speculative abstractions or class hierarchies for their own sake.

## Verify

Work is not done until this passes:

```bash
scripts/verify.sh
```

It builds with GCC and Clang with warnings as errors, then runs clang-tidy on every source and header. It needs Ninja and both compilers, and it doesn't touch your normal build directory.

It doesn't run the demo. After changing rendering, input or the frame loop, also build and run `overheaven_demo`: switch between both scenes, resize the window, and check that the validation layers print nothing. If you couldn't check something, say so.

## Engine Research

Before planning or implementing an engine feature, or planning a mentoring session about one, research thoroughly how real engines do it. Read their source code where it is available, and don't rely on memory. If you can spawn subagents, you may use them for this without asking, e.g. one per engine, and have them report back before you plan. Bug fixes and small changes don't need this, and neither does implementing a plan that was already researched. Don't keep the findings as notes, because they go stale: research again for the next feature.

Tell the user:
- how each specific engine handles it,
- the pros and cons of each approach,
- why the engine chose it, wherever that can be found. Keep documented reasons apart from your own guesses.

Give sources, and name the engine version or commit you read, because engines change. If you couldn't read a source, say so. Never copy engine source into this repository: it is public, and an engine's license may not allow it. Describe the approach and link to the code instead.

The research informs the plan, but the Design Priorities still decide.

In any other discussion of an engine topic, also mention how real engines handle it. That doesn't need the full research, but say what you haven't checked.

## Changing Defaults

When you change a default, a limit or a constant, first find what relies on the old value, and say what you found. Example: lowering the default window size from 1080p to 720p exposed that the render targets never grew with the window.

## Comments

A comment must say something the code can't. Comments go stale, and a false one is worse than none, because people and agents trust it. If a rename or refactor could make a comment false, put the information in a name, a type or a `static_assert` instead.

- **Public API: always documented.** That is everything a game includes: `src/engine/`, `src/camera/`, `src/scene/`, `src/core/`, `src/logger/` and the headers directly in `src/renderer/`. Members starting with `_` are internal. Describe the contract: units, valid ranges, ownership, call order, and what happens on failure. Skip what the name and type already say.
- **Internal code: no comments by default.** Comment a *why*, a hidden constraint, or a workaround, e.g. why a fence is reset only after a successful acquire.
- **Never** describe what the next line does, name the callers of a function, or tell the history of a change. History belongs in the commit message.
- **`TODO`s and known limitations** need an issue number, e.g. `// TODO(OH-18): ...`. Without one, they read as permission to work around the problem.
- **Changing code includes changing its comments.** Check the comments on everything you touch, and on what you renamed. Delete a comment rather than leave it doubtful.

Format:
- Doc comments use `/** ... */`, never `/* ... */` or `//`, because only `/**` gets doc-comment syntax highlighting. Implementation comments use `//` and are full sentences with a capital letter and a final period.
- A header with several public types starts, right after `#pragma once`, with a short `/** @file ... */` block. Without `@file`, Doxygen attaches the comment to the next declaration.
- Public functions get a `@brief`. Add `@param`, `@tparam` and `@return` only where they say more than the name and type.

## Conventions

- The backlog lives in GitHub Issues, titled `OH-<number>: ...` after the issue number.
- Commits that belong to an issue start with `OH-<number>: `. Other commits have no prefix.
- PRs are merged with rebase-and-merge, so every commit lands on `main` and must build on its own.
