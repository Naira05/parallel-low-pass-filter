# parallel-low-pass-filter

CSE421 High-Performance Computing project: a 3x3 low pass (blur) filter applied to images,
implemented sequentially, with OpenMP, and with MPI, then compared by run time.

## Layout

| Folder         | Contents                                                        |
| -------------- | --------------------------------------------------------------- |
| `src/`         | All filter implementations, plus one `main.cpp` that tests them |
| `common/`      | Shared code: image read/write                                   |
| `data/input/`  | Input images                                                    |
| `data/output/` | Filtered images                                                 |
| `analysis/`    | Timing scripts; `results/` for raw timings, `plots/` for charts |
| `report/`      | Final report                                                    |
| `docs/`        | Project brief                                                   |

## Build and run

Reads PNG, JPG or BMP and always writes PNG. Images are read and written with
[stb_image](https://github.com/nothings/stb) (public domain, two header files in `common/`,
nothing to install). The kernel size is optional, odd, and defaults to 3.

`src/main.cpp` blurs `data/input/lena.png` and writes `data/output/lena_seq.png`.

Build (same on Linux and Windows, from the repo root):

```
mkdir build
g++ -std=c++17 -O2 -Wall -Wextra -Icommon src/sequential.cpp src/main.cpp -o build/lowPass
```

Run:

```
# Linux
./build/lowPass
# Windows (PowerShell)
.\build\lowPass.exe
```

Deadline: LMS submission 19/12/2026 11:59 pm.
