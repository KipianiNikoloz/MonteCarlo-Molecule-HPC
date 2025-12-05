# Slurm Configuration Template

Copy this information to update your Slurm scripts before submitting jobs on the cluster.

## Required Information

Before submitting jobs, you need to find out:

### 1. Your Account/Project Name
```bash
# Check your account with:
sacctmgr show user $USER
# or
sshare -U
```
**Your account:** `_________________`

### 2. Available Partitions/Queues
```bash
# List partitions:
sinfo
# or
scontrol show partition
```
**Your partition:** `_________________`

### 3. Partition Limits
```bash
# Check limits for your partition:
scontrol show partition <partition-name>
```
- Max time: `_________________`
- Max nodes: `_________________`
- Max tasks per node: `_________________`

---

## Quick Update Commands

Once you know your account and partition, update all Slurm scripts:

### Update Strong Scaling Script
```bash
sed -i.bak 's/#SBATCH --account=ACCOUNT/#SBATCH --account=YOUR_ACCOUNT/' slurm/submit_strong.sbatch
sed -i.bak 's/#SBATCH --partition=PARTITION/#SBATCH --partition=YOUR_PARTITION/' slurm/submit_strong.sbatch
```

### Update Weak Scaling Script
```bash
sed -i.bak 's/#SBATCH --account=ACCOUNT/#SBATCH --account=YOUR_ACCOUNT/' slurm/submit_weak.sbatch
sed -i.bak 's/#SBATCH --partition=PARTITION/#SBATCH --partition=YOUR_PARTITION/' slurm/submit_weak.sbatch
```

### Update Profiling Script
```bash
sed -i.bak 's/#SBATCH --account=ACCOUNT/#SBATCH --account=YOUR_ACCOUNT/' slurm/profile_cpu.sbatch
sed -i.bak 's/#SBATCH --partition=PARTITION/#SBATCH --partition=YOUR_PARTITION/' slurm/profile_cpu.sbatch
```

**Replace `YOUR_ACCOUNT` and `YOUR_PARTITION` with your actual values!**

---

## Manual Update (Alternative)

Edit each file manually:

```bash
nano slurm/submit_strong.sbatch
nano slurm/submit_weak.sbatch
nano slurm/profile_cpu.sbatch
```

Change these lines in each file:
```bash
#SBATCH --account=ACCOUNT      → #SBATCH --account=cs558
#SBATCH --partition=PARTITION  → #SBATCH --partition=compute
```

---

## Verify Updates

Check that placeholders are replaced:
```bash
grep -n "ACCOUNT\|PARTITION" slurm/*.sbatch
```

If this returns any results, you still have placeholders to replace!

---

## Common Cluster Accounts/Partitions

### Example Configurations

**TACC (Stampede3):**
```bash
#SBATCH --account=TG-PHY123456
#SBATCH --partition=normal
```

**NERSC (Perlmutter):**
```bash
#SBATCH --account=m1234
#SBATCH --constraint=cpu
#SBATCH --qos=regular
```

**Generic University Cluster:**
```bash
#SBATCH --account=professor_lab
#SBATCH --partition=general
```

---

## Testing Your Configuration

After updating, verify with:
```bash
# Check if script is valid
sbatch --test-only slurm/submit_strong.sbatch

# Or do a dry run
sbatch --test-only slurm/submit_strong.sbatch
```

---

## Common Time Limits

Adjust `#SBATCH --time=` based on your needs:

| Problem Size | Estimated Time | Recommended Limit |
|-------------|----------------|-------------------|
| Testing (atoms=24, steps=1000) | ~1 min | 00:15:00 |
| Small (atoms=50, steps=10000) | ~5 min | 00:30:00 |
| Medium (atoms=128, steps=50000) | ~30 min | 01:00:00 |
| Large (atoms=256, steps=100000) | ~2 hours | 03:00:00 |

Add buffer time (2x) to be safe!

---

## Example: Complete Setup

Here's a complete example for a typical university cluster:

```bash
# 1. Find your info
sacctmgr show user $USER
# Output shows: Account: cs558_lab

sinfo
# Output shows available partition: compute

# 2. Update scripts (replace with YOUR values)
cd ~/MonteCarlo-Molecule-HPC/MonteCarloEnergyOpt

# For macOS/BSD sed:
sed -i '' 's/--account=ACCOUNT/--account=cs558_lab/' slurm/*.sbatch
sed -i '' 's/--partition=PARTITION/--partition=compute/' slurm/*.sbatch

# For Linux sed:
sed -i 's/--account=ACCOUNT/--account=cs558_lab/' slurm/*.sbatch
sed -i 's/--partition=PARTITION/--partition=compute/' slurm/*.sbatch

# 3. Verify
grep "account\|partition" slurm/*.sbatch

# 4. Submit
sbatch slurm/submit_strong.sbatch
```

---

Save this information for future reference!
