# parallel-low-pass-filter

CSE421 High-Performance Computing project: a 3x3 low pass (blur) filter applied to images,
implemented sequentially, with OpenMP, and with MPI, then compared by run time.

## Layout

| Folder         | Contents                                                            |
| -------------- | ------------------------------------------------------------------- |
| `src/`         | Filter programs, each its own program (`sequential.cpp`, `mpi.cpp`) |
| `src/common/`  | Shared image I/O (`image.h` + stb headers)                          |
| `data/input/`  | Input images                                                        |
| `data/output/` | Filtered images                                                     |
| `analysis/`    | Timing scripts; `results/` for raw timings, `plots/` for charts     |
| `report/`      | Final report                                                        |
| `docs/`        | Project brief                                                       |

## Build and run

Reads PNG, JPG or BMP and always writes PNG, using [stb_image](https://github.com/nothings/stb)
(public domain, headers in `src/common/`, nothing to install). Each version is its own
single-file program. Input and output paths are required; the kernel size is optional, must
be odd, and defaults to 3.

### Sequential

Linux:

```
mkdir -p build
g++ -std=c++17 -O2 -Wall -Wextra src/sequential.cpp -o build/sequential
./build/sequential data/input/lena_512.png data/output/lena_512_seq.png 3
```

Windows:

```
mkdir -p build
g++ -std=c++17 -O2 -Wall -Wextra src/sequential.cpp -o build/sequential
.\build\sequential.exe data\input\lena_512.png data\output\lena_512_seq.png 3
```

Arguments: `<program> <input> <output> [kernel]`

- `<input>` and `<output>` are required paths. The program does not validate that both are present, so omitting either may cause it to crash.
- `[kernel]` is an optional odd integer and defaults to `3`.

### MPI

Linux:

```
mkdir -p build
mpic++ -std=c++17 -O2 -Wall -Wextra src/mpi.cpp -o build/mpi
mpirun -np 4 ./build/mpi data/input/lena_512.png data/output/lena_512_mpi.png 3
```

Windows:

```
mkdir -p build
g++ -std=c++17 -O2 -Wall -Wextra -I "C:\Program Files (x86)\Microsoft SDKs\MPI\Include" src/mpi.cpp -o build/mpi -L "C:\Program Files (x86)\Microsoft SDKs\MPI\Lib\x64" -lmsmpi
mpiexec -n 4 .\build\mpi.exe data\input\lena_512.png data\output\lena_512_mpi.png 3
```

Arguments: `<program> <input> <output> [kernel]`

- `<input>` and `<output>` are required paths. The program does not validate that both are present, so omitting either may cause it to crash.
- `[kernel]` is an optional odd integer and defaults to `3`.
- Configure the number of ranks in the MPI launcher: use `mpirun -np <ranks>` or `mpiexec -n <ranks>` before the program name, as in the examples above.

### OpenMP

Linux:

```
mkdir -p build
g++ -std=c++17 -O2 -Wall -Wextra -fopenmp src/openmp.cpp -o build/openmp
./build/openmp data/input/lena_512.png data/output/lena_512_omp.png 11 5
```

Windows:

```
mkdir -p build
g++ -std=c++17 -O2 -Wall -Wextra -fopenmp src/openmp.cpp -o build/openmp
.\build\openmp.exe data\input\lena_512.png data\output\lena_512_omp.png 3 5 dynamic 16
```

Arguments: `<program> <input> <output> [kernel] [threads] [schedule] [chunk]`

- `<input>` and `<output>` are required paths.
- `[kernel]` is an optional odd integer and defaults to `3`.
- `[threads]` is the optional thread count and defaults to `4`.
- `[schedule]` may be `static`, `dynamic`, or `guided`; it defaults to `static`. An unrecognized value prints a warning and falls back to static.
- `[chunk]` is the optional schedule chunk size passed to `omp_set_schedule`; it defaults to `0`. Per the [OpenMP 6.1 specification](https://www.openmp.org/spec-html/6.1/openmpse181.html), values below `1` use the selected schedule's default chunk behavior:
  - `static`: divides iterations into approximately equal chunks, with at most one chunk per thread.
  - `dynamic`: defaults to a chunk size of `1`.
  - `guided`: defaults to a minimum chunk size of `1`.



