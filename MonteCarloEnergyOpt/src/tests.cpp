#include "annealer.hpp"
#include "energy.hpp"
#include "molecule.hpp"
#include "neighbor_list.hpp"
#include "options.hpp"

#include <cmath>
#include <iostream>
#include <random>

bool test_bond_energy() {
  Molecule mol = make_molecule(2, "chain", 1);
  EnergyConfig cfg;
  NeighborList nl;
  auto bonded = bonded_lookup(mol);
  double e0 = total_energy(mol, cfg, nullptr, bonded);
  mol.positions[1][0] += 0.5;
  double e1 = total_energy(mol, cfg, nullptr, bonded);
  return (std::abs(e0) < 1e-9) && (e1 > e0);
}

bool test_lj_energy() {
  Molecule mol;
  mol.positions.push_back({0.0, 0.0, 0.0});
  mol.positions.push_back({1.12246, 0.0, 0.0});  // near LJ minimum for sigma=1
  mol.bonds = {};
  EnergyConfig cfg;
  cfg.enable_lj = true;
  cfg.use_neighbor_list = false;
  cfg.lj_sigma = 1.0;
  cfg.lj_epsilon = 0.1;
  cfg.lj_cutoff = 2.5;
  NeighborList nl;
  auto bonded = bonded_lookup(mol);
  double e = total_energy(mol, cfg, nullptr, bonded);
  return e < 0.0;  // Attractive well
}

bool test_mc_runs() {
  Options opts;
  opts.num_atoms = 4;
  opts.steps = 50;
  opts.trajectories_per_rank = 1;
  opts.step_size = 0.2;
  opts.alpha = 0.99;
  opts.T0 = 1.0;
  Molecule mol = make_molecule(opts.num_atoms, "chain", 7);
  MonteCarloAnnealer annealer(opts, mol);
  auto res = annealer.run(0, 1234, 0);
  return res.steps == opts.steps && res.acceptance_rate > 0.0 && res.final_energy != 0.0;
}

int main() {
  bool ok = true;
  if (!test_bond_energy()) {
    std::cerr << "Bond energy test failed\n";
    ok = false;
  }
  if (!test_lj_energy()) {
    std::cerr << "LJ energy test failed\n";
    ok = false;
  }
  if (!test_mc_runs()) {
    std::cerr << "MC run test failed\n";
    ok = false;
  }
  if (ok) {
    std::cout << "All tests passed\n";
    return 0;
  }
  return 1;
}
