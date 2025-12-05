# Slurm scripts

- `submit_strong.sbatch`: fixed workload, varies ranks for strong scaling.
- `submit_weak.sbatch`: constant work per rank for weak scaling.
- `profile_cpu.sbatch`: perf/LIKWID profiling example.

Set `#SBATCH --account/--partition` before submission. Logs land in `logs/`.
