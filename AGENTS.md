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
- Image I/O uses stb_image v2.34 / stb_image_write v1.19 in src/common/ (nothings/stb commit 6b5799b); programs include "common/image.h", no -I flag needed.
- We chose stb over the TA's C++/CLI template because the template only builds on Windows and a teammate uses Arch Linux.
- data/input/lena.png is a 512x512 RGBA PNG (alpha all 255, R==G==B); readImage drops alpha, so it loads as 3 channels.
- Image.channels comes from the file minus alpha (1 or 3); filter loops must use image.channels, never a fixed 3.
- Borders use zero padding (team decision): skip outside neighbours, still divide by k*k. Parallel versions must match.
- src/common/image.h defines STB_IMAGE_IMPLEMENTATION / STB_IMAGE_WRITE_IMPLEMENTATION. Safe only because each binary is a single .cpp; if a binary ever has two .cpp, keep those defines in exactly one TU (or a dedicated image.cpp).
- Each version is its own single-file program with its own main in src/ (sequential.cpp, mpi.cpp); the filter loop is duplicated per binary because each has its own main. Shared image I/O lives in src/common/.
- MPI (src/mpi.cpp, build with mpic++, run with mpirun -np N): rank 0 sends each rank its owned rows +/- radius halo via MPI_Send, each rank filters only its owned rows, MPI_Gatherv collects. Output is byte-identical to sequential for any np and odd kernel (tested np=1..8, kernels 1/3/5/7, idle ranks np>height).
- MPI/sequential args: <input> <output> [kernel]. Input and output are required (no defaults; missing ones crash); kernel defaults to 3. MPI times total (distribute+compute+gather) with MPI_Wtime, so it can exceed sequential on small images.
- Windows MPI (MS-MPI 10.1 runtime + SDK via winget): g++ -std=c++17 -O2 -Wall -Wextra -I "C:\Program Files (x86)\Microsoft SDKs\MPI\Include" src/mpi.cpp -o build/mpi -L "C:\Program Files (x86)\Microsoft SDKs\MPI\Lib\x64" -lmsmpi, then mpiexec -n 4 .\build\mpi.exe <in> <out> 3. MinGW links msmpi.lib directly.
- Filtering split into row ranges gives identical output to one pass (tested 2..512 parts), so splitting by rows is safe.
- Even kernel sizes are rejected in main (team decision): the loops read (k+1)^2 pixels but divide by k^2. All versions must reject them.
- No error handling (team decision): a missing input file silently gives a 0 x 0 image and ~0 ms, so check the "image:" line.

---

THIS FILE MUST BE DELETED BEFORE THE SUBMISSION
