# Pitch Slides Outline (5 slides)

1) Problem & Goal  
   - Toy molecule energy minimization via Monte Carlo + simulated annealing.  
   - Why HPC: ensemble trajectories, heavy energy kernels.

2) Model & Algorithm  
   - Harmonic bonds (+ optional LJ).  
   - Metropolis moves, temperature schedule, acceptance rule.

3) Parallel Design  
   - MPI ranks = independent trajectories; reduction on best energy.  
   - OpenMP for bond/LJ reductions; neighbor-list option for LJ.

4) Performance Story  
   - Baseline 1-node timing + acceptance trends.  
   - Strong/weak scaling plots (time, efficiency).  
   - Optimization: neighbor list → speedup; profiling highlights.

5) Reproducibility & Next Steps  
   - CLI, seeds, env/ + Slurm scripts, Apptainer.  
   - Future: GPU offload, adaptive steps, richer potentials.
