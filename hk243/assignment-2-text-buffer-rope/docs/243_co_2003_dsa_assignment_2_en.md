# VIETNAM NATIONAL UNIVERSITY - HO CHI MINH CITY

## HO CHI MINH CITY UNIVERSITY OF TECHNOLOGY

**FACULTY OF COMPUTER SCIENCE AND ENGINEERING**

# DATA STRUCTURES AND ALGORITHMS - CO2003

# ASSIGNMENT 2

## IMPLEMENT A SIMPLE TEXT BUFFER

### USING ROPE DATA STRUCTURE

**HO CHI MINH CITY, 07/2025**

---

## ASSIGNMENT’S SPECIFICATION

**Version 1.0**

### 1. Assignment’s outcome

After completing this assignment, students review and make good use of:

- Be proficient in advanced C++ programming.
- Be able to develop the Rope data structure.
- Use the Rope data structure to implement a simple Text Buffer.

### 2. Introduction

In Assignment 2, students are required to implement a Text Buffer using the Rope data structure, aiming for a more optimized approach to managing and manipulating long strings that are frequently edited in the middle. Rope is an advanced data structure based on balanced AVL binary trees, designed to efficiently support operations such as insertion, deletion, character access, and string concatenation with low complexity.

Implementing the Text Buffer using Rope helps students understand how a Rope tree is organized, including leaf nodes that store actual data and internal nodes that store structure and weights. Students will also gain a solid understanding of tree navigation and rebalancing when modifications occur. Additionally, they will practice applying techniques such as tree splitting, concatenation, weight management, tree rebalancing, and organizing data efficiently in an object-oriented manner.

Through this assignment, students will not only review and enhance their object-oriented programming skills, but also become familiar with a modern and practically applicable data structure. This is an important step toward developing the ability to design flexible and efficient systems, especially for real-world problems involving complex string or text processing.

---

## 3. Description

### 3.1 Rope Data Structure

