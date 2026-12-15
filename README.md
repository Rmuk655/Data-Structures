# Data Structures

Implementations of fundamental data structures and algorithms in C++, written by hand: balanced trees, hashing, heaps, graph algorithms and a 2-SAT solver.

## What is implemented

| Area | Implementations | Where |
|---|---|---|
| **Linked lists, stacks, queues** | Odd-even list, XOR doubly linked list, infix to postfix, stack sorting by recursion, stack with middle operations, queue reversal, queue from stacks, sorted-list merge and reversal | `lists-stacks-hashing/`, `queues-and-stacks/`, `linked-list-merge-reverse/`, `LinkedList/` |
| **Binary trees and BSTs** | Non-recursive traversals, tree from inorder + preorder, longest equal-value path, k-th node on a BST path, BST range sum, level-order construction, BST insert/delete/successor | `binary-tree-problems/`, `binary-tree-level-order/`, `tree-from-traversals/`, `binary-search-tree/` |
| **Balanced trees** | AVL tree, (2,4)-tree, B-tree, red-black tree with external nodes, AVL rotation counting, red-black range enumeration | `balanced-search-trees/`, `red-black-tree/` |
| **Hashing** | Static dictionary with perfect hashing, Bloom filter on a transaction dataset | `lists-stacks-hashing/`, `bloom-filter/` |
| **Heaps** | Heap sort with `Delete_Min` and `Heapify` | `heap-sort/` |
| **Graphs** | BFS, Prim, Kruskal, Dijkstra, non-recursive DFS | `graph-algorithms/` |
| **Satisfiability** | 2-SAT through strongly connected components | `2-sat/` |

## Repository layout

| Folder | Contents |
|---|---|
| `lists-stacks-hashing/`, `binary-tree-problems/`, `balanced-search-trees/`, `graph-algorithms/` | Larger problem sets, each with a README describing the problems and how to run them |
| `queues-and-stacks/`, `linked-list-merge-reverse/`, `binary-tree-level-order/`, `tree-from-traversals/`, `binary-search-tree/`, `red-black-tree/`, `heap-sort/`, `bloom-filter/`, `2-sat/` | Shorter programs, one data structure or algorithm each |
| `drafts/` | Early C drafts (linked-list exercises) |
| `LinkedList/` | Singly/doubly linked lists, stack and queue as C++ templates, with tests and a Makefile |
| `Rational/` | Rational-number class with operator overloading, tests and a Makefile |
| `sorting-and-searching/` | Searching and sorting algorithms |
| `Strings/`, `hello-gcc/` | Small C practice programs |
| `classic-implementations/` | Postfix evaluator, queues, perfect hashing, AVL, red-black and 2-4 trees, heap sort, 2-CNF SAT, built with a Makefile |

## Setup

Ubuntu or WSL with `sudo`. Only `g++`/`gcc`, `make` and `gdb` are needed; there are no other dependencies or data downloads.

```bash
bash setup.sh      # installs build-essential, gdb, make; builds LinkedList and one Makefile target as a smoke test
```

## Build and run

Every program is a single file.

```bash
g++ -std=c++17 -O2 red-black-tree/red_black_tree.cpp -o rbtree
./rbtree
```

`LinkedList/` and `Rational/` use a Makefile:

```bash
cd LinkedList && make
```

## Testing

The balanced search trees are fuzz-tested against `std::set`. Only these trees are fuzzed; the hashing, heap, graph and 2-SAT programs are not.

| Tree | Source | Operations driven | Invariants checked |
|---|---|---|---|
| AVL tree | `balanced-search-trees/avl_tree.cpp` | `insert`, `del`, `search`, `print_level_order` | stored heights, balance factor at most 1 |
| Red-black tree | `red-black-tree/red_black_tree.cpp`, `RB_ENUMERATE` from `balanced-search-trees/rb_tree_range_enumerate.cpp` | `insert`, `del`, `search`, `inorder`, `RB_ENUMERATE(a, b)` on random ranges | black root, no red node with a red child, equal black height, parent links |
| (2,4)-tree | `balanced-search-trees/two_four_tree.cpp` | `insert`, `del`, `search`, `height`, `print_level_order` | 1 to 3 keys per node, sorted keys, child slots, all leaves at the same depth |
| B-tree (`MAX` = 5) | `balanced-search-trees/b_tree.cpp` | `insert`, `del`, `search`, `height`, `print_level_order` | 2 to 5 keys per non-root node, sorted keys, child slots, all leaves at the same depth |

Each fuzzer (`tests/fuzz_*.cpp`) runs random insert/erase/find operations on the tree and on a `std::set` with the same seed. After every operation the touched key must have the same membership in both; every 50 operations the in-order contents, the tree's own traversal output and the invariants above are compared. The key range switches between 8, 64, 1000 and 5000 keys, erase-heavy phases shrink the tree, and every run ends by deleting all remaining keys. The tests build with `-fsanitize=address,undefined`, so memory errors, leaks and undefined behaviour also fail the run.

```bash
make -C tests fuzz                       # 100000 ops per tree for seeds 1, 2, 3 (CI runs this)
make -C tests fuzz OPS=200000 SEEDS="4 5 6"
./tests/fuzz_b_tree 50000 42             # one tree, chosen op count and seed
```

Measured result: `make -C tests fuzz` runs about 305,000 operations per tree (100,000 per seed plus the final drain) in about 20 s including the build, with no mismatches and no ASan/UBSan reports. A longer run of 200,000 operations per seed on seeds 1 to 13 (about 2.6 million operations per tree) was also clean.

The fuzzer found two B-tree bugs, now fixed in `b_tree.cpp`: `createNode` wrote `key[MAX]`, one past the end of the key array (UBSan), and `del` left stale child pointers in vacated slots after borrowing from a sibling or merging children, so `print_level_order` printed some keys twice (seed 1, operation 200). It also showed that `rb_tree_range_enumerate.cpp` did not compile on its own because `<climits>` was missing.
