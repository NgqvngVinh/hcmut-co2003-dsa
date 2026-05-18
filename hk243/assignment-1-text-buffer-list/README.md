# 📝 Simple Text Buffer using Doubly Linked List

> **Assignment 1 - Data Structures and Algorithms (CO2003)**  
> **HCMUT - Semester 3, Academic Year 2024-2025**

![Score](https://img.shields.io/badge/Score-9.94%2F10-brightgreen?style=for-the-badge)
![Language](https://img.shields.io/badge/C%2B%2B-17-blue?style=for-the-badge&logo=cplusplus)

## 📋 Overview

Implementation of a **Text Buffer** that simulates a basic text editor using a **Doubly Linked List (DLL)** data structure. The buffer supports efficient character insertion/deletion at arbitrary positions, cursor movement, text searching, sorting, and full **undo/redo** functionality.

## ✨ Features Implemented

### 🔗 DoublyLinkedList\<T\> (Generic Template)
| Method | Complexity | Description |
|--------|------------|-------------|
| `insertAtHead(T data)` | O(1) | Insert at list head |
| `insertAtTail(T data)` | O(1) | Insert at list tail |
| `insertAt(int index, T data)` | O(n) | Insert at specific index |
| `deleteAt(int index)` | O(n) | Delete node at index |
| `get(int index)` | O(n) | Get element reference (optimized path selection) |
| `indexOf(T item)` | O(n) | Find first index of item |
| `contains(T item)` | O(n) | Check if item exists |
| `size()` | O(1) | Return list size |
| `reverse()` | O(n) | Reverse entire list |
| `toString()` | O(n) | String representation |

### 📄 TextBuffer
| Method | Complexity | Description |
|--------|------------|-------------|
| `insert(char c)` | O(n) | Insert character before cursor |
| `deleteChar()` | O(n) | Delete character before cursor |
| `moveCursorLeft/Right()` | O(1) | Move cursor one position |
| `moveCursorTo(int index)` | O(1) | Jump to specific position |
| `getContent()` | O(n) | Get buffer content as string |
| `findFirstOccurrence(char c)` | O(n) | Find first index of character |
| `findAllOccurrences(char c)` | O(n) | Find all positions of character |
| `sortAscending()` | **O(n log n)** | Sort with custom alphabetical rule |
| `deleteAllOccurrences(char c)` | O(n) | Remove all occurrences of a character |
| `undo()` | O(n) | Revert last operation |
| `redo()` | O(n) | Re-apply undone operation |

### 📚 HistoryManager (Nested Class)
- Manages action history with `DoublyLinkedList` storage
- Supports undo/redo for: **insert**, **delete**, **move** (L/R/J), **sort**
- Records action name, cursor position, and related character

## 🎯 Key Implementations

### 🔄 Merge Sort (O(n log n))
Custom sorting with alphabetical rule:
- Uppercase letters come before their lowercase counterparts
- Example: `"abcdfDA"` → `"AabcDdf"`

### ↩️ Undo/Redo System
- Insert/Delete actions clear redo stack
- Cursor movements are fully reversible
- Sort operations store pre-sort state for restoration

## 📁 Project Structure
```
source/
├── TextBuffer.h      # Header: DoublyLinkedList<T>, TextBuffer, HistoryManager
├── TextBuffer.cpp    # Implementation (~800 lines)
├── main.h            # Provided header (unchanged)
├── main.cpp          # Test driver
└── utils.h           # Utility functions
```

## 🔧 Build & Run
```bash
g++ -o main main.cpp TextBuffer.cpp -I . -std=c++17
./main
```


## 👤 Author
**Nguyễn Quang Vinh**  
HCMUT - Ho Chi Minh City University of Technology
