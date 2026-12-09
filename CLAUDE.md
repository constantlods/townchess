# Claude Code Game Studios -- Game Studio Agent Architecture

Indie game development managed through 49 coordinated Claude Code subagents.
Each agent owns a specific domain, enforcing separation of concerns and quality.

## TownChess project context (read before using the studio agents)

TownChess is an existing, late-stage project (brownfield), not a `/prototype`. A first-person horror chess game:
a TypeScript game core / rules / server in `packages/` (authoritative), and a UE 5.8 C++ client in `ue5/TownChess`
that talks to it over protocol v2 (`docs/protocol/`). The goal is the beta defined in `docs/BETA.md`; every row there
has a check that can fail, and only evidence counts.

- **Source of truth for status:** `docs/BETA.md` (beta criteria), `docs/ROADMAP.md`, `docs/GRAPHICS_AGENT_STATUS.md`
  (graphics task board and file ownership), `docs/KNOWN_LIMITATIONS.md`.
- **Visual north star:** `docs/reference/concept-reference.jpg`. The owner judges progress by playing the packaged
  Windows build against it, not by reading reports.
- **Existing TownChess agents stay authoritative for their domains** and are used alongside the studio agents:
  `tc-chess-guardian` (rules/engine QA), `tc-visual-judge` (scores screenshots, owns `docs/pipeline/visual.md`),
  `tc-oversight` (project critic), `tc-github-keeper` (the only agent that pushes), and the graphics division
  (`tc-visual-director`, `tc-rendering-architect`, `tc-materials-shading`, `tc-board-environment`,
  `tc-hands-character`). Review order after a milestone: `docs/AGENT_PIPELINE.md`.
  Studio agents map onto them: art-director ≈ tc-visual-director, technical-artist ≈ tc-materials-shading,
  qa-lead/qa-tester ≈ tc-chess-guardian + autotests, release-manager ≈ tc-github-keeper, unreal-specialist for UE C++.
- **Build PC:** Windows (`ssh townchess-win`), workspace `C:\TownChess` only. Take `ue5/tools/win/lock.ps1` before any
  build/test/capture; `git pull` before `package.ps1`; never run a diagnostic while a test drives the same build.
  Scripts: `ue5/tools/win/{build,setup_content,package,test_package,benchmark}.ps1`.
- **Tests:** `npm test` (with and without `TC_STOCKFISH`; the count never drops) and the UE autotests
  (cpu, drag, keys, promo, rematch, reconnect) plus `beta_checks` on the packaged build.
- **Rules:** free/CC0 assets only, logged in `docs/FREE_ASSETS.md`; no paid services without the owner's approval;
  never push to `main`, never force-push, never merge PR #1; nothing published outside GitHub and the owner's PC.

## Technology Stack

- **Engine**: Unreal Engine 5.8 (5.8.3 installed)
- **Language**: C++ (UE client, primary), Blueprint (prototyping); TypeScript (game core, rules, server: `packages/`)
- **Version Control**: Git with trunk-based development
- **Build System**: Unreal Build Tool (UBT)
- **Asset Pipeline**: Unreal Content Pipeline

> **Note**: Engine-specialist agents exist for Godot, Unity, and Unreal with
> dedicated sub-specialists. Use the set matching your engine.

## Project Structure

@.claude/docs/directory-structure.md

## Engine Version Reference

<!-- ENGINE-REFERENCE-IMPORT: the line under this comment is engine-specific,
     and there is none until an engine is set. /setup-engine, the grow's record
     step and /project-settings (engine.name) write
     @docs/engine-reference/<engine>/VERSION.md here for the chosen engine. Skills
     that need the pinned version read that file on demand either way. -->
@docs/engine-reference/unreal/VERSION.md


## Technical Preferences

`project.yaml` at the repo root is the primary config store — engine, specialists,
naming, platform, performance, modes. Skills resolve it via `resolve_config`
(see `.claude/docs/config-resolution.md`).

`.claude/docs/technical-preferences.md` is the **legacy fallback**, read on demand
when a key is absent from `project.yaml`. It is not imported here: before
`/setup-engine` runs it is almost entirely `[TO BE CONFIGURED]` placeholders, and
after it runs `project.yaml` holds the real values.

## Coordination Rules

@.claude/docs/coordination-rules.md

## Collaboration Protocol

**User-driven collaboration, not autonomous execution.**
Every task follows: **Question -> Options -> Decision -> Draft -> Approval**

- Agents MUST ask "May I write this to [filepath]?" before using Write/Edit tools
  (exempt: `active.md` appends, agent memory, a subagent's new file at the path
  its orchestrating skill named; see `.claude/rules/agent-memory.md`)
- Agents MUST show drafts or summaries before requesting approval
- Multi-file changes require explicit approval for the full changeset
- No commits without user instruction
- A skipped or dismissed question is not an answer: act on nothing, re-ask in
  plain text and wait
- Started outside this file's folder? Warn first: hooks, deny rules and the
  ask-first mode load only when Claude Code starts here

See `docs/COLLABORATIVE-DESIGN-PRINCIPLE.md` for full protocol and examples.

> **First session?** Say "make me a game" (`/prototype`), or run `/start` to begin
> the guided onboarding flow.

## Coding Standards

@.claude/docs/coding-standards.md

## Context Management

Read `.claude/docs/context-management.md` on demand — it is a reference, not
session context. Two of its conventions are load-bearing and cited by name
elsewhere in the repo, so they are restated here rather than lost:

- **`production/session-state/active.md` is the session checkpoint.** The file is
  the memory, not the conversation. Read it first after any compaction, crash, or
  `/clear`.
- **Helpers in `.claude/scripts/` emit observations, never verdicts.** A script
  that scores or judges will eventually contradict a mode or override it cannot
  see. (Cited by `artifact-check.sh` and `adr-dep-graph.sh`.)
