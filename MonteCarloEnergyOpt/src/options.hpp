#pragma once

#include <string>
#include <vector>

struct Options {
  int num_atoms = 8;
  std::string molecule_type = "chain";  // chain | ring | random
  std::string bonds_file;
  int steps = 1000;
  int trajectories_per_rank = 1;
  double T0 = 1.0;
  double alpha = 0.995;
  double T_end = -1.0;  // optional override; if >0 overrides alpha
  double step_size = 0.1;
  unsigned long base_seed = 42;

  // Lennard-Jones (optional) and neighbor list
  bool enable_lj = false;
  bool use_neighbor_list = false;
  double lj_sigma = 1.0;
  double lj_epsilon = 0.1;
  double lj_cutoff = 2.5;
  double neighbor_skin = 0.3;

  int neighbor_rebuild_stride = 25;

  std::string output_path = "results/run.csv";
  bool verbose = false;
  bool test_mode = false;
};

Options parse_args(int argc, char** argv);
void print_help();
