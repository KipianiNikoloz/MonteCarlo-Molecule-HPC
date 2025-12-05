# Monte Carlo Energy Optimization Mini-App

## Abstract
Small-scale HPC mini-application for Monte Carlo + simulated annealing on a toy molecule with harmonic bonds and optional Lennard-Jones term. Demonstrates ensemble MPI parallelism, OpenMP energy kernels, neighbor-list optimization, and scaling on 1–8 nodes.

## 1. Introduction
- Motivation: simple but realistic molecular optimization workload.
- Goals: reproducible ensemble Monte Carlo, clear scaling story, portable CPU-first implementation.
- Contributions: MPI+OpenMP codebase, performance baselines, neighbor-list optimization, profiling data.

## 2. Model
- Atoms with 3D coordinates; bonded pairs (i,j) with rest length r0 and spring constant k.
- Baseline energy: `E = sum_bonds k_ij (|x_i - x_j| - r0)^2`.
- Optional nonbonded Lennard-Jones with cutoff to motivate neighbor lists.
- Molecule generators: chain, ring, random; bonds-file parser for custom systems.

## 3. Algorithms
- Metropolis Monte Carlo with single-atom displacements and simulated annealing:
  - T(t) = T0 * alpha^t (or alpha from T_end).
  - Accept p = min(1, exp(-(E'-E)/T)).
  - Track best energy/configuration.
- Neighbor lists (Verlet) for LJ:
  - Cutoff + skin; rebuild on displacement threshold or stride.
  - Skip bonded pairs.

## 4. Parallelization
- MPI: ensemble trajectories per rank; independent RNG seeds; final MPI_Reduce on best energy.
- OpenMP: reductions over bonds and LJ pairs.
- Hybrid design allows scaling across nodes with multi-threaded kernels.

## 5. Implementation
- Language: C++17, `mpicxx -O3 -march=native -fopenmp`.
- Key components:
  - `Molecule` struct (atoms, bonds, generators, bonds-file loader).
  - `EnergyCalculator` (bond + LJ, neighbor-list aware).
  - `MonteCarloAnnealer` (moves, acceptance, annealing schedule).
  - CLI via `options.cpp`; CSV logging.
- Reproducibility: fixed seeds, recorded parameters, `reproduce.md`.

## 6. Experimental Setup
- Hardware: describe CPU model, interconnect, node layout; module stack (see env/modules.txt).
- Compiler flags and MPI launch parameters (tasks per node, OMP threads).
- Workloads:
  - Baseline: N_atoms=128, steps=1e5, 1 trajectory per rank.
  - Strong scaling: fixed workload, nodes {1,2,4,8}.
  - Weak scaling: constant work per rank, scaling ranks proportionally.
- Logging: per-rank CSV under results/, aggregated with analyze_scaling.py.

## 7. Results
- **Correctness:** energy decreases during annealing; acceptance rates reported.
- **Strong scaling:** plot wall time and efficiency (Figure: results/plots/strong_scaling_time.png).
- **Weak scaling:** plot wall time vs ranks (Figure: results/plots/weak_scaling_time.png).
- **Optimization:** neighbor list yields speedup on LJ workloads; show before/after timing.
- **Profiling:** perf/LIKWID identifies bond/LJ kernels as hotspots; cache-friendly neighbor lists improve cycles.

## 8. Discussion
- Bottlenecks: memory bandwidth in LJ loop; rebuild cost; MPI overhead negligible.
- Neighbor list effectiveness depends on density and cutoff.
- Determinism and numerical stability considerations.
- Limitations: toy potentials, no domain decomposition, simple annealing schedule.

## 9. Conclusion
- Delivered reproducible HPC mini-app with clear scaling behavior.
- Future work: GPU offload (OpenACC), adaptive step sizes, more realistic force fields.

## References
- Cite standard Monte Carlo and molecular simulation references as needed.