Rope is a binary tree-based data structure, designed to efficiently support string manipulation operations such as insertion, deletion, indexing, and concatenation. Rope is particularly suitable for scenarios where the string is frequently modified in the middle, such as in text editors. Students can refer to the theory of Rope [here](https://www.cs.tufts.edu/comp/150FP/archive/hans-boehm/ropes.pdf).

#### 3.1.1 Rope Tree Organization

- **Leaf nodes** contain the actual data as a string, with a maximum length defined as a constant in the design. In this assignment, each leaf node stores up to 8 characters (`chunkSize = 8`).
- **Internal nodes** do not store string data but maintain structural information. Each internal node has two children: left and right, and a `weight` attribute representing the total number of characters in the left subtree.
- Additionally, each node (both internal and leaf) has a `balance` attribute used to maintain AVL tree balance.

**Figure 1: An illustration of a Rope storing the string "Hello\_my\_name\_is\_DSA**"

```md
![Figure 1: Rope storing "Hello_my_name_is_DSA"](images/figure1.png)
```

#### 3.1.2 Navigation Principle

To access the character at position `i` in the string, the algorithm traverses the tree from the root. At each node:

- If `i < weight`, go to the left subtree.
- If `i ≥ weight`, go to the right subtree with `i' = i - weight`.

Once a leaf node is reached, character access is performed directly on the stored string.

#### 3.1.3 Rope Balancing

To ensure that operations are performed with complexity `O(log n)`, the Rope must remain height-balanced by following AVL tree principles. After any modification that may change the height, the balance of affected nodes must be updated and rebalancing is performed if necessary.

#### 3.1.4 Illustrative Example of Rope

In this example, we perform a few basic operations on a Rope. Assume that each leaf node also contains at most 8 characters.

1. **Initialize an empty Rope**

   ```md
   ![Figure 2: Empty Rope](images/figure2.png)
   ```

2. **Add the string "Hello\_World" to the empty Rope**

   - Split into substrings: "Hello\_Wo" (8 chars) and "rld" (3 chars).
   - Create two leaf nodes and insert into Rope with AVL balancing.

   ```md
   ![Figure 3: After adding "Hello_World"](images/figure3.png)
   ```

3. **Delete a segment** starting at position 5 with length 5 characters:

   - Split at position 5 into `R1` and `R2`.
   - Split `R2` at pos 5 into `R3` and `R4`.
   - Concatenate `R1` and `R4`.

   ```md
   ![Figure 4: After deletion](images/figure4.png)
   ```

4. **Insert the string "\_DataStructure"** into the Rope "Hellod" at position 3:

   - Split at 3 into `R1` and `R2`.
   - Create Leaf A (`"_DataStr"`) and Leaf B (`"ucture"`).
   - Concatenate: `R1 + LeafA -> T1`, `T1 + LeafB -> T2`, `T2 + R2 -> result`.

   ```md
   ![Figure 5: After insertion](images/figure5.png)
   ```

---

### 3.1.5 Description of Rope Class Attributes and Methods

#### 3.1.5.a Node Class

The `Node` class represents a node in the Rope tree. Each node can be:

- **Leaf node**: contains a string of characters (`data`) with a maximum length of `CHUNK_SIZE`.
- **Internal node**: contains no data, only structural information.

**Attributes:**

| Attribute       | Description                                                       |
| --------------- | ----------------------------------------------------------------- |
| `left`, `right` | Pointers to the left and right subtrees                           |
| `data`          | String stored at the node (leaf only)                             |
| `weight`        | Total number of chars in left subtree; for leaf, length of `data` |
| `height`        | Height of the subtree rooted at this node                         |
| `balance`       | AVL balance factor (`LH`, `EH`, `RH`)                             |

`isLeaf()` returns `true` if the node is a leaf.

#### 3.1.5.b Private Methods

- `int height(Node* node) const;` – Return subtree height (`O(1)`).
- `int getTotalLength(Node* node) const;` – Total chars in subtree (`O(log n)`).
- `void update(Node* node);` – Update `weight`, `height`, `balance` (`O(log n)`).
- `Node* rotateLeft(Node* x);` / `rotateRight(Node* y);` – AVL rotations (`O(1)`).
- `Node* rebalance(Node* node);` – Rebalance if needed (`O(1)`).
- `void split(Node* node, int index, Node*& outLeft, Node*& outRight);` – Split at `index` (`O(log n)`).
- `Node* concatNodes(Node* left, Node* right);` – Concatenate two trees (`O(log n)`).
- `char charAt(Node* node, int index) const;` – Access char at `index` (`O(log n)`).
- `string toString(Node* node) const;` – Flatten tree to string (`O(n)`).
- `void destroy(Node*& node);` – Free memory (`O(n)`).

#### 3.1.5.c Public Methods

- `Rope();` / `~Rope();` – Constructor/Destructor (`O(n)`).
- `int length() const;` – Total chars (`O(1)`).
- `bool empty() const;` – Check empty (`O(1)`).
- `char charAt(int index) const;` – `O(log n)`.
- `string substring(int start, int length) const;` – `O(log n)`.
- `void insert(int index, const string& s);` – `O(log n)`, throws if out of range.
- `void deleteRange(int start, int length);` – `O(log n)`.
- `string toString() const;` – `O(n)`.

---

## 3.2 RopeTextBuffer - A TextBuffer Implemented with Rope

### 3.2.1 The RopeTextBuffer Class

Manages dynamic text editing with features like insertion, deletion, replacement, cursor movement, search, undo/redo.





**Attributes:**

- `Rope rope;` – Underlying Rope data structure.
- `int cursorPos;` – Current cursor position (0 to length).
- `HistoryManager* history;` – Tracks operations.

**Methods:**

- `RopeTextBuffer();` / `~RopeTextBuffer();` – Init/Cleanup (`O(n)`).
- `void insert(const string& s);` – Insert before cursor (`O(log n)`).
- `void deleteRange(int length);` – Delete after cursor (`O(log n)`).
- `void replace(int length, const string& s);` – Replace segment (`O(log n)`).
- `void moveCursorTo(int index);` – `O(1)`.
- `void moveCursorLeft();` / `moveCursorRight();` – Move by 1 (`O(1)`).
- `int getCursorPos() const;` – `O(1)`.
- `int findFirst(char c) const;` – First occurrence.
- `int* findAll(char c) const;` – All occurrences.
- `void undo();` / `void redo();` – `O(log n)`.
- `void printHistory() const;` – `O(n)`.
- `void clear();` – Clear buffer (`O(n)`).

**Example 3.1:**

```
|                   // initial empty
insert("A")        -> A|
insert("CSE")      -> ACSE|
insert("HCMUT")    -> ACSEHCMUT|
moveCursorLeft()     -> ACSEHCMU|T
insert("123")      -> ACSEHCMU123|T
moveCursorTo(4)      -> ACSE|HCMU123T
deleteRange(3)       -> ACSE|U123T
undo()               -> ACSE|HCMU123T
undo()               -> ACSEHCMU123|T
undo()               -> ACSEHCMU|T
redo()               -> ACSEHCMU123|T
redo()               -> ACSE|HCMU123T
redo()               -> ACSE|U123T
```

### 3.2.2 The HistoryManager Class

Stores and manages text editing operations for undo/redo.

**Action Structure:**

- `string actionName;`
- `int cursorBefore;`
- `int cursorAfter;`
- `string data;`

**Methods:**

- `HistoryManager();` / `~HistoryManager();` – Init/Cleanup (`O(n)`).
- `void addAction(const Action& a);` – Record (`O(1)`).
- `bool canUndo() const;` / `bool canRedo() const;` – Check availability (`O(1)`).
- `void printHistory() const;` – `O(n)`.

**Recorded Operations:**

- **insert**: `data` = inserted chars.
- **delete**: `data` = deleted chars.
- **move**: `data` = `L` / `R` / `J`.
- **replace**: `data` = replaced string.

**Example 3.2:**

```
[(insert, 0, 1, A), (insert, 1, 4, CSE), (insert, 4, 9, HCMUT),
 (move, 9, 8, L), (insert, 8, 11, 123), (move, 11, 4, J), (delete, 4, 4, HCM)]
```

---

## 4. Requirements

1. Read this entire description file carefully.
2. Download and extract `initial.zip`, containing `main.cpp`, `main.h`, `RopeTextBuffer.h`, `RopeTextBuffer.cpp`. Submit only `RopeTextBuffer.h` and `RopeTextBuffer.cpp`. **Do not modify** `main.h`.
3. **No built-in list libraries**. If needed, reuse Assignment 1 `DoublyLinkedList` or define your own.
4. Compile with:
   ```bash
   ```

g++ -o main main.cpp RopeTextBuffer.cpp -I . -std=c++17

```
5. Grading on Unix-based platform. Test on LMS submission page to fix errors.
6. **File restrictions**:
- `RopeTextBuffer.h` must contain exactly one line: `#include "main.h"`.
- `RopeTextBuffer.cpp` must contain exactly one line: `#include "RopeTextBuffer.h"`.
- **No other** `#include` statements.
7. Additional supporting classes/methods allowed, but do not change required method signatures.
8. Use data structures learned in course.
9. Ensure all dynamically allocated memory is freed.

---

## 5. Harmony Questions

The final exam will include several “Harmony” questions related to this assignment content.

Students must complete the Assignment themselves. Cheating will result in 0.

---

## 6. Regulations and Handling of Cheating

- **Cheating**: similarity with others, not understanding code, submitting others’ work, using AI to produce identical code.
- Penalty: 0 for the course. No exceptions.
- Post-submission interviews.
- Lecturer’s decisions are final.
- No test cases provided after grading.
- Assignment content harmonized with exam questions.

---

**THE END**

```
