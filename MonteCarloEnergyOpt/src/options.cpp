#include "options.hpp"

#include <cstdlib>
#include <iostream>
#include <stdexcept>
#include <string>

namespace {
std::string require_value(int& idx, int argc, char** argv, const std::string& name) {
  if (idx + 1 >= argc) {
    throw std::runtime_error("Missing value for option " + name);
  }
  return argv[++idx];
}
}  // namespace

Options parse_args(int argc, char** argv) {
  Options opts;
  for (int i = 1; i < argc; ++i) {
    std::string arg = argv[i];
    if (arg == "--atoms") {
      opts.num_atoms = std::stoi(require_value(i, argc, argv, arg));
    } else if (arg == "--molecule-type") {
      opts.molecule_type = require_value(i, argc, argv, arg);
    } else if (arg == "--bonds-file") {
      opts.bonds_file = require_value(i, argc, argv, arg);
    } else if (arg == "--steps") {
      opts.steps = std::stoi(require_value(i, argc, argv, arg));
    } else if (arg == "--trajectories" || arg == "--trajectories-per-rank") {
      opts.trajectories_per_rank = std::stoi(require_value(i, argc, argv, arg));
    } else if (arg == "--T0") {
      opts.T0 = std::stod(require_value(i, argc, argv, arg));
    } else if (arg == "--alpha") {
      opts.alpha = std::stod(require_value(i, argc, argv, arg));
    } else if (arg == "--T_end" || arg == "--T-end") {
      opts.T_end = std::stod(require_value(i, argc, argv, arg));
    } else if (arg == "--step-size") {
      opts.step_size = std::stod(require_value(i, argc, argv, arg));
    } else if (arg == "--seed" || arg == "--base-seed") {
      opts.base_seed = static_cast<unsigned long>(std::stoul(require_value(i, argc, argv, arg)));
    } else if (arg == "--neighbor-list") {
      std::string v = require_value(i, argc, argv, arg);
      opts.use_neighbor_list = (v == "on" || v == "true" || v == "1" || v == "yes");
    } else if (arg == "--enable-lj" || arg == "--lj") {
      opts.enable_lj = true;
    } else if (arg == "--lj-sigma") {
      opts.lj_sigma = std::stod(require_value(i, argc, argv, arg));
    } else if (arg == "--lj-epsilon") {
      opts.lj_epsilon = std::stod(require_value(i, argc, argv, arg));
    } else if (arg == "--lj-cutoff") {
      opts.lj_cutoff = std::stod(require_value(i, argc, argv, arg));
    } else if (arg == "--neighbor-skin") {
      opts.neighbor_skin = std::stod(require_value(i, argc, argv, arg));
    } else if (arg == "--neighbor-rebuild-stride") {
      opts.neighbor_rebuild_stride = std::stoi(require_value(i, argc, argv, arg));
    } else if (arg == "--output") {
      opts.output_path = require_value(i, argc, argv, arg);
    } else if (arg == "--verbose" || arg == "-v") {
      opts.verbose = true;
    } else if (arg == "--test") {
      opts.test_mode = true;
    } else if (arg == "--help" || arg == "-h") {
      print_help();
      std::exit(0);
    } else {
      throw std::runtime_error("Unknown option: " + arg);
    }
  }

  if (opts.num_atoms < 2) {
    throw std::runtime_error("Need at least 2 atoms.");
  }
  if (opts.steps <= 0) {
    throw std::runtime_error("Steps must be positive.");
  }
  if (opts.trajectories_per_rank <= 0) {
    throw std::runtime_error("Trajectories per rank must be positive.");
  }
  return opts;
}

void print_help() {
  std::cout << "Monte Carlo Energy Optimization mini-app\n";
  std::cout << "Options:\n";
  std::cout << "  --atoms N                Number of atoms (default 8)\n";
  std::cout << "  --molecule-type TYPE     chain|ring|random (default chain)\n";
  std::cout << "  --bonds-file FILE        Optional bonds file (i j r0 k per line)\n";
  std::cout << "  --steps S                Monte Carlo steps per trajectory\n";
  std::cout << "  --trajectories K         Trajectories per MPI rank\n";
  std::cout << "  --T0 T                   Starting temperature\n";
  std::cout << "  --alpha A                Geometric cooling factor\n";
  std::cout << "  --T_end T                Optional final temperature (overrides alpha)\n";
  std::cout << "  --step-size S            Max displacement per move\n";
  std::cout << "  --seed N                 Base RNG seed\n";
  std::cout << "  --enable-lj              Enable Lennard-Jones nonbonded term\n";
  std::cout << "  --neighbor-list on|off   Use neighbor lists for LJ\n";
  std::cout << "  --lj-sigma S             Lennard-Jones sigma\n";
  std::cout << "  --lj-epsilon E           Lennard-Jones epsilon\n";
  std::cout << "  --lj-cutoff C            Cutoff for nonbonded interactions\n";
  std::cout << "  --neighbor-skin S        Verlet skin distance\n";
  std::cout << "  --neighbor-rebuild-stride N  Force rebuild every N accepted moves\n";
  std::cout << "  --output FILE            Output CSV prefix (per-rank files)\n";
  std::cout << "  --verbose                Verbose logging\n";
  std::cout << "  --test                   Run internal tests and exit\n";
  std::cout << "  --help                   Show this message\n";
}
