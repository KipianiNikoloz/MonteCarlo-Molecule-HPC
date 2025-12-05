#include "energy.hpp"

#include <cmath>

#ifdef _OPENMP
#include <omp.h>
#endif

double bond_energy(const Molecule& mol) {
  double e = 0.0;
  const auto& bonds = mol.bonds;
#pragma omp parallel for reduction(+ : e)
  for (size_t idx = 0; idx < bonds.size(); ++idx) {
    const auto& b = bonds[idx];
    const auto& a = mol.positions[b.i];
    const auto& c = mol.positions[b.j];
    double dx = a[0] - c[0];
    double dy = a[1] - c[1];
    double dz = a[2] - c[2];
    double dist = std::sqrt(dx * dx + dy * dy + dz * dz);
    double diff = dist - b.r0;
    e += b.k * diff * diff;
  }
  return e;
}

double nonbond_energy(const Molecule& mol, const EnergyConfig& cfg,
                      const NeighborList* nl, const std::unordered_set<long long>& bonded_pairs) {
  if (!cfg.enable_lj) return 0.0;
  const double cutoff2 = cfg.lj_cutoff * cfg.lj_cutoff;
  const double sigma2 = cfg.lj_sigma * cfg.lj_sigma;
  const auto compute_pair = [&](int i, int j) {
    const auto& a = mol.positions[i];
    const auto& b = mol.positions[j];
    double dx = a[0] - b[0];
    double dy = a[1] - b[1];
    double dz = a[2] - b[2];
    double dist2 = dx * dx + dy * dy + dz * dz;
    if (dist2 > cutoff2 || dist2 <= 1e-12) return 0.0;
    double inv_r2 = 1.0 / dist2;
    double sr2 = sigma2 * inv_r2;
    double sr6 = sr2 * sr2 * sr2;
    double sr12 = sr6 * sr6;
    return 4.0 * cfg.lj_epsilon * (sr12 - sr6);
  };

  double e = 0.0;
  if (cfg.use_neighbor_list && nl) {
    const auto& pairs = nl->pairs;
#pragma omp parallel for reduction(+ : e)
    for (size_t idx = 0; idx < pairs.size(); ++idx) {
      e += compute_pair(pairs[idx].first, pairs[idx].second);
    }
  } else {
    const int n = static_cast<int>(mol.positions.size());
#pragma omp parallel for reduction(+ : e)
    for (int i = 0; i < n; ++i) {
      for (int j = i + 1; j < n; ++j) {
        if (bonded_pairs.count(make_pair_key(i, j))) continue;
        e += compute_pair(i, j);
      }
    }
  }
  return e;
}

double total_energy(const Molecule& mol, const EnergyConfig& cfg,
                    NeighborList* nl, const std::unordered_set<long long>& bonded_pairs) {
  if (cfg.use_neighbor_list && cfg.enable_lj && nl) {
    if (nl->pairs.empty()) {
      nl->build(mol, bonded_pairs);
    }
  }
  double e_bond = bond_energy(mol);
  double e_nb = nonbond_energy(mol, cfg, nl, bonded_pairs);
  return e_bond + e_nb;
}
