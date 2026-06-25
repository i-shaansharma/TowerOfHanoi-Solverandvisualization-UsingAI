# Tower of Hanoi Solver and Visualization

A comprehensive implementation of the classical Tower of Hanoi problem featuring recursive solution generation, algorithm visualization, stack-based data structures, and graphical simulation using both C and Python.

This project was developed to explore algorithm design, recursion, data structures, computational problem solving, and visualization techniques. Alongside generating the optimal solution, the project provides a visual representation of disk movements, making it easier to understand the recursive nature of the algorithm.

---

## Introduction

The Tower of Hanoi is one of the most well-known problems in computer science and mathematics. It consists of three pegs and a collection of disks of different sizes arranged in ascending order on one peg.

The objective is to move the entire stack from the source peg to the destination peg while following three rules:

1. Only one disk may be moved at a time.
2. A larger disk cannot be placed on top of a smaller disk.
3. Only the top disk from a peg can be moved.

Despite its simple rules, the problem demonstrates fundamental concepts of recursion, divide-and-conquer strategies, and computational complexity.

---

## Project Objectives

The primary goals of this project were:

* Understand recursive problem solving.
* Implement an optimal Tower of Hanoi solver.
* Visualize algorithm execution step-by-step.
* Explore stack-based data structures.
* Compare implementations across programming languages.
* Develop an interactive graphical representation of the solution process.

---

## Key Features

### Recursive Tower of Hanoi Solver

The project implements the classical recursive algorithm for generating the optimal sequence of moves required to solve the puzzle.

Features include:

* Dynamic disk configuration
* Automatic move generation
* Recursive decomposition
* Optimal solution calculation
* Move sequence tracking

---

### Algorithm Visualization

A visual simulation system was developed to animate the movement of disks between pegs.

Visualization capabilities include:

* Real-time disk movement
* Animated transitions
* Step-by-step execution
* Interactive observation of recursive behavior
* Visual representation of algorithm progress

---

### Graphical User Interface

The Python implementation includes a graphical interface built using Tkinter.

GUI Features:

* Visual peg representation
* Dynamic disk rendering
* Automated puzzle execution
* User-friendly interaction
* Educational visualization environment

---

### Data Structure Implementation

The project uses stack-based structures to model peg behavior.

Concepts demonstrated:

* Push operations
* Pop operations
* Stack constraints
* State transitions
* Disk movement validation

---

## Algorithm Design

The Tower of Hanoi follows a divide-and-conquer strategy.

To move `n` disks from the source peg to the destination peg:

### Step 1

Move the top `n-1` disks from the source peg to the auxiliary peg.

### Step 2

Move the largest disk from the source peg to the destination peg.

### Step 3

Move the `n-1` disks from the auxiliary peg to the destination peg.

The process repeats recursively until the base case is reached.

---

## Mathematical Analysis

The minimum number of moves required to solve the Tower of Hanoi is:

```text
T(n) = 2ⁿ - 1
```

Where:

* `T(n)` = total moves
* `n` = number of disks

Examples:

| Disks | Minimum Moves |
| ----- | ------------- |
| 1     | 1             |
| 2     | 3             |
| 3     | 7             |
| 4     | 15            |
| 5     | 31            |
| 10    | 1023          |

This demonstrates the exponential growth of the problem as the number of disks increases.

---

## System Architecture

The project consists of two major components:

### Solver Engine

Responsible for:

* Recursive move generation
* State management
* Disk validation
* Solution optimization

### Visualization Engine

Responsible for:

* Rendering pegs and disks
* Animating disk movement
* Displaying algorithm progress
* Synchronizing state updates

---

## Repository Structure

```bash
TowerOfHanoi-Solverandvisualization-UsingAI/
├── TOH.py
├── Tower Of Hanoi Gui By Ishaan Sharma On Tinker.py
│
├── main.c
├── tower_of_hanoi.c
├── towers_of_hanoi.c
├── towers_of_hanoi.h
│
├── peg_stack.c
├── peg_stack.h
│
├── tree_graph.c
├── tree_graph.h
│
├── animation.c
├── animation.h
│
├── README.md
└── LICENSE
```

---

## Technologies Used

### Programming Languages

* C
* Python

### Libraries & Tools

* Tkinter
* Standard C Libraries

### Concepts

* Recursion
* Divide and Conquer
* Stack Data Structures
* Algorithm Visualization
* Computational Complexity
* Problem Solving

---

## Educational Value

This project serves as an excellent demonstration of:

* Recursive thinking
* Algorithm design principles
* Data structure implementation
* State management
* Visualization techniques
* Software modularization

The graphical simulation provides an intuitive way to understand how recursive algorithms operate internally.

---

## Learning Outcomes

Through this project, I gained practical experience with:

* Recursive algorithm development
* Complexity analysis
* Stack implementation
* Modular programming in C
* GUI development in Python
* Visualization of abstract algorithms
* Problem decomposition and optimization

---

## Future Enhancements

Potential improvements include:

* Interactive user-controlled gameplay
* Adjustable animation speed
* Pause and resume functionality
* Performance benchmarking
* Multiple solving strategies
* Search-based AI approaches
* 3D visualization support
* Web-based implementation

---

## License

MIT License

---

Built by **Ishaan Sharma**
