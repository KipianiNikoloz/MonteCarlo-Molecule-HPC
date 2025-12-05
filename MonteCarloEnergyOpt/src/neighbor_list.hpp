#pragma once

#include "molecule.hpp"

#include <unordered_set>
#include <utility>
#include <vector>

inline long long make_pair_key(int a, int b) {
  if (a > b) std::swap(a, b);
  return (static_cast<long long>(a) << 32) | static_cast<unsigned int>(b);
}

struct NeighborList {
  double cutoff = 0.0;
  double skin = 0.0;
  std::vector<std::pair<int, int>> pairs;
  std::vector<Vec3> reference_positions;

  NeighborList() = default;
  NeighborList(double cutoff_in, double skin_in) : cutoff(cutoff_in), skin(skin_in) {}

  void build(const Molecule& mol, const std::unordered_set<long long>& bonded_pairs);
  bool needs_rebuild(const std::vector<Vec3>& positions) const;
};

std::unordered_set<long long> bonded_lookup(const Molecule& mol);
