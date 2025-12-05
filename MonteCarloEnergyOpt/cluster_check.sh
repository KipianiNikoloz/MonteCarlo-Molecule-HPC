#!/bin/bash
# Cluster readiness check script
# Run this on your HPC cluster to verify setup before submitting jobs

set -e

echo "╔═══════════════════════════════════════════════════════════════════════╗"
echo "║         CLUSTER SETUP VERIFICATION                                    ║"
echo "╚═══════════════════════════════════════════════════════════════════════╝"
echo ""

ERRORS=0
WARNINGS=0

# Function to check command
check_command() {
    if command -v "$1" &> /dev/null; then
        echo "✓ $1 found: $(which $1)"
        return 0
    else
        echo "✗ $1 NOT FOUND"
        return 1
    fi
}

# Function to check file
check_file() {
    if [ -f "$1" ]; then
        echo "✓ File exists: $1"
        return 0
    else
        echo "✗ File missing: $1"
        return 1
    fi
}

# Function to check directory
check_directory() {
    if [ -d "$1" ]; then
        echo "✓ Directory exists: $1"
        return 0
    else
        echo "⚠ Directory missing: $1 (will be created if needed)"
        return 1
    fi
}

echo "─────────────────────────────────────────────────────────────────────────"
echo "1. CHECKING REQUIRED COMMANDS"
echo "─────────────────────────────────────────────────────────────────────────"

check_command "gcc" || check_command "icc" || check_command "cc" || ((ERRORS++))
check_command "g++" || check_command "icpc" || check_command "c++" || ((ERRORS++))
check_command "mpicxx" || check_command "mpiicpc" || ((ERRORS++))
check_command "mpirun" || check_command "mpiexec" || ((ERRORS++))
check_command "make" || ((ERRORS++))
check_command "python3" || check_command "python" || ((ERRORS++))
check_command "sbatch" || ((WARNINGS++))
check_command "squeue" || ((WARNINGS++))

echo ""
echo "─────────────────────────────────────────────────────────────────────────"
echo "2. CHECKING COMPILER VERSIONS"
echo "─────────────────────────────────────────────────────────────────────────"

if command -v gcc &> /dev/null; then
    echo "GCC version: $(gcc --version | head -n1)"
fi
if command -v mpicxx &> /dev/null; then
    echo "MPI C++ compiler: $(mpicxx --version | head -n1 2>/dev/null || echo 'Version check failed')"
fi
if command -v python3 &> /dev/null; then
    echo "Python version: $(python3 --version)"
elif command -v python &> /dev/null; then
    echo "Python version: $(python --version)"
fi

echo ""
echo "─────────────────────────────────────────────────────────────────────────"
echo "3. CHECKING LOADED MODULES"
echo "─────────────────────────────────────────────────────────────────────────"

if command -v module &> /dev/null; then
    echo "Loaded modules:"
    module list 2>&1 | grep -v "^Currently" || echo "No modules loaded"
else
    echo "⚠ Module system not available (may not be needed)"
    ((WARNINGS++))
fi

echo ""
echo "─────────────────────────────────────────────────────────────────────────"
echo "4. CHECKING PROJECT FILES"
echo "─────────────────────────────────────────────────────────────────────────"

check_file "Makefile" || ((ERRORS++))
check_file "src/main.cpp" || ((ERRORS++))
check_file "src/annealer.cpp" || ((ERRORS++))
check_file "requirements.txt" || ((ERRORS++))
check_file "setup_env.sh" || ((ERRORS++))

echo ""
echo "─────────────────────────────────────────────────────────────────────────"
echo "5. CHECKING SLURM SCRIPTS"
echo "─────────────────────────────────────────────────────────────────────────"

check_file "slurm/submit_strong.sbatch" || ((ERRORS++))
check_file "slurm/submit_weak.sbatch" || ((ERRORS++))

# Check if account/partition are configured
if grep -q "ACCOUNT" slurm/submit_strong.sbatch; then
    echo "⚠ WARNING: slurm/submit_strong.sbatch still has placeholder ACCOUNT"
    echo "  → Update with: #SBATCH --account=your_account"
    ((WARNINGS++))
else
    echo "✓ Account configured in submit_strong.sbatch"
fi

if grep -q "PARTITION" slurm/submit_strong.sbatch; then
    echo "⚠ WARNING: slurm/submit_strong.sbatch still has placeholder PARTITION"
    echo "  → Update with: #SBATCH --partition=your_partition"
    ((WARNINGS++))
