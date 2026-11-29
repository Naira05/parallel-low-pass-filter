# parallel-low-pass-filter

CSE421 High-Performance Computing project: a 3x3 low pass (blur) filter applied to images,
implemented sequentially, with OpenMP, and with MPI, then compared by run time.

## Layout

| Folder         | Contents                                                        |
| -------------- | --------------------------------------------------------------- |
| `src/`         | Filter programs, each its own program (`sequential.cpp`, `mpi.cpp`) |
| `src/common/`  | Shared image I/O (`image.h` + stb headers)                          |
| `data/input/`  | Input images                                                    |
| `data/output/` | Filtered images                                                 |
| `analysis/`    | Timing scripts; `results/` for raw timings, `plots/` for charts |
| `report/`      | Final report                                                    |
| `docs/`        | Project brief                                                   |

## Build and run

Reads PNG, JPG or BMP and always writes PNG, using [stb_image](https://github.com/nothings/stb)
(public domain, headers in `src/common/`, nothing to install). Each version is its own
single-file program. Arguments are `[input] [output] [kernel]`; the kernel is odd and
defaults to 3, and input defaults to `data/input/lena.png`.

### Sequential

Build (same on Linux and Windows, from the repo root):

```
mkdir build
g++ -std=c++17 -O2 -Wall -Wextra src/sequential.cpp -o build/sequential
```

Run:

```
# Linux
./build/sequential data/input/lena.png data/output/lena_seq.png 3
# Windows (PowerShell)
.\build\sequential.exe data\input\lena.png data\output\lena_seq.png 3
```

### MPI

Needs an MPI toolchain (`mpic++` / `mpirun`; Open MPI on Linux here). Build:

```
mpic++ -std=c++17 -O2 -Wall -Wextra src/mpi.cpp -o build/mpi
```

Run with a dynamic number of processes via `-np`:

```
mpirun -np 4 ./build/mpi data/input/lena.png data/output/lena_mpi.png 3
```

Rank 0 splits the image into row bands plus a `radius`-row halo, sends each rank its band,
and gathers the filtered rows back. Output is byte-identical to the sequential version for
any process count and odd kernel. Add `--oversubscribe` if `-np` exceeds your core count.

Deadline: LMS submission 19/12/2026 11:59 pm.
