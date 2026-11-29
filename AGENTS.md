# AGENT.md

Read this at the start of every session. Keep it short. Every line here is read every time.

## Goal

Correct, simple, well-tested code that I (the human) fully understand and can explain.
Quality over speed. If something is unclear, ask one short question instead of guessing.
The project requirements can be found in PROJECT.md file.

## Commands

The team uses Linux and Windows. Don't assume one OS.

- Keep code portable: no OS-specific calls or paths unless wrapped and noted.
- Build: `make` (or the exact command in README.md)
- Run: see README.md
- If a command differs per OS, list both here (e.g. Linux vs Windows).
  Always use these exact commands. If one is wrong or missing, fix it here.

## Before you say "done"

1. Build with warnings on (`-Wall -Wextra`), fix every warning.
2. Run the code and the tests. Do not claim it works without running it.
3. Check edge cases: empty input, size 1, odd sizes, bad arguments.
4. Re-read your own diff like a reviewer. Remove dead code and debug prints.
5. Report what you ran and what the real output was. Never invent results.

## Research

Don't rely on memory for APIs, flags, or library behavior. Search the web or read the official docs first, then use what you find. When unsure, say so and check.

## Code style

- Simple, plain code. No clever tricks, no unneeded abstractions.
- Clear names over comments. Short functions that do one thing.
- Comments are short, plain English, and explain why, not what.
- Match the style already in the repo. Don't reformat files you didn't change.
- Don't copy code from other teams or online without saying so.

## Boundaries

- Ask before: adding dependencies, deleting files, big refactors, changing the folder structure.
- Never commit secrets, binaries, or generated output.
- Small commits with plain messages (`fix off-by-one in row split`).

## When stuck

Read the actual error. Make the smallest repro. Search the exact error text. If still stuck after two tries, stop and tell me what you tried.

## Keep this file alive

When you learn something non-obvious that would save time next session (a build gotcha, a wrong command, a repeated mistake, a decision we made), add one short line below.
Rules: only add verified facts, never guesses. One line each. If a line is outdated, fix or delete it. Keep this whole file under ~80 lines.

## Project notes

<!-- add short verified lines here -->

---

THIS FILE MUST BE DELETED BEFORE THE SUBMISSION
