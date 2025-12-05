# HPC Cluster Deployment Guide

Complete step-by-step guide for running the Monte Carlo Energy Optimization project on an HPC cluster with Slurm.

---

## 📋 Pre-requisites

Before starting, you need:
- SSH access to your HPC cluster
- Your cluster account name
- Knowledge of available partitions/queues
- Basic familiarity with Slurm commands

---

## 🚀 Step 1: Transfer Code to Cluster

### Option A: Using Git (Recommended)

```bash
# SSH to your cluster
ssh username@cluster.example.edu

# Navigate to your work directory
cd $HOME  # or cd /scratch/$USER or wherever you have space

# Clone the repository
git clone https://github.com/KipianiNikoloz/MonteCarlo-Molecule-HPC.git
cd MonteCarlo-Molecule-HPC/MonteCarloEnergyOpt
```

### Option B: Using scp/rsync

```bash
# From your local machine
rsync -avz --exclude 'venv' --exclude 'build' \
  /Users/gregfu/Documents/MonteCarlo-Molecule-HPC/ \
  username@cluster.example.edu:~/MonteCarlo-Molecule-HPC/

# Then SSH to cluster
ssh username@cluster.example.edu
cd ~/MonteCarlo-Molecule-HPC/MonteCarloEnergyOpt
```

---

## 🔧 Step 2: Load Required Modules

Check what modules are available on your cluster:

```bash
# See available modules
module avail

# Look for these (names may vary):
module avail gcc
module avail openmpi
module avail python

# Common module combinations:
# Option 1: GCC + OpenMPI
module load gcc/11.2.0 openmpi/4.1.1 python/3.9

# Option 2: Intel compilers
module load intel/2021.4 intel-mpi/2021.4 python/3.9

# Option 3: Check your cluster documentation
```

### Update `env/modules.txt`

Create or update this file with YOUR cluster's modules:

```bash
# Edit env/modules.txt
nano env/modules.txt
```

Add your specific modules (example):
```bash
module purge
module load gcc/11.2.0
module load openmpi/4.1.1
module load python/3.9
```

Save and test:
```bash
source env/modules.txt
module list  # Verify modules are loaded
```

---

## 🐍 Step 3: Set Up Python Environment

### Option A: Virtual Environment (Recommended)

```bash
# Make sure Python module is loaded
source env/modules.txt

# Run setup script
chmod +x setup_env.sh
./setup_env.sh

# Activate environment
source venv/bin/activate

# Verify
python --version
python -c "import numpy, pandas, matplotlib; print('✓ All packages installed')"
```

### Option B: Conda Environment

```bash
# If your cluster has conda/anaconda
module load anaconda3  # or similar

# Create environment
conda env create -f env/environment.yml

# Activate
conda activate montecarloenergyopt
```

---

## 🔨 Step 4: Build the Code

```bash
# Make sure modules are loaded
source env/modules.txt

# Clean build
make clean

# Build (check for errors)
make

# Verify build
ls -lh build/mc_molecule

# Run tests
make tests
./build/mc_molecule --test
```

### Troubleshooting Build Issues

If build fails, check compiler:
```bash
which mpicxx
mpicxx --version

# If using Intel compilers, you may need:
export CXX=mpiicpc
make clean && make
```

---

## ⚙️ Step 5: Configure Slurm Scripts

You need to update the Slurm scripts with YOUR cluster's settings.

### Find Your Cluster Information

```bash
# Check your account/project
sacctmgr show user $USER

# Check available partitions
sinfo

# Check partition limits
scontrol show partition <partition-name>
```

### Update Slurm Scripts

Edit each `.sbatch` file in the `slurm/` directory:

#### 1. Update `slurm/submit_strong.sbatch`

```bash
nano slurm/submit_strong.sbatch
```

Change these lines:
```bash
#SBATCH --account=ACCOUNT          # Change to your account (e.g., proj123)
#SBATCH --partition=PARTITION      # Change to your partition (e.g., compute, normal, etc.)
#SBATCH --time=00:30:00           # Adjust if needed
```

Example:
```bash
#SBATCH --account=cs558
#SBATCH --partition=compute
#SBATCH --time=01:00:00
```

#### 2. Update `slurm/submit_weak.sbatch`

```bash
nano slurm/submit_weak.sbatch
```

Same changes as above.

#### 3. Update `slurm/profile_cpu.sbatch`

```bash
nano slurm/profile_cpu.sbatch
```

Same changes, and check if `perf` or `LIKWID` are available:
```bash
which perf
which likwid-perfctr
```

---

## 🧪 Step 6: Test with Interactive Job (Optional but Recommended)

Before submitting batch jobs, test interactively:

```bash
# Request interactive node (adjust parameters for your cluster)
salloc -N 1 -n 4 -t 00:30:00 -p compute -A your_account

# Once allocated, run a quick test
source env/modules.txt
cd /path/to/MonteCarloEnergyOpt

mpirun -np 4 ./build/mc_molecule \
  --atoms 24 --steps 1000 --trajectories 1 \
  --output results/cluster_test.csv --verbose

# Check results
cat results/cluster_test_rank0.csv

# Exit interactive session
exit
```

---

## 🚀 Step 7: Submit Batch Jobs

### Create directories for logs and results

```bash
mkdir -p logs results/csv
```

### Submit Strong Scaling Study

```bash
# Submit job
sbatch slurm/submit_strong.sbatch

# Check status
squeue -u $USER

# View output (once job starts)
tail -f logs/strong_*.log
```

### Submit Weak Scaling Study

```bash
sbatch slurm/submit_weak.sbatch
squeue -u $USER
```

### Submit Profiling Job

```bash
sbatch slurm/profile_cpu.sbatch
```

---

## 📊 Step 8: Monitor Jobs

