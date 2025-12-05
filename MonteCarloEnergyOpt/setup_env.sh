#!/bin/bash
# Setup script for Monte Carlo Energy Optimization Python environment
# Creates a virtual environment and installs all dependencies

set -e  # Exit on error

VENV_DIR="venv"
PYTHON_CMD="python3"

echo "========================================="
echo "Monte Carlo Energy Opt - Environment Setup"
echo "========================================="

# Check Python version
echo "Checking Python version..."
if ! command -v $PYTHON_CMD &> /dev/null; then
    echo "ERROR: Python 3 not found. Please install Python 3.8 or higher."
    exit 1
fi

PYTHON_VERSION=$($PYTHON_CMD --version 2>&1 | awk '{print $2}')
echo "Found Python $PYTHON_VERSION"

# Check if python3-venv is available (needed on some Linux distros)
if ! $PYTHON_CMD -m venv --help &> /dev/null; then
    echo "ERROR: python3-venv not found."
    echo "On Ubuntu/Debian, install with: sudo apt-get install python3-venv"
    echo "On RedHat/CentOS, install with: sudo yum install python3-venv"
    exit 1
fi

# Create virtual environment
if [ -d "$VENV_DIR" ]; then
    echo "Virtual environment already exists at $VENV_DIR"
    read -p "Do you want to recreate it? (y/N): " -n 1 -r
    echo
    if [[ $REPLY =~ ^[Yy]$ ]]; then
        echo "Removing existing environment..."
        rm -rf "$VENV_DIR"
    else
        echo "Using existing environment."
    fi
fi

if [ ! -d "$VENV_DIR" ]; then
    echo "Creating virtual environment in $VENV_DIR..."
    $PYTHON_CMD -m venv "$VENV_DIR"
fi

# Activate virtual environment
echo "Activating virtual environment..."
source "$VENV_DIR/bin/activate"

# Upgrade pip
echo "Upgrading pip..."
pip install --upgrade pip setuptools wheel

# Install dependencies
echo "Installing dependencies from requirements.txt..."
pip install -r requirements.txt

# Verify installation
echo ""
echo "========================================="
echo "Verifying installation..."
echo "========================================="
python -c "
import sys
print(f'Python version: {sys.version}')
import numpy as np
print(f'NumPy version: {np.__version__}')
import pandas as pd
print(f'Pandas version: {pd.__version__}')
import matplotlib
print(f'Matplotlib version: {matplotlib.__version__}')
print('✓ All core packages installed successfully!')
"

echo ""
echo "========================================="
echo "Setup Complete!"
echo "========================================="
echo ""
echo "To activate the environment in the future, run:"
echo "  source venv/bin/activate"
echo ""
echo "To deactivate when done:"
echo "  deactivate"
echo ""
echo "To run analysis:"
echo "  python results/analyze_scaling.py results/csv/*.csv"
echo ""
