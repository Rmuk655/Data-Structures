## Binary Tree Problems


# Folder structure:
binary-tree-problems/
│-- nonrecursive_traversals.cpp
│-- tree_from_inorder_preorder.cpp
│-- most_frequent_pair_distance.cpp
│-- longest_equal_value_path.cpp
│-- bst_kth_node_on_path.cpp
│-- bst_range_sum.cpp
│-- README.md

## General Instructions
- Each problem is solved in a separate C++ file:
  - `nonrecursive_traversals.cpp` → Non-recursive Traversals
  - `tree_from_inorder_preorder.cpp` → Tree from Inorder & Preorder
  - `most_frequent_pair_distance.cpp` → Most Frequent Pair Distance
  - `longest_equal_value_path.cpp` → Longest Equal-Value Path
  - `bst_kth_node_on_path.cpp` → K-th Node on Path in BST
  - `bst_range_sum.cpp` → Range Sum of BST
- All programs are written in C++.
- To compile:  
  bash
  gcc filename.c -o filename

- To run:  
  bash
  ./filename

- Inputs follow the formats described below.
- Outputs are printed exactly in the specified formats.

------------------------------------------------------------------------

Notes

-   Array representation follows:
    -   Root at index 1.
    -   Left child at 2i, right child at 2i+1.
    -   NULL used for empty children.
-   Input must strictly match examples.
-   Programs assume valid inputs unless otherwise stated.

------------------------------------------------------------------------

Problem 1: Non-recursive Traversals

File: nonrecursive_traversals.cpp

**Compile:**
bash
g++ nonrecursive_traversals.cpp -o nonrecursive_traversals

**Run:**
bash
./nonrecursive_traversals

**Input Format:**
- Integer k signifying the number of test cases.
- A sequence of integers separated by spaces.
- Example:
  2
  1 2 3 4 5 6 7
  1 2 3 4 5 -1 6

**Output Format:**
- The inorder, preorder, postorder traversals of the given tree as space-separated values. (3 lines per test case).
- Example:
  4 2 5 1 6 3 7 **inorder traversal of 1st tree**
  1 2 4 5 3 6 7 **preorder traversal of 1st tree**
  4 5 2 6 7 3 1 **postorder traversal of 1st tree**
  4 2 5 1 3 6   **inorder traversal of 2nd tree**
  1 2 4 5 3 6   **preorder traversal of 2nd tree**
  4 5 2 6 3 1   **postorder traversal of 2nd tree**

------------------------------------------------------------------------

Problem 2: Tree from Inorder & Preorder

File: tree_from_inorder_preorder.cpp

**Compile:**
bash
g++ tree_from_inorder_preorder.cpp -o tree_from_inorder_preorder

**Run:**
bash
./tree_from_inorder_preorder

**Input Format:**
- Integer k signifying the number of test cases.
- 2k lines containing a sequence of integers, each representing the inorder and preorder traversals of the given tree in 2 lines for each of the k test cases.
- Example:
  3
  4 2 5 1 6 3 7 **inorder traversal of 1st tree**
  1 2 4 5 3 6 7 **preorder traversal of 1st tree**
  4 2 5 1 3 6   **inorder traversal of 2nd tree**
  1 2 4 5 3 6   **preorder traversal of 2nd tree**
  4 2 6 1 3 5   **inorder traversal of 3rd tree**
  1 2 4 5 3 6   **preorder traversal of 3rd tree**

**Output Format:**
- The array representation of the tree constructed from the given inorder and preorder traversals as space-separated values      (1 lines per test case) or ERROR if the given inorder and preorder traversal do not correspond to the same tree.
- Example:
  1 2 3 4 5 6 7
  1 2 3 4 5 NULL 6
  ERROR

------------------------------------------------------------------------

Problem 3: Most Frequent Pair Distance

File: most_frequent_pair_distance.cpp

**Compile:**
bash
g++ most_frequent_pair_distance.cpp -o most_frequent_pair_distance

**Run:**
bash
./most_frequent_pair_distance

**Input Format:**
- Integer n signifying the number of test cases.
- The first line consists of a sequence of space separated integers, representing the preorder traversals of the given tree.
- The second line consists of a sequence of space separated integers, representing the inorder traversals of the given tree.
- Example:
  5
  1 2 4 5 3
  4 2 5 1 3

**Output Format:**
- A single integer which represents the most frequent distance in the tree. If there is a tie, the output is the smallest distance.
- Example:
  1

------------------------------------------------------------------------

Problem 4: Longest Equal-Value Path

File: longest_equal_value_path.cpp

**Compile:**
bash
g++ longest_equal_value_path.cpp -o longest_equal_value_path

**Run:**
bash
./longest_equal_value_path

**Input Format:**
- Integer n signifying the number of nodes.
- Next line contains a sequence of n integers, each representing the value of the nodes which are 1-indexed.
- The next n - 1 lines each contain 2 integers representing an undirected edge between the two nodes u and v, where u and v represent the 1 based index of the nodes of the graph.
- Example:
  6
  5 5 5 5 1 5
  1 2
  1 3
  2 4
  3 5
  3 6

**Output Format:**
- A single integer representing the length of the longest equal value path in the tree.
- Example:
  5

------------------------------------------------------------------------

Problem 5: K-th Node on Path in BST

File: bst_kth_node_on_path.cpp

**Compile:**
bash
g++ bst_kth_node_on_path.cpp -o bst_kth_node_on_path

**Run:**
bash
./bst_kth_node_on_path

**Input Format:**
- Integer n signifying the number of nodes in the Binary Search Tree.
- The next line contains a sequence of n integers, the node values of the n nodes of the tree.
- The next line contains an integer q representing the number of queries.
- The next q lines contain three integers u(index of node 1), v(index of node 2), k(max path length).
- Example:
  7
  4 2 6 1 3 5 7
  2
  1 7 3
  3 5 2

**Output Format:**
- q lines, one for each query where it prints the kth node on the path from node u to v, -1 if such a node doesn't exist.
- Example:
  4
  2

------------------------------------------------------------------------

Problem 6: Range Sum of BST

File: bst_range_sum.cpp

**Compile:**
bash
g++ bst_range_sum.cpp -o bst_range_sum

**Run:**
bash
./bst_range_sum

**Input Format:**
- The first line contains the array representation of the Binary Search Tree.
- The next line contains 2 integers - low and high respectively.
- Example:
  10 5 15 3 7 -1 18
  7 15

**Output Format:**
- A single integer representing the sum of the values of all nodes of the tree whose values lie in the given range [low, high].
- Example:
  32

------------------------------------------------------------------------