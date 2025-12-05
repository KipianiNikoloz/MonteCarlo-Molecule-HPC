# Monte Carlo Energy Optimization Mini-App

MPI + OpenMP Monte Carlo + simulated annealing mini-application for a toy molecule. Each MPI rank runs independent trajectories; OpenMP parallelizes energy evaluation. Outputs per-rank CSV logs for scaling analysis.

## Build
- **Prereqs**: C++17 compiler, MPI, OpenMP.
- **C++ build**: `make`
- **Run tests**: `make tests`
- **Python setup**: `./setup_env.sh` (see [PYTHON_SETUP.md](PYTHON_SETUP.md) for details)
- **Alternative**: Conda env with `conda env create -f env/environment.yml`
- **Apptainer**: build `env/project.def` if desired.

## Quickstart
```bash
make
mpirun -np 2 ./build/mc_molecule --atoms 12 --steps 1000 --trajectories 2 --T0 1.5 --alpha 0.995 \
  --step-size 0.15 --molecule-type ring --output results/run.csv
```
Enable Lennard-Jones + neighbor lists:
```bash
mpirun -np 4 ./build/mc_molecule --atoms 24 --steps 2000 --trajectories 1 \
  --enable-lj --neighbor-list on --lj-cutoff 2.5 --lj-epsilon 0.2
```
Use a bonds file: `--bonds-file data/sample_molecule.txt` (0-based `i j r0 k`).

## CLI (key options)
- `--atoms N`, `--molecule-type chain|ring|random`, `--bonds-file FILE`
- `--steps S`, `--trajectories K`
- `--T0 T`, `--alpha A` (or `--T_end T` to auto-set alpha)
- `--step-size S`, `--seed N`
- `--enable-lj`, `--neighbor-list on|off`, `--lj-sigma`, `--lj-epsilon`, `--lj-cutoff`, `--neighbor-skin`
- `--output PATH`, `--verbose`, `--test`

## Outputs
Per-rank CSV under `results/` (prefix from `--output`):
`rank,traj_id,seed,N_atoms,N_bonds,steps,T0,alpha,step_size,enable_lj,use_neighbor_list,final_energy,best_energy,acceptance_rate,runtime_seconds`
Root prints global best energy reduced across ranks.

## Project layout
- `src/` C++17 core (MPI/OpenMP annealer)
- `data/` sample molecule + fetch stub
- `env/` conda + module list + Apptainer recipe
- `slurm/` strong/weak scaling + profiling scripts
- `results/` sample CSV + plotting script
- `docs/` paper/proposal/slide outlines
- `reproduce.md` exact commands for local + Slurm reruns

## Profiling & scaling
- Use `slurm/profile_cpu.sbatch` for perf/LIKWID examples.
- `results/analyze_scaling.py` parses CSV logs into strong/weak scaling plots.
- Strong scaling: fixed atoms/steps, vary nodes/ranks.
- Weak scaling: constant work per rank, scale ranks.

## Testing & correctness
- Unit sanity: `make tests` or `./build/mc_molecule --test`.
- Determinism: set `--seed` for reproducible trajectories.

## Notes
- OpenMP threads controlled via `OMP_NUM_THREADS`.
- Neighbor lists rebuild on displacement threshold or stride; disable with `--neighbor-list off`.
