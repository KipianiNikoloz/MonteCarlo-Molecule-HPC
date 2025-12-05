# EuroHPC-Style Proposal (Outline)

## 1. Executive Summary
- Mini-application for Monte Carlo energy optimization of toy molecules.
- Demonstrates ensemble MPI, OpenMP energy kernels, and neighbor-list optimization.
- Deliverables: reproducible code, scaling study (1–8 nodes), profiling, and container/env scripts.

## 2. Scientific and Technical Objectives
- Simulate bonded molecules with harmonic springs and optional LJ nonbonded interactions.
- Explore simulated annealing schedules to reach low-energy configurations.
- Quantify scaling (strong/weak) and identify kernel bottlenecks.
- Implement one meaningful optimization (neighbor lists) with measurable speedup.

## 3. Methodology
- Algorithm: Metropolis Monte Carlo with geometric cooling; single-atom displacements.
- Parallelism:
  - MPI ensemble: independent trajectories, global best reduction.
  - OpenMP: reductions over bonds/LJ pairs.
- Software stack: C++17, OpenMPI, OpenMP, optional Apptainer container.
- Reproducibility: fixed seeds, CLI-logged parameters, reproduce.md with commands.

## 4. Work Plan and Tasks
- T1: Baseline implementation and correctness tests (week 1).
- T2: Performance baseline on 1 node (week 1–2).
- T3: Strong/weak scaling on 1–8 nodes; collect CSV logs (week 2).
- T4: Profiling with perf/LIKWID; identify hotspots (week 2).
- T5: Implement neighbor-list optimization for LJ; measure speedup (week 3).
- T6: Documentation, plots, and reproducibility artifacts (week 3).

## 5. Resources Requested
- Nodes: up to 8 CPU nodes (dual-socket) for scaling experiments.
- Software modules: gcc/12, openmpi/4.1, likwid (optional).
- Storage: <1 GB for logs and plots.
- Runtime per job: <1 hour for largest scaling case.

## 6. Risk Assessment and Mitigation
- Risk: performance noise on shared systems → mitigation: multiple runs, median reporting.
- Risk: neighbor-list rebuild overhead → mitigation: adjustable skin/rebuild stride.
- Risk: limited time on cluster → mitigation: runnable locally + container fallback.

## 7. Impact and Dissemination
- Educational mini-app illustrating HPC patterns (ensemble MC, OpenMP reductions, neighbor lists).
- Reusable scripts and container improve onboarding for students and new users.
- Results shared via repo, paper outline, and slides.

## 8. Team and Expertise
- Skills: HPC C++/MPI/OpenMP, performance analysis, reproducibility practices.
- Roles: developer (core code), analyst (scaling + profiling), documentation lead.

## 9. Budget and Timeline
- Compute time only; no direct financial cost anticipated.
- 3-week schedule aligned with tasks in Section 4.
