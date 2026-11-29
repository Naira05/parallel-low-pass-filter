# parallel-low-pass-filter

CSE421 High-Performance Computing project: a 3x3 low pass (blur) filter applied to images,
implemented sequentially, with OpenMP, and with MPI, then compared by run time.

## Layout

| Folder | Contents |
|---|---|
| `common/` | Shared code: image read/write, kernel, border handling |
| `sequential/` | Sequential version (baseline) |
| `openmp/` | OpenMP version |
| `mpi/` | MPI version |
| `data/input/` | Input images |
| `data/output/` | Filtered images |
| `analysis/` | Timing scripts; `results/` for raw timings, `plots/` for charts |
| `report/` | Final report |
| `docs/` | Project brief |

Deadline: LMS submission 19/12/2026 11:59 pm.
