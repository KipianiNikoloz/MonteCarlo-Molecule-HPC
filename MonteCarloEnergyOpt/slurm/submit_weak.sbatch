#!/bin/bash
#SBATCH --job-name=mc_weak
#SBATCH --nodes=8
#SBATCH --ntasks-per-node=4
#SBATCH --time=00:30:00
#SBATCH --account=ACCOUNT
#SBATCH --partition=PARTITION
#SBATCH --output=logs/weak_%j.log

set -euo pipefail
module purge
source env/modules.txt

cd "${SLURM_SUBMIT_DIR:-$PWD}"
make

ATOMS=128          # work per rank (keep constant)
STEPS=50000
TRAJ=1

mkdir -p results/csv logs

for RANKS in 1 2 4 8 16 32; do
  if [[ $RANKS -gt $SLURM_NTASKS ]]; then
    echo "Skipping ranks=$RANKS (allocation has $SLURM_NTASKS tasks)"
    continue
  fi
  echo "Running weak scaling with $RANKS ranks"
  srun --ntasks=$RANKS ./build/mc_molecule \
    --atoms $ATOMS --steps $STEPS --trajectories $TRAJ \
    --T0 1.5 --alpha 0.999 --step-size 0.1 \
    --output results/csv/weak_r${RANKS}.csv
done
