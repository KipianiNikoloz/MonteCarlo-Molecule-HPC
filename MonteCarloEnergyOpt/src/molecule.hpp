#pragma once

#include <array>
#include <random>
#include <string>
#include <utility>
#include <vector>

struct Bond {
  int i;
  int j;
  double r0;
  double k;
};

using Vec3 = std::array<double, 3>;

struct Molecule {
  std::vector<Vec3> positions;
  std::vector<Bond> bonds;
};

Molecule make_molecule(int num_atoms, const std::string& type, unsigned long seed);
Molecule make_molecule_from_file(int num_atoms, const std::string& bonds_file);
void jitter_positions(Molecule& mol, std::mt19937& rng, double amplitude);
