# 📋 ASSIGNMENT 2: ROPE TEXT BUFFER OVERVIEW

## 🎯 **MỤC TIÊU CHÍNH**

### **1. Rope Data Structure**
- **Cấu trúc**: Cây nhị phân AVL-based với `CHUNK_SIZE = 8`
- **Leaf nodes**: Chứa chuỗi tối đa 8 ký tự
- **Internal nodes**: Chứa thông tin cấu trúc (weight, height, balance)
- **Mục đích**: Hỗ trợ thao tác string hiệu quả O(log n)

### **2. RopeTextBuffer**
- **Chức năng**: Text editor với cursor management
- **Features**: Insert, delete, replace, search, undo/redo
- **Cursor**: Quản lý vị trí hiện tại trong buffer (0 đến length)

### **3. HistoryManager**
- **Cấu trúc**: Sử dụng DoublyLinkedList (tự implement)
- **Chức năng**: Lưu trữ và quản lý lịch sử thao tác
- **Support**: Undo/redo operations

## 📋 **YÊU CẦU KỸ THUẬT**

### **Complexity Requirements:**
- **Rope operations**: `O(log n)` cho insert, delete, charAt, substring
- **Cursor operations**: `O(1)` cho moveCursorTo, moveCursorLeft, moveCursorRight
- **Length operations**: `O(1)` cho length(), empty()
- **Search operations**: `O(n)` cho findFirst, findAll
- **Undo/Redo**: `O(log n)` cho mỗi thao tác

### **Memory Management:**
- Không rò rỉ bộ nhớ (proper cleanup trong destructors)
- Sử dụng `new`/`delete` cho dynamic allocation
- Giải phóng đúng các cây tạm trong split/concat operations

### **File Constraints:**
- `RopeTextBuffer.h`: Chỉ `#include "main.h"`
- `RopeTextBuffer.cpp`: Chỉ `#include "RopeTextBuffer.h"`
- **KHÔNG được** thêm bất kỳ include nào khác
- **KHÔNG được** sử dụng STL containers

### **Exception Handling:**
- `out_of_range("Index is invalid!")` cho invalid index
- `out_of_range("Length is invalid!")` cho invalid length
- `cursor_error()` cho cursor movement errors

## 🔍 **TRẠNG THÁI IMPLEMENTATION HIỆN TẠI**

### ✅ **ĐÃ HOÀN THÀNH (100%)**

#### **1. Rope Core Methods:**
- ✅ **Node constructors**: Default (internal) và leaf constructor
- ✅ **Basic methods**: `isLeaf()`, `destroy()`, `height()`, `getTotalLength()`
- ✅ **AVL operations**: `update()`, `rotateLeft()`, `rotateRight()`, `rebalance()`
- ✅ **Core operations**: `split()`, `concatNodes()`, `charAt()`, `toString()`
- ✅ **CHUNK_SIZE = 8 enforcement**: Đã fix trong `insert()` method

#### **2. Rope Public API:**
- ✅ `length()`, `empty()`, `charAt()`, `substring()`
- ✅ `insert()`, `deleteRange()`, `toString()`
- ✅ **Exception handling**: Đúng format "Index is invalid!"
- ✅ **CHUNK_SIZE enforcement**: Chia chuỗi dài thành chunks ≤ 8 ký tự

#### **3. RopeTextBuffer Basic Methods:**
- ✅ **Constructor/Destructor**: Proper memory management
- ✅ **Cursor management**: `getCursorPos()`, `moveCursorTo()`, `moveCursorLeft()`, `moveCursorRight()`
- ✅ **Content access**: `getContent()`
- ✅ **Text editing**: `insert()`, `deleteRange()`, `replace()`
- ✅ **Search functions**: `findFirst()`, `findAll()`

### ❌ **CHƯA HOÀN THÀNH (0%)**

#### **1. DoublyLinkedList Implementation:**
```cpp
// TODO: implement DoublyLinkedList for HistoryManager
class DoublyLinkedList {
    // Node structure, insert, remove, traverse methods
    // Support for HistoryManager operations
};
```

#### **2. HistoryManager Implementation:**
```cpp
// TODO: Complete HistoryManager implementation
RopeTextBuffer::HistoryManager::HistoryManager() {
    // Initialize DoublyLinkedList for storing actions
}

// Missing methods:
- addAction(const Action& a)
- canUndo() const  
- canRedo() const
- printHistory() const
```

