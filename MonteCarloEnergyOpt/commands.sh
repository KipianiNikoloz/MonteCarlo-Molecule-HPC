#!/bin/bash
# Quick commands reference for Monte Carlo Energy Optimization project

cat << 'EOF'

╔═══════════════════════════════════════════════════════════════════════╗
║           MONTE CARLO ENERGY OPTIMIZATION - COMMAND REFERENCE         ║
╚═══════════════════════════════════════════════════════════════════════╝

📦 SETUP COMMANDS
─────────────────────────────────────────────────────────────────────────
  ./setup_env.sh                   Create Python virtual environment
  source venv/bin/activate         Activate Python environment
  deactivate                       Exit Python environment
  make                             Build C++ code
  make clean                       Clean build artifacts
  make tests                       Run unit tests

🔬 SIMULATION COMMANDS
─────────────────────────────────────────────────────────────────────────
Quick test:
  mpirun -np 2 ./build/mc_molecule --atoms 24 --steps 1000 --trajectories 1

With Lennard-Jones:
  mpirun -np 4 ./build/mc_molecule --atoms 50 --steps 5000 \
    --enable-lj --neighbor-list on --output results/lj_test.csv

Custom molecule:
  mpirun -np 2 ./build/mc_molecule --bonds-file data/sample_molecule.txt \
    --steps 10000 --output results/custom.csv

Unit tests:
  ./build/mc_molecule --test

📊 ANALYSIS COMMANDS
─────────────────────────────────────────────────────────────────────────
Analyze scaling:
  python results/analyze_scaling.py --input results/csv/*.csv \
    --output-dir results/plots

View results:
  open results/plots/*.png         # macOS
  xdg-open results/plots/*.png     # Linux

🖥️  CLUSTER COMMANDS
─────────────────────────────────────────────────────────────────────────
Submit jobs:
  sbatch slurm/submit_strong.sbatch
  sbatch slurm/submit_weak.sbatch
  sbatch slurm/profile_cpu.sbatch

Check status:
  squeue -u $USER
  sacct -j <jobid>

View logs:
  tail -f logs/*.log

🔧 DEVELOPMENT COMMANDS
─────────────────────────────────────────────────────────────────────────
Git workflow:
  git status
  git add -A
  git commit -m "message"
  git push origin main

Check for errors:
  make 2>&1 | grep -i error

Update Python deps:
  pip install -r requirements.txt

📖 DOCUMENTATION
─────────────────────────────────────────────────────────────────────────
  QUICKSTART_TEAM.md               Start here for team members
  PYTHON_SETUP.md                  Python environment details
  README.md                        Full project documentation
  reproduce.md                     Exact reproduction commands
  ENV_SETUP_SUMMARY.md             Environment setup summary

🎯 QUICK EXAMPLES
─────────────────────────────────────────────────────────────────────────
# Complete workflow
make && mpirun -np 2 ./build/mc_molecule --atoms 24 --steps 1000 \
  --output results/test.csv && source venv/bin/activate && \
  python results/analyze_scaling.py --input results/csv/*.csv

# Performance test
time mpirun -np 4 ./build/mc_molecule --atoms 100 --steps 10000 \
  --enable-lj --neighbor-list on

# Deterministic run (fixed seed)
mpirun -np 2 ./build/mc_molecule --atoms 24 --steps 5000 --seed 12345

═══════════════════════════════════════════════════════════════════════

💡 TIP: Add this to your ~/.bashrc or ~/.zshrc for quick access:
    alias mchelp='cd /path/to/project && ./commands.sh'

EOF
