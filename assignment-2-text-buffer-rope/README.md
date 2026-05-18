# Rope Text Buffer

> 📝 A Text Buffer implementation using **Rope Data Structure** for efficient text editing operations.

[![Score](https://img.shields.io/badge/Score-93.70%25-brightgreen?style=flat-square)](/)
[![C++](https://img.shields.io/badge/C++-17-blue?style=flat-square&logo=c%2B%2B)](/)
[![Course](https://img.shields.io/badge/Course-CO2003%20DSA-orange?style=flat-square)](/)

## 📌 Overview

This project implements a **RopeTextBuffer** - a text editor buffer using the Rope data structure, providing optimized operations for managing and manipulating long strings with frequent edits. Developed as Assignment 2 for the Data Structures & Algorithms course (CO2003) at HCMUT.

<!-- ## 🎯 Assignment Score

| Category | Score | Percentage |
|----------|-------|------------|
| **Assignment 2 - A** | 9.37/10 | **93.70%** | -->

## 🏗️ Data Structures

### Rope (AVL-based)
A self-balancing binary tree where:
- **Leaf nodes**: Store text chunks (max 8 characters each)
- **Internal nodes**: Store weight (total chars in left subtree) for efficient indexing
- **AVL balancing**: Ensures O(log n) complexity for all operations

### HistoryManager
Manages undo/redo functionality using a custom `DoublyLinkedList` to track all editing actions.

## ✨ Features Implemented

| Operation | Complexity | Description |
|-----------|------------|-------------|
| `insert(string)` | O(log n) | Insert text at cursor position |
| `deleteRange(length)` | O(log n) | Delete characters after cursor |
| `replace(length, string)` | O(log n) | Replace segment with new text |
| `charAt(index)` | O(log n) | Access character at index |
| `substring(start, length)` | O(log n) | Extract substring |
| `moveCursor*()` | O(1) | Cursor navigation |
| `findFirst(char)` | O(n) | Find first occurrence |
| `findAll(char)` | O(n) | Find all occurrences |
| `undo() / redo()` | O(log n) | History navigation |

## 🔧 Core Implementation

```
RopeTextBuffer
├── Rope (AVL-balanced tree)
│   ├── split()       - Split tree at index
│   ├── concat()      - Merge two trees
│   ├── rebalance()   - AVL rotations
│   └── Node (leaf: data | internal: weight)
├── HistoryManager
│   ├── DoublyLinkedList<Action>
│   └── undo/redo tracking
└── Cursor management
```

## 📁 Project Structure

```
├── source/
│   ├── RopeTextBuffer.h    # Class definitions
│   └── RopeTextBuffer.cpp  # Implementation
└── README.md
```

## 🛠️ Build & Run

```bash
g++ -o main main.cpp RopeTextBuffer.cpp -I . -std=c++17
./main
```

## 📚 Key Concepts Applied

- **AVL Tree balancing** for maintaining O(log n) operations
- **Rope data structure** for efficient text manipulation
- **Custom DoublyLinkedList** (no built-in libraries allowed)
- **Command pattern** for undo/redo history management

<!-- ## 📖 References

- [Rope (data structure) - Wikipedia](https://en.wikipedia.org/wiki/Rope_(data_structure))
- CO2003 - Data Structures & Algorithms, HCMUT

---

*HCMUT - Semester 243 - Data Structures & Algorithms* -->

## 👤 Author
**Nguyễn Quang Vinh**  
HCMUT - Ho Chi Minh City University of Technology