#### **3. Undo/Redo Functionality:**
- ❌ `undo()` method
- ❌ `redo()` method  
- ❌ `printHistory()` method
- ❌ Integration với RopeTextBuffer operations

## ⚠️ **CRITICAL ISSUES - PHẢI FIX NGAY**

### **1. Complexity Violations (HIGH PRIORITY):**

| Method | Current | Required | Status | Priority |
|--------|---------|----------|--------|----------|
| `moveCursorTo()` | O(n) | O(1) | ❌ VIOLATION | 🔥 URGENT |
| `moveCursorRight()` | O(n) | O(1) | ❌ VIOLATION | 🔥 URGENT |  
| `Rope::length()` | O(n) | O(1) | ❌ VIOLATION | 🔥 URGENT |
| `Rope::empty()` | O(n) | O(1) | ❌ VIOLATION | 🔥 URGENT |

### **2. Root Cause Analysis:**
```cpp
// PROBLEMATIC CODE THAT MUST BE FIXED:

// Issue 1: moveCursorTo() calls O(n) length check
void RopeTextBuffer::moveCursorTo(int index) {
    if (index < 0 || index > rope.length()) {  // ❌ rope.length() is O(n)
        throw out_of_range("Index is invalid!");
    }
    cursorPos = index;
}

// Issue 2: moveCursorRight() calls O(n) length check  
void RopeTextBuffer::moveCursorRight() {
    if (cursorPos >= rope.length()) {  // ❌ rope.length() is O(n)
        throw cursor_error();
    }
    cursorPos++;
}

// Issue 3: Rope::length() recursively traverses tree
int Rope::length() const {
    return getTotalLength(root);  // ❌ O(n) recursive traversal
}

// Issue 4: empty() depends on length()
bool Rope::empty() const {
    return length() == 0;  // ❌ O(n) because of length()
}
```

### **3. Solution Strategy:**
**Cache Length Pattern**: Store total length in Rope class và update khi có changes
```cpp
class Rope {
private:
    Node* root;
    mutable int cachedLength;     // ✅ Cache total length  
    mutable bool lengthValid;     // ✅ Track if cache is valid
    
    void invalidateLength() { lengthValid = false; }
    void updateLength() const;    // ✅ Recalculate only when needed
};
```

### **4. Impact Assessment:**
- 🚨 **Assignment Grade**: Complexity violations sẽ ảnh hưởng điểm nghiêm trọng
- 🚨 **Performance**: O(n) operations với text buffer lớn sẽ chậm
- 🚨 **Requirements**: Vi phạm trực tiếp specification requirements

### **5. Implementation Errors:**
- ❌ `Rope::update()` có 2 versions (O(n) và O(log n)) - chưa rõ version nào được dùng
- ⚠️ Weight update logic trong internal nodes cần kiểm tra kỹ
- ⚠️ Balancing operations có thể ảnh hưởng cached length

## 🎯 **ROADMAP HOÀN THIỆN**

### **Phase 1: Fix Complexity Issues (🔥 CRITICAL - MUST DO FIRST)**

#### **1.1 Cache Length in Rope Class:**
```cpp
class Rope {
private:
    Node* root;
    mutable int cachedLength;    // Total length cache
    mutable bool lengthValid;    // Is cache valid?
    
public:
    int length() const {         // ✅ O(1) instead of O(n)
        if (!lengthValid) {
            cachedLength = getTotalLength(root);
            lengthValid = true;
        }
        return cachedLength;
    }
    
    bool empty() const {         // ✅ O(1) instead of O(n)
        return length() == 0;
    }
    
private:
    void invalidateLength() {    // Call when rope changes
        lengthValid = false;
    }
};
```

#### **1.2 Update All Rope Operations:**
- ✅ `insert()`: Call `invalidateLength()` after changes
- ✅ `deleteRange()`: Call `invalidateLength()` after changes  
- ✅ `concat()`: Call `invalidateLength()` after changes
- ✅ Constructor: Initialize `lengthValid = true, cachedLength = 0`

#### **1.3 Fix RopeTextBuffer Cursor Methods:**
```cpp
// ✅ Now O(1) because rope.length() is O(1)
void RopeTextBuffer::moveCursorTo(int index) {
    if (index < 0 || index > rope.length()) {  // ✅ O(1)
        throw out_of_range("Index is invalid!");
    }
    cursorPos = index;
}

void RopeTextBuffer::moveCursorRight() {
    if (cursorPos >= rope.length()) {  // ✅ O(1)
        throw cursor_error();
    }
    cursorPos++;
}
```

