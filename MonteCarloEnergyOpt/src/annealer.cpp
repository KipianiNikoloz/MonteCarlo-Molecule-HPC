#include "annealer.hpp"

#include <algorithm>
#include <chrono>
#include <cmath>
#include <random>

MonteCarloAnnealer::MonteCarloAnnealer(const Options& opts, const Molecule& template_mol)
    : opts_(opts), template_(template_mol) {
  energy_cfg_.enable_lj = opts.enable_lj;
  energy_cfg_.use_neighbor_list = opts.use_neighbor_list;
  energy_cfg_.lj_sigma = opts.lj_sigma;
  energy_cfg_.lj_epsilon = opts.lj_epsilon;
  energy_cfg_.lj_cutoff = opts.lj_cutoff;
}

TrajectoryResult MonteCarloAnnealer::run(int traj_id, unsigned long seed, int rank) const {
  Molecule mol = template_;
  std::mt19937 rng(seed);
  jitter_positions(mol, rng, 0.05);

  NeighborList nl(energy_cfg_.lj_cutoff, opts_.neighbor_skin);
  auto bonded = bonded_lookup(mol);
  if (energy_cfg_.enable_lj && energy_cfg_.use_neighbor_list) {
    nl.build(mol, bonded);
  }

  double energy = total_energy(mol, energy_cfg_,
                               energy_cfg_.enable_lj && energy_cfg_.use_neighbor_list ? &nl : nullptr,
                               bonded);
  double best_energy = energy;
  auto best_positions = mol.positions;

  std::uniform_int_distribution<int> pick_atom(0, static_cast<int>(mol.positions.size()) - 1);
  std::uniform_real_distribution<double> disp(-opts_.step_size, opts_.step_size);
  std::uniform_real_distribution<double> unit01(0.0, 1.0);

  int accepted = 0;
  auto start = std::chrono::steady_clock::now();
  for (int step = 0; step < opts_.steps; ++step) {
    int idx = pick_atom(rng);
    Vec3 old_pos = mol.positions[idx];
    mol.positions[idx][0] += disp(rng);
    mol.positions[idx][1] += disp(rng);
    mol.positions[idx][2] += disp(rng);

    if (energy_cfg_.enable_lj && energy_cfg_.use_neighbor_list) {
      if (nl.needs_rebuild(mol.positions) ||
          (opts_.neighbor_rebuild_stride > 0 && (step % opts_.neighbor_rebuild_stride == 0))) {
        nl.build(mol, bonded);
      }
    }

    double new_energy = total_energy(mol, energy_cfg_,
                                     energy_cfg_.enable_lj && energy_cfg_.use_neighbor_list ? &nl : nullptr,
                                     bonded);
    double dE = new_energy - energy;
    double T = opts_.T0 * std::pow(opts_.alpha, step);
    double accept_prob = (dE <= 0.0) ? 1.0 : std::exp(-dE / std::max(1e-12, T));

    if (unit01(rng) < accept_prob) {
      energy = new_energy;
      ++accepted;
      if (energy < best_energy) {
        best_energy = energy;
        best_positions = mol.positions;
      }
    } else {
      mol.positions[idx] = old_pos;
    }
  }
  auto end = std::chrono::steady_clock::now();
  double runtime = std::chrono::duration<double>(end - start).count();

  TrajectoryResult res;
  res.rank = rank;
  res.traj_id = traj_id;
  res.seed = seed;
  res.steps = opts_.steps;
  res.num_atoms = static_cast<int>(mol.positions.size());
  res.num_bonds = static_cast<int>(mol.bonds.size());
  res.final_energy = energy;
  res.best_energy = best_energy;
  res.acceptance_rate = static_cast<double>(accepted) / static_cast<double>(opts_.steps);
  res.runtime_seconds = runtime;
  res.best_positions = best_positions;
  return res;
}
