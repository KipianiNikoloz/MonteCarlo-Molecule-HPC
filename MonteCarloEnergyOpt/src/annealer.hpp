#pragma once

#include "energy.hpp"
#include "molecule.hpp"
#include "neighbor_list.hpp"
#include "options.hpp"

#include <vector>

struct TrajectoryResult {
  int rank = 0;
  int traj_id = 0;
  unsigned long seed = 0;
  int steps = 0;
  int num_atoms = 0;
  int num_bonds = 0;
  double final_energy = 0.0;
  double best_energy = 0.0;
  double acceptance_rate = 0.0;
  double runtime_seconds = 0.0;
  std::vector<Vec3> best_positions;
};

class MonteCarloAnnealer {
 public:
  MonteCarloAnnealer(const Options& opts, const Molecule& template_mol);
  TrajectoryResult run(int traj_id, unsigned long seed, int rank) const;

 private:
  Options opts_;
  Molecule template_;
  EnergyConfig energy_cfg_;
};