#### **1.4 Complexity Verification:**
After Phase 1, verify these are O(1):
- ✅ `Rope::length()`
- ✅ `Rope::empty()`  
- ✅ `RopeTextBuffer::moveCursorTo()`
- ✅ `RopeTextBuffer::moveCursorRight()`

### **Phase 2: Implement DoublyLinkedList (REQUIRED)**
1. **Tự implement DoublyLinkedList:**
   ```cpp
   template<typename T>
   class DoublyLinkedList {
   private:
       struct Node {
           T data;
           Node* next;
           Node* prev;
       };
       Node* head;
       Node* tail;
       int size;
   };
   ```

2. **Support operations for HistoryManager:**
   - `pushBack()`, `popBack()`, `pushFront()`, `popFront()`
   - `iterator` support cho traverse
   - Memory management

### **Phase 3: Implement HistoryManager (CORE FEATURE)**
1. **Complete HistoryManager methods:**
   ```cpp
   class HistoryManager {
   private:
       DoublyLinkedList<Action> actions;
       int currentPos;  // Current position in history
       
   public:
       void addAction(const Action& a);
       bool canUndo() const;
       bool canRedo() const;
       Action getUndoAction();
       Action getRedoAction();
   };
   ```

2. **Action tracking:**
   - Record insert/delete/replace operations
   - Store cursor positions before/after
   - Store relevant data for reversal

### **Phase 4: Integrate Undo/Redo (FINAL FEATURE)**
1. **Implement undo/redo methods:**
   ```cpp
   void RopeTextBuffer::undo() {
       if (!history->canUndo()) return;
       
       Action action = history->getUndoAction();
       // Reverse the action based on actionName
       // Update cursor position
   }
   ```

2. **Update all text editing methods:**
   - Add history tracking cho `insert()`, `deleteRange()`, `replace()`
   - Record actions before applying changes
   - Handle cursor movements

### **Phase 5: Final Testing & Validation**
1. **Test complexity requirements:**
   - Verify O(1) operations
   - Verify O(log n) operations
   - Profile performance

2. **Test memory management:**
   - Check for memory leaks
   - Verify proper cleanup
   - Test edge cases

3. **Test assignment compliance:**
   - File include restrictions
   - No STL usage
   - Exception message format

## 📝 **IMPLEMENTATION STATUS - UPDATED**

**Overall Progress: ~80% completed**

| Component | Progress | Status | Complexity |
|-----------|----------|---------|------------|
| **Rope Core** | 100% | ✅ Complete | ✅ O(log n) |
| **Rope Public API** | 100% | ✅ Complete | ❌ Length O(n) |
| **RopeTextBuffer Basic** | 95% | ✅ Almost Complete | ❌ Cursor O(n) |
| **Complexity Optimization** | 20% | 🔥 CRITICAL | ❌ Must Fix |
| **DoublyLinkedList** | 0% | ❌ Not Started | - |
| **HistoryManager** | 10% | ❌ Not Started | - |
| **Undo/Redo** | 0% | ❌ Not Started | ❌ O(log n) |

### **Detailed Status:**

#### **✅ COMPLETED & WORKING:**
- ✅ All Rope core methods (split, concat, rebalance, etc.)
- ✅ CHUNK_SIZE = 8 enforcement with chunking logic
- ✅ Exception handling với correct messages
- ✅ RopeTextBuffer constructor/destructor
- ✅ Cursor basic operations (getCursorPos)
- ✅ Text editing (insert, deleteRange, replace)
- ✅ Search functions (findFirst, findAll)
- ✅ Memory management (no leaks in destructor)

#### **🔥 CRITICAL ISSUES (BLOCKING GRADE):**
- ❌ `Rope::length()` is O(n) - MUST be O(1)
- ❌ `RopeTextBuffer::moveCursorTo()` is O(n) - MUST be O(1)  
- ❌ `RopeTextBuffer::moveCursorRight()` is O(n) - MUST be O(1)
- ❌ `Rope::empty()` is O(n) - MUST be O(1)

#### **📋 MISSING FEATURES:**
- ❌ DoublyLinkedList implementation for HistoryManager
- ❌ Complete HistoryManager functionality
- ❌ undo() và redo() methods
- ❌ printHistory() method
- ❌ History tracking integration

