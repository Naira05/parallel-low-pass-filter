# parallel-low-pass-filter

CSE421 High-Performance Computing project: a 3x3 low pass (blur) filter applied to images,
implemented sequentially, with OpenMP, and with MPI, then compared by run time.

## Layout

| Folder         | Contents                                                        |
| -------------- | --------------------------------------------------------------- |
| `common/`      | Shared code: image read/write, kernel, border handling          |
| `sequential/`  | Sequential version (baseline)                                   |
| `openmp/`      | OpenMP version                                                  |
| `mpi/`         | MPI version                                                     |
| `data/input/`  | Input images                                                    |
| `data/output/` | Filtered images                                                 |
| `analysis/`    | Timing scripts; `results/` for raw timings, `plots/` for charts |
| `report/`      | Final report                                                    |
| `docs/`        | Project brief                                                   |

## Sequential

Reads PNG, JPG or BMP and always writes PNG. Images are read and written with
[stb_image](https://github.com/nothings/stb) (public domain, two header files in `common/`,
nothing to install). The kernel size is optional, odd, and defaults to 3.

Build (same on Linux and Windows, from the repo root):

```
g++ -std=c++17 -O2 -Wall -Wextra -Icommon sequential/lowPass.cpp -o sequential/lowPass
```

Run:

```
# Linux
./sequential/lowPass data/input/lena.png data/output/lena_seq.png 3
# Windows (PowerShell)
.\sequential\lowPass.exe data\input\lena.png data\output\lena_seq.png 3
```

Deadline: LMS submission 19/12/2026 11:59 pm.
