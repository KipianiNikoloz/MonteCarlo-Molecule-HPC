#!/bin/bash
#SBATCH --job-name=mc_profile
#SBATCH --nodes=1
#SBATCH --ntasks-per-node=1
#SBATCH --time=00:15:00
#SBATCH --account=ACCOUNT
#SBATCH --partition=PARTITION
#SBATCH --output=logs/profile_%j.log

set -euo pipefail
module purge
source env/modules.txt

cd "${SLURM_SUBMIT_DIR:-$PWD}"
make

mkdir -p results/csv logs

echo "perf stat on 1 rank"
srun --ntasks=1 perf stat -d ./build/mc_molecule \
  --atoms 256 --steps 100000 --trajectories 1 \
  --T0 1.5 --alpha 0.999 --step-size 0.1 \
  --output results/csv/profile_perf.csv

if command -v likwid-perfctr >/dev/null 2>&1; then
  echo "LIKWID run (MEM group)"
  srun --ntasks=1 likwid-perfctr -C 0 -g MEM ./build/mc_molecule \
    --atoms 256 --steps 100000 --trajectories 1 \
    --T0 1.5 --alpha 0.999 --step-size 0.1 \
    --output results/csv/profile_likwid.csv
fi