#### **⚠️ IMPLEMENTATION CONCERNS:**
- ⚠️ Rope::update() có 2 versions - unclear which is used
- ⚠️ Weight calculation accuracy in internal nodes
- ⚠️ Cache invalidation timing in length optimization

## 🚨 **PRIORITY ACTIONS - IMMEDIATE ROADMAP**

### **🔥 PHASE 0: CRITICAL FIXES (DO FIRST)**
**Timeline: IMMEDIATE**
1. **Fix O(1) complexity violations:**
   - Implement length caching in Rope class
   - Update invalidateLength() calls in all operations
   - Verify moveCursorTo() and moveCursorRight() become O(1)
   - Test complexity requirements thoroughly

2. **Code Quality Check:**
   - Review Rope::update() implementation (ensure correct version)
   - Verify weight calculations in internal nodes
   - Check AVL balancing correctness

### **🎯 PHASE 1: CORE MISSING FEATURES (NEXT)**
**Timeline: After complexity fixes**
1. **Implement DoublyLinkedList** (Required for HistoryManager)
2. **Complete HistoryManager** (Action tracking and storage)
3. **Implement undo/redo** (Core assignment feature)

### **📋 PHASE 2: FINAL VALIDATION (LAST)**
**Timeline: Before submission**
1. **Test all complexity requirements**
2. **Memory leak testing**  
3. **Assignment compliance verification**
4. **Example workflow testing**

## 🔍 **COMPLEXITY VERIFICATION CHECKLIST**

After fixing Phase 0, verify these requirements:

| Operation | Required | Method | Status |
|-----------|----------|---------|---------|
| Length | O(1) | `Rope::length()` | ❌ Must Fix |
| Empty | O(1) | `Rope::empty()` | ❌ Must Fix |
| Cursor Move | O(1) | `moveCursorTo()` | ❌ Must Fix |
| Cursor Right | O(1) | `moveCursorRight()` | ❌ Must Fix |
| Insert | O(log n) | `Rope::insert()` | ✅ Done |
| Delete | O(log n) | `Rope::deleteRange()` | ✅ Done |
| CharAt | O(log n) | `Rope::charAt()` | ✅ Done |
| Substring | O(log n) | `Rope::substring()` | ✅ Done |
| Search | O(n) | `findFirst/findAll()` | ✅ Done |
| Undo/Redo | O(log n) | `undo()/redo()` | ❌ Not Implemented |

## 📋 **ASSIGNMENT EXAMPLE WORKFLOW**

Theo specification Example 3.1:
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

**Current Status**: ✅ All operations before `undo()` đã work correctly  
**Missing**: ❌ `undo()`/`redo()` functionality và O(1) complexity fixes

## 💪 **IMPLEMENTATION STRENGTHS**

### **✅ What's Working Well:**
1. **Rope Core Architecture**: 
   - AVL-based binary tree với proper balancing
   - Efficient O(log n) operations cho insert/delete/charAt
   - Correct CHUNK_SIZE = 8 enforcement

2. **Memory Management**:
   - Proper cleanup trong destructors  
   - No memory leaks trong current implementation
   - Correct use of new/delete

3. **Exception Handling**:
   - Consistent format: "Index is invalid!"
   - Proper bounds checking
   - Correct cursor_error() usage

4. **Text Editing Features**:
   - Insert, delete, replace all working
   - Cursor management (except O(1) issue)
   - Search functionality implemented

5. **Code Quality**:
   - Student-friendly coding style
   - Detailed comments and documentation
   - Follows assignment constraints (no extra includes)

### **🎯 Main Achievement:**
**~80% of assignment completed** với solid foundation. Chỉ cần fix complexity issues và implement undo/redo để hoàn thành.

## 🔧 **NEXT IMMEDIATE STEPS**

1. **Today**: Fix length caching để đạt O(1) requirements
2. **This Week**: Implement DoublyLinkedList và HistoryManager  
3. **Final**: Add undo/redo functionality và testing



<!-- 📋 PHASE 3 TASKS:
  3.1 ✅ DONE: DoublyLinkedList integration  
  3.2 🔄 NEXT: Implement HistoryManager methods
  3.3 🔄 NEXT: Add Action tracking to text editing methods
  3.4 🔄 NEXT: Test HistoryManager functionality -->