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
