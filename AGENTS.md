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
- Comments are lowercase, short, and explain why, not what.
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
- Image I/O uses stb_image v2.34 / stb_image_write v1.19 in common/ (nothings/stb commit 6b5799b); build needs -Icommon.
- We chose stb over the TA's C++/CLI template because the template only builds on Windows and a teammate uses Arch Linux.
- data/input/lena.png is a 512x512 RGBA PNG (alpha all 255, R==G==B); readImage drops alpha, so it loads as 3 channels.
- Image.channels comes from the file minus alpha (1 or 3); filter loops must use image.channels, never a fixed 3.
- Borders use zero padding (team decision): skip outside neighbours, still divide by k*k. Parallel versions must match.
- common/ holds only image I/O (image.h, header-only). image.h only declares stb; exactly one .cpp (src/main.cpp) defines STB_IMAGE_IMPLEMENTATION / STB_IMAGE_WRITE_IMPLEMENTATION before including it.
- Each version (sequential/openmp/mpi) keeps its own filter loop in its own src/*.cpp; never move the filter into common/. src/main.cpp runs and tests all of them.
- Filtering split into row ranges gives identical output to one pass (tested 2..512 parts), so splitting by rows is safe.
- Even kernel sizes are rejected in main (team decision): the loops read (k+1)^2 pixels but divide by k^2. All versions must reject them.
- No error handling (team decision): a missing input file silently gives a 0 x 0 image and ~0 ms, so check the "image:" line.

---

THIS FILE MUST BE DELETED BEFORE THE SUBMISSION
