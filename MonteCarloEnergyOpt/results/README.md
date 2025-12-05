# Results

- `csv/` contains per-rank CSV logs (sample: `scaling_example.csv`).
- `analyze_scaling.py` reads CSV logs and writes plots to `results/plots/`.
- `plots/` will hold generated PNGs and `scaling_summary.csv`.

Each per-rank CSV row matches the runtime header from the application:
`mpi_ranks,rank,traj_id,seed,N_atoms,N_bonds,steps,T0,alpha,step_size,enable_lj,use_neighbor_list,final_energy,best_energy,acceptance_rate,runtime_seconds`.
