#include <mpi.h>

#include <chrono>
#include <cmath>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <vector>

#include "annealer.hpp"
#include "energy.hpp"
#include "molecule.hpp"
#include "neighbor_list.hpp"
#include "options.hpp"

namespace fs = std::filesystem;

bool quick_checks() {
  Molecule mol = make_molecule(2, "chain", 1);
  EnergyConfig cfg;
  cfg.enable_lj = false;
  NeighborList nl;
  auto bonded = bonded_lookup(mol);
  double e0 = total_energy(mol, cfg, nullptr, bonded);
  mol.positions[1][0] += 0.5;
  double e1 = total_energy(mol, cfg, nullptr, bonded);
  mol.positions[1][1] += 0.25;
  double e2 = total_energy(mol, cfg, nullptr, bonded);
  return (e0 < 1e-9) && (e1 > e0) && (e2 > e1);
}

fs::path make_rank_path(const std::string& output_path, int rank) {
  fs::path p(output_path);
  if (p.extension() != ".csv") {
    p = p / "run.csv";
  }
  fs::path dir = p.parent_path();
  if (dir.empty()) dir = ".";
  fs::create_directories(dir);
  std::ostringstream name;
  name << p.stem().string() << "_rank" << rank << p.extension().string();
  return dir / name.str();
}

void write_csv(const std::vector<TrajectoryResult>& results, const Options& opts, int rank, int world_size) {
  fs::path path = make_rank_path(opts.output_path, rank);
  std::ofstream out(path);
  if (!out) {
    std::cerr << "Rank " << rank << " failed to open " << path << " for writing\n";
    return;
  }
  out << "mpi_ranks,rank,traj_id,seed,N_atoms,N_bonds,steps,T0,alpha,step_size,enable_lj,use_neighbor_list,"
         "final_energy,best_energy,acceptance_rate,runtime_seconds\n";
  out << std::fixed << std::setprecision(6);
  for (const auto& r : results) {
    out << world_size << ',' << r.rank << ',' << r.traj_id << ',' << r.seed << ',' << r.num_atoms << ','
        << r.num_bonds << ',' << r.steps << ',' << opts.T0 << ',' << opts.alpha
        << ',' << opts.step_size << ',' << (opts.enable_lj ? 1 : 0) << ',' << (opts.use_neighbor_list ? 1 : 0)
        << ',' << r.final_energy << ',' << r.best_energy << ',' << r.acceptance_rate << ',' << r.runtime_seconds
        << '\n';
  }
}

int main(int argc, char** argv) {
  MPI_Init(&argc, &argv);
  int rank = 0, size = 1;
  MPI_Comm_rank(MPI_COMM_WORLD, &rank);
  MPI_Comm_size(MPI_COMM_WORLD, &size);

  Options opts;
  try {
    opts = parse_args(argc, argv);
  } catch (const std::exception& e) {
    if (rank == 0) {
      std::cerr << "Argument error: " << e.what() << "\n";
      print_help();
    }
    MPI_Abort(MPI_COMM_WORLD, 1);
  }

  if (opts.T_end > 0.0) {
    opts.alpha = std::pow(opts.T_end / opts.T0, 1.0 / static_cast<double>(opts.steps));
  }

  if (opts.test_mode) {
    bool ok = quick_checks();
    if (rank == 0) {
      std::cout << (ok ? "[OK] quick checks passed\n" : "[FAIL] quick checks failed\n");
    }
    MPI_Finalize();
    return ok ? 0 : 1;
  }

  Molecule base = opts.bonds_file.empty() ? make_molecule(opts.num_atoms, opts.molecule_type, opts.base_seed + rank)
                                          : make_molecule_from_file(opts.num_atoms, opts.bonds_file);
  MonteCarloAnnealer annealer(opts, base);

  std::vector<TrajectoryResult> results;
  results.reserve(opts.trajectories_per_rank);
  for (int t = 0; t < opts.trajectories_per_rank; ++t) {
    unsigned long seed = opts.base_seed + static_cast<unsigned long>(rank * 7919 + t * 104729);
    auto res = annealer.run(t, seed, rank);
    results.push_back(res);
    if (opts.verbose && rank == 0) {
      std::cout << "Rank " << rank << " traj " << t << " final E=" << res.final_energy
                << " best E=" << res.best_energy << " accept=" << res.acceptance_rate << "\n";
    }
  }

  double local_best = results.empty() ? 0.0 : results.front().best_energy;
  for (const auto& r : results) {
    if (r.best_energy < local_best) local_best = r.best_energy;
  }
  double global_best = 0.0;
  MPI_Reduce(&local_best, &global_best, 1, MPI_DOUBLE, MPI_MIN, 0, MPI_COMM_WORLD);

  write_csv(results, opts, rank, size);

  if (rank == 0) {
    std::cout << "Ensemble complete across " << size << " ranks. Global best energy = " << global_best << "\n";
    std::cout << "Per-rank CSV written under: " << opts.output_path << "\n";
  }

  MPI_Finalize();
  return 0;
}
