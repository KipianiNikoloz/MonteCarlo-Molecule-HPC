# Python Environment Setup

This project uses Python for data analysis and visualization. Follow these steps to set up a reproducible environment.

## Quick Start

### Option 1: Virtual Environment (Recommended for local development)

```bash
# Run the setup script
chmod +x setup_env.sh
./setup_env.sh

# Activate the environment
source venv/bin/activate

# Run analysis
python results/analyze_scaling.py results/csv/*.csv

# When done
deactivate
```

### Option 2: Manual Setup

```bash
# Create virtual environment
python3 -m venv venv

# Activate it
source venv/bin/activate  # On Linux/macOS
# OR
venv\Scripts\activate     # On Windows

# Install dependencies
pip install --upgrade pip
pip install -r requirements.txt

# Verify installation
python -c "import numpy, pandas, matplotlib; print('✓ All packages installed')"
```

### Option 3: Conda Environment (For HPC clusters)

```bash
# Create conda environment
conda env create -f env/environment.yml

# Activate it
conda activate montecarloenergyopt

# Run analysis
python results/analyze_scaling.py results/csv/*.csv
```

## Dependencies

The project requires:
- **Python**: 3.8 or higher
- **NumPy**: For numerical operations
- **Pandas**: For CSV parsing and data manipulation
- **Matplotlib**: For generating scaling plots

See `requirements.txt` for specific version constraints.

## Verifying Your Setup

After installation, test that everything works:

```bash
# Activate your environment first
source venv/bin/activate  # or conda activate montecarloenergyopt

# Test Python imports
python -c "import numpy, pandas, matplotlib; print('✓ Success!')"

# Run a quick analysis on sample data
python results/analyze_scaling.py results/csv/scaling_example.csv
```

## Troubleshooting

### ImportError: No module named 'numpy'
Make sure you activated the virtual environment:
```bash
source venv/bin/activate
```

### Python 3 not found
Install Python 3.8 or higher:
- **macOS**: `brew install python3`
- **Ubuntu/Debian**: `sudo apt-get install python3 python3-venv python3-pip`
- **RedHat/CentOS**: `sudo yum install python3 python3-pip`

### Permission denied when running setup_env.sh
Make the script executable:
```bash
chmod +x setup_env.sh
```

## For Your Teammates

Share these steps with your team:

1. Clone the repository
2. Run `./setup_env.sh` (or follow manual setup)
3. Activate the environment: `source venv/bin/activate`
4. You're ready to go!

**Note**: The `venv/` directory is gitignored, so each person needs to create their own environment.

## Updating Dependencies

If you add new Python packages:

1. Install them: `pip install package_name`
2. Update requirements: `pip freeze > requirements.txt`
3. Commit the updated `requirements.txt`
4. Teammates run: `pip install -r requirements.txt`
