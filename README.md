# AVL Tree Visualizer

**Recursive AVL tree construction, balancing, traversal and console visualization in C++**

An academic data structures and algorithms project developed for CPS 3200 – Computer Algorithm at Central State University. The program generates ten unique random uppercase letters, constructs a self-balancing binary search tree using recursive insertion, and displays both traversal orders and the resulting tree structure in the console.

## Demonstration

![Visual Studio console showing random letters, sorted traversals and the AVL tree](assets/output1.webp)

<details>
<summary>View two additional execution examples</summary>

![Second Visual Studio console execution](assets/output2.webp)

![Third Visual Studio console execution](assets/output3.webp)

</details>

Each execution generates a different set or ordering of randomly selected letters. The tree is rendered sideways, with right subtrees above their parent and left subtrees below it.

## Key Features

- Generation of ten distinct random uppercase letters (A–Z)
- Recursive construction of a self-balancing binary search tree
- Automatic node height calculation and balance factor verification
- Left and right rotations, including all four AVL rotation cases
- Inorder traversal in ascending alphabetical order (A–Z)
- Reverse inorder traversal in descending alphabetical order (Z–A)
- Recursive, indented visualization of the tree in a console
- Duplicate-key handling inside the AVL insertion function
- Standard C++ implementation with no external libraries

## How It Works

1. The program uses the Mersenne Twister random number generator to choose ten distinct uppercase letters.
2. It prints the selected letters, sorts them, and recursively inserts them into the AVL tree.
3. After each insertion, the algorithm updates the heights of ancestor nodes and computes their balance factors.
4. If an insertion causes an imbalance, the appropriate rotation restores the AVL property.
5. Recursive traversals print the letters in ascending and descending order.
6. A sideways tree representation displays the final parent–child structure.

The original application sorts the randomly generated input before insertion. Its separate insertion routine also supports arbitrary insertion orders, as verified by the supplemental test program.

### AVL Balance Factor

For each node, the balance factor is the difference between the heights of its left and right subtrees:

$$BF(v)=h(v_{left})-h(v_{right})$$

The height of an empty subtree is zero, and a leaf has height one. An AVL tree maintains a balance factor of −1, 0 or +1 at every node.

| Rotation Case | Imbalance | Correction |
| --- | --- | --- |
| Left–Left (LL) | Insertion into the left subtree of the left child | Right rotation |
| Right–Right (RR) | Insertion into the right subtree of the right child | Left rotation |
| Left–Right (LR) | Insertion into the right subtree of the left child | Left rotation on the left child, then right rotation |
| Right–Left (RL) | Insertion into the left subtree of the right child | Right rotation on the right child, then left rotation |

### Core Functions

| Function | Purpose |
| --- | --- |
| `height()` | Returns the height of a node |
| `getBalance()` | Calculates its balance factor |
| `rotateRight()` | Performs a right rotation |
| `rotateLeft()` | Performs a left rotation |
| `insert()` | Recursively inserts a key and rebalances affected nodes |
| `printInorder()` | Prints the keys in ascending order |
| `printReverseOrder()` | Prints the keys in descending order |
| `printTree()` | Recursively draws the tree sideways |
| `buildTreeRecursive()` | Recursively inserts every key from the input vector |

## Complexity Analysis

For a tree containing *n* keys:

| Operation | Time Complexity |
| --- | --- |
| Read stored height / calculate balance factor | O(1) |
| Single or double rotation | O(1) |
| AVL insertion | O(log n) |
| Sorting and building the tree | O(n log n) |
| Inorder / reverse inorder traversal | O(n) |
| Visiting every node for tree visualization | O(n) |

AVL balancing keeps tree height O(log n). The tree uses O(n) node storage. The outer recursive construction function uses O(n) call stack space, and ordinary tree traversal uses O(log n) call stack space for a balanced tree. Console visualization additionally emits indentation proportional to node depth; counting those characters gives O(n log n) output work for a balanced tree. The demonstration uses a fixed sample of ten distinct characters.

