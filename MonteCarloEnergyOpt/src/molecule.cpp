#include "molecule.hpp"

#include <algorithm>
#include <fstream>
#include <iostream>
#include <sstream>
#include <stdexcept>

namespace {
Molecule make_chain(int num_atoms) {
  Molecule mol;
  mol.positions.resize(num_atoms);
  mol.bonds.reserve(num_atoms - 1);
  for (int i = 0; i < num_atoms; ++i) {
    mol.positions[i] = {static_cast<double>(i), 0.0, 0.0};
    if (i + 1 < num_atoms) {
      mol.bonds.push_back({i, i + 1, 1.0, 1.0});
    }
  }
  return mol;
}

Molecule make_ring(int num_atoms) {
  Molecule mol = make_chain(num_atoms);
  mol.bonds.push_back({num_atoms - 1, 0, 1.0, 1.0});
  return mol;
}

Molecule make_random(int num_atoms, unsigned long seed) {
  Molecule mol;
  mol.positions.resize(num_atoms);
  std::mt19937 rng(seed);
  std::uniform_real_distribution<double> dist_pos(-1.0, 1.0);
  for (int i = 0; i < num_atoms; ++i) {
    mol.positions[i] = {dist_pos(rng), dist_pos(rng), dist_pos(rng)};
  }
  // Connect each atom to its neighbor for stability.
  for (int i = 0; i + 1 < num_atoms; ++i) {
    mol.bonds.push_back({i, i + 1, 1.0, 1.0});
  }
  // Add a few extra random bonds for rigidity.
  std::uniform_int_distribution<int> pick(0, num_atoms - 1);
  int extra = std::max(1, num_atoms / 2);
  while (extra--) {
    int a = pick(rng);
    int b = pick(rng);
    if (a == b) continue;
    if (a > b) std::swap(a, b);
    bool exists = false;
    for (const auto& bond : mol.bonds) {
      if ((bond.i == a && bond.j == b) || (bond.i == b && bond.j == a)) {
        exists = true;
        break;
      }
    }
    if (!exists) {
      mol.bonds.push_back({a, b, 1.4, 0.8});
    }
  }
  return mol;
}
}  // namespace

Molecule make_molecule(int num_atoms, const std::string& type, unsigned long seed) {
  if (type == "chain") return make_chain(num_atoms);
  if (type == "ring") return make_ring(num_atoms);
  if (type == "random") return make_random(num_atoms, seed);
  throw std::runtime_error("Unsupported molecule type: " + type);
}

Molecule make_molecule_from_file(int num_atoms, const std::string& bonds_file) {
  std::ifstream in(bonds_file);
  if (!in) {
    throw std::runtime_error("Failed to open bonds file: " + bonds_file);
  }
  Molecule mol;
  mol.positions.resize(num_atoms);
  for (int i = 0; i < num_atoms; ++i) {
    mol.positions[i] = {static_cast<double>(i), 0.0, 0.0};
  }

  std::string line;
  int i, j;
  double r0, k;
  while (std::getline(in, line)) {
    // Skip empty lines and comments
    if (line.empty() || line[0] == '#') continue;
    
    std::istringstream iss(line);
    if (iss >> i >> j >> r0 >> k) {
      if (i < 0 || j < 0 || i >= num_atoms || j >= num_atoms) {
        throw std::runtime_error("Bond index out of range in " + bonds_file);
      }
      mol.bonds.push_back({i, j, r0, k});
    }
  }
  if (mol.bonds.empty()) {
    throw std::runtime_error("No bonds parsed from " + bonds_file);
  }
  return mol;
}

void jitter_positions(Molecule& mol, std::mt19937& rng, double amplitude) {
  if (amplitude <= 0.0) return;
  std::uniform_real_distribution<double> dist(-amplitude, amplitude);
  for (auto& p : mol.positions) {
    p[0] += dist(rng);
    p[1] += dist(rng);
    p[2] += dist(rng);
  }
}
