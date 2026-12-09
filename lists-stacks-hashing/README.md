# Linked Lists, Stacks and Hashing

## Folder Structure
```
lists-stacks-hashing/
│-- odd_even_linked_list.cpp
│-- xor_linked_list.cpp
│-- infix_to_postfix.cpp
│-- perfect_hashing_dictionary.cpp
│-- sort_stack_recursive.cpp
│-- stack_with_middle_ops.cpp
│-- README.md

## General Instructions
- Each problem is solved in a separate C++ file:
  - `odd_even_linked_list.cpp` → Odd–Even Linked List
  - `xor_linked_list.cpp` → XOR Doubly Linked List
  - `infix_to_postfix.cpp` → Infix to Postfix Conversion
  - `perfect_hashing_dictionary.cpp` → Static Dictionary with Perfect Hashing
  - `sort_stack_recursive.cpp` → Sort Stack using Recursion
  - `stack_with_middle_ops.cpp` → Stack with Middle Operations
- All programs are written in C++.
- To compile:  
  bash
  gcc filename.c -o filename

- To run:  
  bash
  ./filename

- Inputs follow the formats described below.
- Outputs are printed exactly in the specified formats.


## Problem 1 – Odd–Even Linked List
**Compile:**
bash
g++ odd_even_linked_list.cpp -o odd_even_linked_list

**Run:**
bash
./odd_even_linked_list

**Input Format:**
- A sequence of integers separated by commas and spaces, ending with `-1`.
- Example:
  2, 1, 3, 5, 6, 4, 7, -1

**Output Format:**
- Reordered list (odd indices first, then even indices) as comma and space-separated values.
- Example:
  2, 3, 6, 7, 1, 5, 4

## Problem 2 – XOR Doubly Linked List
**Compile:**
bash
g++ xor_linked_list.cpp -o xor_linked_list

**Run:**
bash
./xor_linked_list

**Input Format:**
- First line: integer `k` (number of operations).
- Next `k` lines: operation details. Valid formats are:
  - `1 x` → Search x
  - `2 x` → Insert x
  - `3 x` → Delete x
  - `4`   → Reverse

**Output Format:**
- One line per operation result.

## Problem 3 – Infix to Postfix Conversion
**Compile:**
bash
g++ infix_to_postfix.cpp -o infix_to_postfix

**Run:**
bash
./infix_to_postfix

**Input Format:**
- Integer k, the number of test k cases
- For the next k lines, input valid infix expressions in each line.

**Output Format:**
- Equivalent postfix expressions for each test case.

## Problem 4 – Static Dictionary with Perfect Hashing
**Compile:**
bash
g++ perfect_hashing_dictionary.cpp -o perfect_hashing_dictionary

**Run:**
bash
./perfect_hashing_dictionary

**Input Format:**
- Integer `n` (NHS_No to be searched).

**Output Format:**
- Prints search results.

## Problem 5 – Sort Stack using Recursion
**Compile:**
bash
g++ sort_stack_recursive.cpp -o sort_stack_recursive

**Run:**
bash
./sort_stack_recursive

**Input Format:**
- First line: integer `n` (number of elements in the stack).
- Next line: `n` integers (stack elements).

**Output Format:**
- Stack elements printed in sorted order (descending).

## Problem 6 – Stack with Middle Operations
**Compile:**
bash
g++ stack_with_middle_ops.cpp -o stack_with_middle_ops

**Run:**
bash
./stack_with_middle_ops

**Input Format:**
- First line: integer `Q` (number of operations).
- Next `Q` lines: operation details.
  - `1 x` → Push x
  - `2`   → Pop
  - `3`   → Find Middle
  - `4`   → Delete Middle

**Output Format:**
- One line per operation result

## Notes
- Handle underflow/overflow cases as described.
- Test cases are provided in each file as comments.
- Memory should be freed wherever applicable.