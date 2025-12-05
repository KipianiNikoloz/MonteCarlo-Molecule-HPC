# Quick Start Guide for Team Members

## First Time Setup (5 minutes)

### 1. Clone the repository
```bash
git clone <repository-url>
cd MonteCarlo-Molecule-HPC/MonteCarloEnergyOpt
```

### 2. Install C++ dependencies (if not already installed)

**On macOS:**
```bash
brew install gcc open-mpi libomp
```

**On Linux (Ubuntu/Debian):**
```bash
sudo apt-get install build-essential libopenmpi-dev
```

**On HPC cluster:**
```bash
module load gcc openmpi
# or check env/modules.txt for your cluster
```

### 3. Set up Python environment
```bash
./setup_env.sh
```

That's it! You're ready to go.

---

## Daily Workflow

### Building and Testing
```bash
# Build the C++ code
make

# Run unit tests
make tests

# Quick test run
./build/mc_molecule --test
```

### Running Simulations
```bash
# Activate Python environment (for analysis)
source venv/bin/activate

# Run a quick simulation
mpirun -np 2 ./build/mc_molecule \
  --atoms 24 --steps 1000 --trajectories 1 \
  --output results/test_run.csv

# Run with Lennard-Jones forces
mpirun -np 4 ./build/mc_molecule \
  --atoms 50 --steps 5000 --trajectories 1 \
  --enable-lj --neighbor-list on \
  --output results/lj_run.csv
```

### Analyzing Results
```bash
# Make sure venv is activated
source venv/bin/activate

# Analyze scaling data
python results/analyze_scaling.py \
  --input results/csv/*.csv \
  --output-dir results/plots

# View the plots
open results/plots/strong_scaling_time.png  # macOS
# or
xdg-open results/plots/strong_scaling_time.png  # Linux
```

### When done for the day
```bash
deactivate  # Exit Python virtual environment
```

---

## Common Tasks

### Run a custom molecule
```bash
mpirun -np 2 ./build/mc_molecule \
  --bonds-file data/sample_molecule.txt \
  --steps 10000 --output results/custom.csv
```

### Clean and rebuild
```bash
make clean
make
```

### Update Python dependencies
```bash
source venv/bin/activate
pip install -r requirements.txt
```

### Run on HPC cluster (Slurm)
```bash
# Edit the job scripts first to set your account/partition
# Then submit:
sbatch slurm/submit_strong.sbatch
sbatch slurm/submit_weak.sbatch

# Check job status
squeue -u $USER
```

---

## Troubleshooting

### "Command not found: mpirun"
Install OpenMPI or load the MPI module on your cluster.

### "No module named 'numpy'"
Activate the virtual environment: `source venv/bin/activate`

### Build fails with OpenMP errors
On macOS, make sure libomp is installed: `brew install libomp`

### Permission denied on setup_env.sh
Make it executable: `chmod +x setup_env.sh`

---

## Project Structure Quick Reference

```
MonteCarloEnergyOpt/
├── src/            # C++ source code
├── build/          # Compiled executables (generated)
├── results/        # Output CSV files and plots
├── data/           # Sample molecule files
├── slurm/          # HPC job submission scripts
├── env/            # Environment configurations
├── venv/           # Python virtual environment (generated)
├── Makefile        # Build system
└── requirements.txt # Python dependencies
```

---

## Getting Help

- Read `README.md` for detailed documentation
- Check `PYTHON_SETUP.md` for Python environment details
- Look at `reproduce.md` for exact reproduction commands
- See `docs/` for papers and proposals

## Key Files to Know

- **Build**: `Makefile`
- **Main code**: `src/main.cpp`, `src/annealer.cpp`
- **Analysis**: `results/analyze_scaling.py`
- **Sample data**: `data/sample_molecule.txt`
- **Dependencies**: `requirements.txt`, `env/environment.yml`
