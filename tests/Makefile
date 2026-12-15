# Differential fuzz tests for the balanced search trees, built with
# AddressSanitizer and UndefinedBehaviorSanitizer.
#   make -C tests fuzz            build and run every fuzzer (100000 ops x seeds 1 2 3)
#   ./tests/fuzz_avl 50000 7 8    run one fuzzer with a chosen op count and seeds
CXX ?= g++
CXXFLAGS = -std=c++17 -O1 -g -fsanitize=address,undefined -fno-omit-frame-pointer -fno-sanitize-recover=all -DDS_NO_MAIN
OPS ?= 100000
SEEDS ?= 1 2 3
FUZZERS = fuzz_avl fuzz_rb fuzz_two_four fuzz_b_tree

all: $(FUZZERS)

fuzz: $(FUZZERS)
	@for f in $(FUZZERS); do ./$$f $(OPS) $(SEEDS) || exit 1; done

fuzz_avl: fuzz_avl.cpp fuzz_common.h ../balanced-search-trees/avl_tree.cpp
	$(CXX) $(CXXFLAGS) $< -o $@

fuzz_two_four: fuzz_two_four.cpp fuzz_common.h ../balanced-search-trees/two_four_tree.cpp
	$(CXX) $(CXXFLAGS) $< -o $@

fuzz_b_tree: fuzz_b_tree.cpp fuzz_common.h ../balanced-search-trees/b_tree.cpp
	$(CXX) $(CXXFLAGS) $< -o $@

# RB_ENUMERATE lives in a file with its own Node and is_ext_node; it is
# compiled separately and its is_ext_node renamed so the two can be linked.
rb_range.o: ../balanced-search-trees/rb_tree_range_enumerate.cpp
	$(CXX) $(CXXFLAGS) -Dis_ext_node=range_is_ext_node -c $< -o $@

fuzz_rb: fuzz_rb.cpp fuzz_common.h ../red-black-tree/red_black_tree.cpp rb_range.o
	$(CXX) $(CXXFLAGS) $< rb_range.o -o $@

clean:
	rm -f $(FUZZERS) rb_range.o

.PHONY: all fuzz clean
