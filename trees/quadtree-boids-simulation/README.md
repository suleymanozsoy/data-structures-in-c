# Boids Simulation with Quadtree Spatial Partitioning (C)

A Data Structures course project implementing spatial partitioning to accelerate neighbor searches in a 2D boids simulation. The simulation compares three search strategies:

- **Brute force:** compare every boid with all other boids.
- **Quadtree:** rebuild a spatial index each frame and query nearby candidates.
- **Incremental update:** retain the tree between frames and update boids that leave their current leaf.

The quadtree implementation includes recursive insertion, subdivision (`split`), rectangular range queries, height/node counting, in-place removal and merging, and nearest-neighbor search with bounding-box pruning.

## Results

Benchmarks from the course project, with 200 frames, seed 42, and random starting positions. Timings are machine-dependent.

| Boids | Brute force (ms/frame) | Quadtree (ms/frame) | Incremental update (ms/frame) |
| ---: | ---: | ---: | ---: |
| 100 | 0.006 | 0.009 | 0.006 |
| 500 | 0.153 | 0.095 | 0.082 |
| 1,000 | 0.571 | 0.303 | 0.278 |
| 2,000 | 2.297 | 1.178 | 1.093 |
| 5,000 | 13.255 | 6.356 | 6.125 |
| 10,000 | 54.392 | 19.819 | 19.632 |

At 10,000 boids, the rebuilt-quadtree approach was about **2.74x faster** than brute force in this experiment. Incremental updates reduced tree upkeep from **0.443 ms/frame** to **0.162 ms/frame**. Complete measurements are in [`benchmark_results.txt`](benchmark_results.txt), and the project analysis is in [`report.pdf`](report.pdf).

## Build and run

Requires a C compiler (`gcc`) and `make`. The project includes the required raylib source code.

```sh
make           # build graphical simulation
./boids        # run simulation (macOS/Linux)
make test      # run automated checks
make bench     # build benchmark program
make asan      # optional sanitizer checks (macOS/Linux)
```

In the graphical simulation: `M` switches between the three methods, `T` toggles quadtree boxes, and `R` restarts the simulation. On Windows, the graphical executable is `boids.exe`.

Example benchmark:

```sh
./bench --method quadtree --n 10000 --frames 200
./bench --method update --n 10000 --frames 200
./bench --method quadtree --n 10000 --nearest 5000
```

## Project structure

- `src/quadtree.c` — quadtree operations (student-implemented task functions plus provided helpers)
- `src/boids.c` — simulation and quadtree integration (student-implemented task functions plus provided simulation code)
- `src/bench.c` — provided benchmark harness
- `tests/` — provided automated tests
- `raylib/` — bundled third-party raylib source and its license
- `report.pdf` — performance and algorithmic discussion

## Attribution

This project was completed as part of a university Data Structures assignment. The starter framework, test suite, Makefile, simulation framework, and bundled raylib code were provided with the assignment. The student's implementations are contained in the sections marked **YOUR WORK** within `src/quadtree.c` and `src/boids.c`. This project is shared for educational and portfolio purposes; starter framework and third-party components are credited above.
