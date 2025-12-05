#pragma once

#include "molecule.hpp"
#include "neighbor_list.hpp"

#include <unordered_set>

struct EnergyConfig {
  bool enable_lj = false;
  bool use_neighbor_list = false;
  double lj_sigma = 1.0;
  double lj_epsilon = 0.1;
  double lj_cutoff = 2.5;
};

double bond_energy(const Molecule& mol);
double nonbond_energy(const Molecule& mol, const EnergyConfig& cfg,
                      const NeighborList* nl, const std::unordered_set<long long>& bonded_pairs);
double total_energy(const Molecule& mol, const EnergyConfig& cfg,
                    NeighborList* nl, const std::unordered_set<long long>& bonded_pairs);