else
    echo "✓ Partition configured in submit_strong.sbatch"
fi

echo ""
echo "─────────────────────────────────────────────────────────────────────────"
echo "6. CHECKING DIRECTORIES"
echo "─────────────────────────────────────────────────────────────────────────"

check_directory "src" || ((ERRORS++))
check_directory "slurm" || ((ERRORS++))
check_directory "results" || mkdir -p results
check_directory "logs" || mkdir -p logs
check_directory "results/csv" || mkdir -p results/csv

echo ""
echo "─────────────────────────────────────────────────────────────────────────"
echo "7. CHECKING BUILD"
echo "─────────────────────────────────────────────────────────────────────────"

if [ -f "build/mc_molecule" ]; then
    echo "✓ Executable exists: build/mc_molecule"
    echo "  Size: $(ls -lh build/mc_molecule | awk '{print $5}')"
    echo "  Modified: $(ls -l build/mc_molecule | awk '{print $6, $7, $8}')"
else
    echo "⚠ Executable not found. Run 'make' to build."
    ((WARNINGS++))
fi

echo ""
echo "─────────────────────────────────────────────────────────────────────────"
echo "8. CHECKING PYTHON ENVIRONMENT"
echo "─────────────────────────────────────────────────────────────────────────"

if [ -d "venv" ]; then
    echo "✓ Virtual environment exists: venv/"
    if [ -f "venv/bin/activate" ]; then
        echo "✓ Can activate: source venv/bin/activate"
        # Try to check packages without activating (to avoid subshell issues)
        if [ -f "venv/bin/python" ]; then
            echo ""
            echo "Checking Python packages in venv:"
            ./venv/bin/python -c "import numpy; print('  ✓ NumPy:', numpy.__version__)" 2>/dev/null || echo "  ✗ NumPy not found"
            ./venv/bin/python -c "import pandas; print('  ✓ Pandas:', pandas.__version__)" 2>/dev/null || echo "  ✗ Pandas not found"
            ./venv/bin/python -c "import matplotlib; print('  ✓ Matplotlib:', matplotlib.__version__)" 2>/dev/null || echo "  ✗ Matplotlib not found"
        fi
    fi
else
    echo "⚠ Virtual environment not found. Run './setup_env.sh' to create."
    ((WARNINGS++))
fi

echo ""
echo "─────────────────────────────────────────────────────────────────────────"
echo "9. TESTING BUILD (if executable exists)"
echo "─────────────────────────────────────────────────────────────────────────"

if [ -f "build/mc_molecule" ]; then
    echo "Running quick test..."
    if ./build/mc_molecule --test 2>&1 | grep -q "passed"; then
        echo "✓ Unit tests PASSED"
    else
        echo "⚠ Unit tests may have issues"
        ((WARNINGS++))
    fi
else
    echo "⚠ Skipping test (executable not built yet)"
fi

echo ""
echo "─────────────────────────────────────────────────────────────────────────"
echo "10. CHECKING DISK SPACE"
echo "─────────────────────────────────────────────────────────────────────────"

echo "Current directory: $PWD"
df -h . | tail -1 | awk '{print "Available space: " $4 " (" $5 " used)"}'

echo ""
echo "╔═══════════════════════════════════════════════════════════════════════╗"
echo "║                          SUMMARY                                      ║"
echo "╚═══════════════════════════════════════════════════════════════════════╝"
echo ""

if [ $ERRORS -eq 0 ] && [ $WARNINGS -eq 0 ]; then
    echo "🎉 ALL CHECKS PASSED! You're ready to submit jobs."
    echo ""
    echo "Next steps:"
    echo "  1. If not built: make clean && make"
    echo "  2. Submit jobs: sbatch slurm/submit_strong.sbatch"
    echo "  3. Monitor: squeue -u \$USER"
    exit 0
elif [ $ERRORS -eq 0 ]; then
    echo "⚠️  $WARNINGS WARNING(S) - Review above, but may be okay to proceed"
    echo ""
    echo "Common warnings are usually fine if:"
    echo "  - You haven't built yet (just run 'make')"
    echo "  - You haven't created venv (run './setup_env.sh')"
    echo "  - You need to update Slurm account/partition"
    exit 0
else
    echo "❌ $ERRORS ERROR(S) FOUND - Fix these before submitting jobs"
    echo ""
    echo "Common fixes:"
    echo "  - Load required modules: source env/modules.txt"
    echo "  - Install missing software (contact cluster support)"
    echo "  - Check you're in the correct directory"
    exit 1
fi