## Repository Structure

```text
AVL-Tree-Visualizer/
├── README.md
├── .gitignore
├── src/
│   └── AVLTreeVisualizer.cpp
├── assets/
│   ├── output1.webp
│   ├── output2.webp
│   └── output3.webp
└── tests/
    └── avl_tests.cpp
```

The original C++ source file and three screenshots of real Visual Studio executions are preserved. The test file is a supplemental verification harness added when preparing the repository.

## Build and Run

### Requirements

- C++ compiler supporting C++11 or newer (C++17 recommended and tested).
- Microsoft Visual Studio with the **Desktop development with C++** workload, or an alternative C++ compiler such as GCC or Clang.
- No third-party packages or external libraries are required.

### Microsoft Visual Studio (Windows)

1. Create a new C++ Console App project.
2. Replace the generated main source file with [src/AVLTreeVisualizer.cpp](src/AVLTreeVisualizer.cpp).
3. Ensure the project uses a standard C++ language mode, such as C++17.
4. Build the project and use **Ctrl + F5** to run it without debugging.
5. Run the application again to generate another set of ten random letters.

Do not add the test file to the same executable as the console application; it has its own entry point and should be built separately.

### GCC / Clang

From the repository root, compile the original console application:

```bash
g++ -std=c++17 src/AVLTreeVisualizer.cpp -o avl_visualizer
./avl_visualizer
```

On Windows with GCC, use:

```powershell
g++ -std=c++17 src/AVLTreeVisualizer.cpp -o avl_visualizer.exe
.\avl_visualizer.exe
```

For Clang, replace `g++` with `clang++`.

## Verification

A fresh C++17 build and execution of the original source successfully reproduced the expected behavior. Additional checks were performed while preparing the repository:

| Check | Result |
| --- | --- |
| Canonical LL, RR, LR and RL rotation cases | 4/4 passed |
| Shuffled insertion sequences, including duplicate keys | 500/500 passed |
| Sorted recursive construction sequences (ten unique letters each) | 500/500 passed |
| Empty tree handling | Passed |
| Independent executions of the console application with random input | 100/100 passed |

The supplemental tests verify binary search tree ordering, node heights, AVL balance factors, duplicate handling and both traversal orders. The 100 console executions were separately checked for ten distinct uppercase letters and correct ascending and descending traversal output.

To reproduce the supplemental harness checks, build it separately with assertions enabled (do not define `NDEBUG`):

```bash
g++ -std=c++17 tests/avl_tests.cpp -o avl_tests
./avl_tests
```

For Windows PowerShell with GCC:

```powershell
g++ -std=c++17 tests/avl_tests.cpp -o avl_tests.exe
.\avl_tests.exe
```

## Limitations and Future Work

This is the original educational console implementation. It is limited to uppercase characters and a ten-letter random input sample. The demonstration sorts input before building the tree, does not provide interactive search or deletion, and does not explicitly deallocate its dynamically allocated nodes before termination. The supplemental harness does release its test trees. In the GCC build, a signed/unsigned comparison warning is emitted for the recursive construction index; it does not prevent execution. The original source was retained without altering that comparison. Potential improvements include explicit memory management, arbitrary interactive input, search and deletion, and a graphical visualization.

## Academic Background

- **Author:** Hasan IDRIS
- **University:** Central State University
- **Program:** B.S. in Computer Science
- **Course:** CPS 3200 – Computer Algorithm
- **Instructor:** Dr. Gopalakrishnan Krishnasamy
- **Semester:** Spring 2025
- **Language:** C++
- **Development Environment:** Microsoft Visual Studio
- **Project Version:** 1.0 (original academic implementation)

## Copyright and License

**Copyright © 2025–2026 Hasan IDRIS. All Rights Reserved.**

No open-source license is granted for the author's original contributions to this project. Except as permitted by applicable law or the platform's terms, reproduction, modification, distribution, or commercial use of these contributions requires prior written permission from the copyright holder.

Any third-party material remains subject to its respective rights and license terms.
