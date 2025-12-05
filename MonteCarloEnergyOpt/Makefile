CXX ?= mpicxx
CXXFLAGS ?= -O3 -std=c++17 -march=native -fopenmp -Wall -Wextra -pedantic
LDFLAGS ?= -fopenmp

SRC_DIR := src
BUILD_DIR := build

CORE_SRCS := $(SRC_DIR)/options.cpp $(SRC_DIR)/molecule.cpp $(SRC_DIR)/neighbor_list.cpp \
             $(SRC_DIR)/energy.cpp $(SRC_DIR)/annealer.cpp
CORE_OBJS := $(CORE_SRCS:%.cpp=$(BUILD_DIR)/%.o)

.PHONY: all clean run tests

all: $(BUILD_DIR)/mc_molecule

$(BUILD_DIR):
	@mkdir -p $(BUILD_DIR)/$(SRC_DIR)

$(BUILD_DIR)/%.o: %.cpp | $(BUILD_DIR)
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -I$(SRC_DIR) -c $< -o $@

$(BUILD_DIR)/mc_molecule: $(CORE_OBJS) $(BUILD_DIR)/src/main.o
	$(CXX) $(CXXFLAGS) $^ -o $@ $(LDFLAGS)

$(BUILD_DIR)/tests: $(CORE_OBJS) $(BUILD_DIR)/src/tests.o
	$(CXX) $(CXXFLAGS) $^ -o $@ $(LDFLAGS)

run: $(BUILD_DIR)/mc_molecule
	mpirun -np 1 $< --steps 200 --atoms 8

tests: $(BUILD_DIR)/tests
	$<

clean:
	rm -rf $(BUILD_DIR)
