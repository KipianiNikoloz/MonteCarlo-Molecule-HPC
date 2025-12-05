#!/usr/bin/env python3
"""
Parse per-rank CSV logs and generate strong/weak scaling plots.
"""
import argparse
import pathlib

import matplotlib

matplotlib.use("Agg")
import matplotlib.pyplot as plt
import pandas as pd


def load_data(paths):
  frames = [pd.read_csv(p) for p in paths]
  return pd.concat(frames, ignore_index=True)


def strong_scaling(df):
  grouped = df.groupby("mpi_ranks")["runtime_seconds"].max().sort_index()
  base_ranks = grouped.index.min()
  base_time = grouped.loc[base_ranks]
  speedup = base_time / grouped
  efficiency = speedup / grouped.index
  return grouped, speedup, efficiency


def weak_scaling(df):
  grouped = df.groupby("mpi_ranks")["runtime_seconds"].max().sort_index()
  base_time = grouped.iloc[0]
  efficiency = base_time / grouped
  return grouped, efficiency


def plot_strong(times, speedup, efficiency, outdir):
  ranks = list(times.index)
  outdir.mkdir(parents=True, exist_ok=True)

  plt.figure()
  plt.plot(ranks, times.values, marker="o")
  plt.xlabel("MPI ranks")
  plt.ylabel("Wall time (s, max over ranks)")
  plt.title("Strong scaling wall time")
  plt.grid(True)
  plt.savefig(outdir / "strong_scaling_time.png", dpi=180, bbox_inches="tight")

  plt.figure()
  plt.plot(ranks, efficiency.values, marker="o")
  plt.xlabel("MPI ranks")
  plt.ylabel("Parallel efficiency")
  plt.ylim(0, 1.1)
  plt.title("Strong scaling efficiency")
  plt.grid(True)
  plt.savefig(outdir / "strong_scaling_efficiency.png", dpi=180, bbox_inches="tight")


def plot_weak(times, efficiency, outdir):
  ranks = list(times.index)
  plt.figure()
  plt.plot(ranks, times.values, marker="o")
  plt.xlabel("MPI ranks")
  plt.ylabel("Wall time (s, max over ranks)")
  plt.title("Weak scaling wall time")
  plt.grid(True)
  plt.savefig(outdir / "weak_scaling_time.png", dpi=180, bbox_inches="tight")

  plt.figure()
  plt.plot(ranks, efficiency.values, marker="o")
  plt.xlabel("MPI ranks")
  plt.ylabel("Parallel efficiency (weak)")
  plt.ylim(0, 1.1)
  plt.title("Weak scaling efficiency")
  plt.grid(True)
  plt.savefig(outdir / "weak_scaling_efficiency.png", dpi=180, bbox_inches="tight")


def main():
  parser = argparse.ArgumentParser(description="Analyze scaling CSV logs.")
  parser.add_argument(
      "--input",
      nargs="+",
      default=["results/csv/scaling_example.csv"],
      help="CSV files to parse (per-rank logs).",
  )
  parser.add_argument("--output-dir", default="results/plots", help="Where to write plots.")
  args = parser.parse_args()

  df = load_data(args.input)
  outdir = pathlib.Path(args.output_dir)

  times_s, speedup, eff_s = strong_scaling(df)
  plot_strong(times_s, speedup, eff_s, outdir)

  times_w, eff_w = weak_scaling(df)
  plot_weak(times_w, eff_w, outdir)

  summary = pd.DataFrame(
      {
          "mpi_ranks": times_s.index,
          "time_strong_s": times_s.values,
          "speedup": speedup.values,
          "efficiency_strong": eff_s.values,
          "time_weak_s": times_w.values,
          "efficiency_weak": eff_w.values,
      }
  )
  summary.to_csv(outdir / "scaling_summary.csv", index=False)
  print("Plots written to", outdir)


if __name__ == "__main__":
  main()
