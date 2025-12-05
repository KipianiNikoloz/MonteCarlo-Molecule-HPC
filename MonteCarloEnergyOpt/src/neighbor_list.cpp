#include "neighbor_list.hpp"

#include <cmath>

std::unordered_set<long long> bonded_lookup(const Molecule& mol) {
  std::unordered_set<long long> set;
  set.reserve(mol.bonds.size() * 2);
  for (const auto& b : mol.bonds) {
    set.insert(make_pair_key(b.i, b.j));
  }
  return set;
}

void NeighborList::build(const Molecule& mol, const std::unordered_set<long long>& bonded_pairs) {
  pairs.clear();
  reference_positions = mol.positions;
  const double cutoff2 = (cutoff + skin) * (cutoff + skin);
  const int n = static_cast<int>(mol.positions.size());
  pairs.reserve(n * 6);  // heuristic
  for (int i = 0; i < n; ++i) {
    for (int j = i + 1; j < n; ++j) {
      if (bonded_pairs.count(make_pair_key(i, j))) continue;
      double dx = mol.positions[i][0] - mol.positions[j][0];
      double dy = mol.positions[i][1] - mol.positions[j][1];
      double dz = mol.positions[i][2] - mol.positions[j][2];
      double dist2 = dx * dx + dy * dy + dz * dz;
      if (dist2 <= cutoff2) {
        pairs.emplace_back(i, j);
      }
    }
  }
}

bool NeighborList::needs_rebuild(const std::vector<Vec3>& positions) const {
  if (reference_positions.empty()) return true;
  const double threshold2 = (0.5 * skin) * (0.5 * skin);
  double max_disp2 = 0.0;
  for (size_t i = 0; i < positions.size(); ++i) {
    double dx = positions[i][0] - reference_positions[i][0];
    double dy = positions[i][1] - reference_positions[i][1];
    double dz = positions[i][2] - reference_positions[i][2];
    double d2 = dx * dx + dy * dy + dz * dz;
    if (d2 > max_disp2) max_disp2 = d2;
    if (max_disp2 > threshold2) return true;
  }
  return false;
}