```bash
# Check job queue
squeue -u $USER

# Check specific job
scontrol show job <JOBID>

# Cancel job if needed
scancel <JOBID>

# Check completed jobs
sacct -u $USER --format=JobID,JobName,Partition,State,Time,Elapsed

# View logs
ls -lh logs/
tail -f logs/strong_*.log
tail -f logs/weak_*.log
```

---

## 📈 Step 9: Analyze Results

Once jobs complete:

```bash
# Activate Python environment
source venv/bin/activate  # or conda activate montecarloenergyopt

# Check CSV files
ls -lh results/csv/

# Run analysis
python results/analyze_scaling.py \
  --input results/csv/strong_*.csv \
  --output-dir results/plots/strong

python results/analyze_scaling.py \
  --input results/csv/weak_*.csv \
  --output-dir results/plots/weak

# List generated plots
ls -lh results/plots/
```

---

## 💾 Step 10: Download Results

From your local machine:

```bash
# Download results
rsync -avz username@cluster.example.edu:~/MonteCarlo-Molecule-HPC/MonteCarloEnergyOpt/results/ \
  ./results_from_cluster/

# View plots
cd results_from_cluster/plots
open *.png  # macOS
# or
xdg-open *.png  # Linux
```

---

## 🔍 Common Cluster-Specific Issues

### Issue 1: Out of Memory
```bash
# Increase memory in .sbatch file
#SBATCH --mem=16GB
# or per-CPU
#SBATCH --mem-per-cpu=4GB
```

### Issue 2: Time Limit Exceeded
```bash
# Increase time limit
#SBATCH --time=02:00:00

# Or reduce problem size for testing
# Edit submit_*.sbatch and reduce ATOMS or STEPS
```

### Issue 3: Module Conflicts
```bash
# Always start with module purge
module purge
module load gcc/11.2.0 openmpi/4.1.1
```

### Issue 4: MPI Launch Issues
```bash
# Use srun instead of mpirun in .sbatch files (already done)
srun --ntasks=$RANKS ./build/mc_molecule ...

# NOT: mpirun -np $RANKS ...
```

### Issue 5: Python Package Installation Fails
```bash
# If pip fails, try:
pip install --user numpy pandas matplotlib

# Or use conda instead
conda install numpy pandas matplotlib
```

---

## 📝 Complete Example Workflow

Here's a complete example session:

```bash
# 1. SSH to cluster
ssh myuser@hpc.university.edu

# 2. Navigate to work directory
cd /scratch/$USER

# 3. Clone repo
git clone https://github.com/KipianiNikoloz/MonteCarlo-Molecule-HPC.git
cd MonteCarlo-Molecule-HPC/MonteCarloEnergyOpt

# 4. Update module file
nano env/modules.txt
# Add your modules, save

# 5. Load modules
source env/modules.txt

# 6. Setup Python
./setup_env.sh
source venv/bin/activate

# 7. Build
make clean && make
make tests

# 8. Update Slurm scripts
nano slurm/submit_strong.sbatch  # Update account, partition
nano slurm/submit_weak.sbatch    # Update account, partition

# 9. Create directories
mkdir -p logs results/csv

# 10. Test interactively (optional)
salloc -N 1 -n 4 -t 00:30:00
mpirun -np 4 ./build/mc_molecule --atoms 24 --steps 1000 --output results/test.csv
exit

# 11. Submit jobs
sbatch slurm/submit_strong.sbatch
sbatch slurm/submit_weak.sbatch

# 12. Monitor
watch -n 10 squeue -u $USER
tail -f logs/strong_*.log

# 13. Analyze (after jobs complete)
source venv/bin/activate
python results/analyze_scaling.py --input results/csv/*.csv

# 14. Download to local machine (from local terminal)
rsync -avz myuser@hpc.university.edu:/scratch/$USER/MonteCarlo-Molecule-HPC/MonteCarloEnergyOpt/results/ ./cluster_results/
```

---

## 🎯 Quick Reference Card

### Essential Commands

| Task | Command |
|------|---------|
| Load modules | `source env/modules.txt` |
| Activate Python | `source venv/bin/activate` |
| Build code | `make clean && make` |
| Submit job | `sbatch slurm/submit_strong.sbatch` |
| Check queue | `squeue -u $USER` |
| Cancel job | `scancel <JOBID>` |
| View log | `tail -f logs/strong_*.log` |
| Check results | `ls -lh results/csv/` |
| Analyze | `python results/analyze_scaling.py --input results/csv/*.csv` |

---

## 📚 Cluster-Specific Documentation

Check your cluster's documentation for:
- Available modules and their names
- Partition names and limits
- Account/project names
- Queue policies and priority
- Storage locations ($SCRATCH, $HOME, etc.)
- Maximum job size and time limits

Common HPC systems:
- **NERSC**: https://docs.nersc.gov/
- **TACC**: https://docs.tacc.utexas.edu/
- **OLCF**: https://docs.olcf.ornl.gov/
- Check your institution's HPC documentation

---

## ✅ Checklist Before Submitting Jobs

- [ ] Code transferred to cluster
- [ ] Modules loaded and tested
- [ ] Python environment set up
- [ ] Code builds successfully
- [ ] Unit tests pass
- [ ] Slurm scripts updated with account/partition
- [ ] `logs/` and `results/csv/` directories created
- [ ] Interactive test completed (optional but recommended)
- [ ] Ready to submit!

---

## 🆘 Getting Help

If you encounter issues:

1. Check cluster documentation
2. Contact your cluster's support team
3. Check module versions: `module list`
4. Verify build: `make clean && make`
5. Test small first: `--atoms 12 --steps 100`
6. Review logs: `tail logs/*.log`

---

Good luck with your cluster runs! 🚀
