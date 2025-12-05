# Reproducibility Guide

## Local laptop / workstation
1) Build: `make`
2) Sanity run (single rank):  
   `./build/mc_molecule --steps 200 --atoms 8 --trajectories 1 --output results/run_local.csv`
3) Multi-rank (OpenMPI):  
   `mpirun -np 4 ./build/mc_molecule --steps 1000 --atoms 16 --trajectories 1 --T0 1.5 --alpha 0.995 --step-size 0.15 --output results/run_local.csv`
4) Tests: `make tests` or `./build/mc_molecule --test`
5) Scaling plots:  
   `python results/analyze_scaling.py --input results/csv/scaling_example.csv --output-dir results/plots`

## Cluster (Slurm)
- Module stack: see `env/modules.txt`
- Strong scaling:  
  `sbatch slurm/submit_strong.sbatch`
- Weak scaling:  
  `sbatch slurm/submit_weak.sbatch`
- Profiling example:  
  `sbatch slurm/profile_cpu.sbatch`

## Containers
- Build Apptainer image: `apptainer build env/project.sif env/project.def`
- Run via wrapper: `APPTAINER_IMAGE=env/project.sif NP=4 ./run.sh --steps 500 --atoms 12`

## RNG determinism
- Base seed controlled by `--seed`. Each trajectory uses `seed + rank*7919 + traj*104729`.

## Compiler flags
- Default: `-O3 -std=c++17 -march=native -fopenmp` via `mpicxx`.

## Data
- Procedurally generated molecules; optional bonds file `data/sample_molecule.txt`.
