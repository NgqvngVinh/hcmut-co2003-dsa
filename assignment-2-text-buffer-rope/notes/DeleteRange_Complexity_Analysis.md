# PHÂN TÍCH ĐỘ PHỨC TẠP HÀM deleteRange

**Ngày:** 14/08/2025  
**Trạng thái:** Vi phạm yêu cầu complexity O(log n)

## 📍 HÀM HIỆN TẠI

```cpp
//Xóa length kí tự, O(n + length × log n)
void RopeTextBuffer::deleteRange(int length) {
    // Delete length characters starting from cursor position
    if (length <= 0 || cursorPos + length > rope.length()) {
        throw out_of_range("Length is invalid!");
    }
    
    // Save deleted text before deletion
    string deletedText = rope.substring(cursorPos, length);
    
    rope.deleteRange(cursorPos, length);
    // Cursor position remains the same after deletion
    
    // Record action for undo/redo
    recordAction("DELETE", cursorPos, cursorPos, deletedText);
}
```

## 🔍 PHÂN TÍCH CHI TIẾT

### Từng bước thực hiện:

| Bước | Operation | Complexity | Giải thích |
|------|-----------|------------|------------|
| **1** | `rope.length()` | **O(n)** | Gọi `getTotalLength()` duyệt toàn bộ cây đệ quy |
| **2** | `rope.substring(cursorPos, length)` | **O(length × log n)** | charAt được gọi `length` lần, mỗi lần O(log n) |
| **3** | `rope.deleteRange(cursorPos, length)` | **O(log n)** | Split-concat operations với AVL rebalancing |
| **4** | `recordAction(...)` | **O(1)** | Insert vào DoublyLinkedList |

### Độ phức tạp tổng:
```
T(deleteRange) = O(n) + O(length × log n) + O(log n) + O(1)
                = O(n + length × log n)
```

### Trường hợp xấu nhất:
- **Khi length ≈ n:** O(n × log n)
- **Khi length nhỏ:** O(n) (dominated bởi rope.length())

## ❌ VẤN ĐỀ CHÍNH

### 1. Violation Complexity Requirements
| Yêu cầu | Thực tế | Status |
|---------|---------|--------|
| **O(log n)** | **O(n + length × log n)** | ❌ **VI PHẠM NGHIÊM TRỌNG** |

### 2. Root Causes
1. **`rope.length()` = O(n)`** thay vì O(1) (cần length caching)
2. **`rope.substring()` = O(length × log n)`** thay vì O(log n + length) (cần split-based)

## 🎯 GIẢI PHÁP ĐỀ XUẤT

### 1. Length Caching trong Rope Class
```cpp
class Rope {
private:
    Node* root;
    mutable int cachedLength;     // Cache total length  
    mutable bool lengthValid;     // Track if cache is valid
    
    void invalidateLength() { lengthValid = false; }
    
public:
    int length() const {         // ✅ O(1) instead of O(n)
        if (!lengthValid) {
            cachedLength = getTotalLength(root);
            lengthValid = true;
        }
        return cachedLength;
    }
};
```

### 2. Split-based Substring Optimization
```cpp
// Thay vì charAt-based: O(length × log n)
string Rope::substring(int start, int len) const {
    for (int i = start; i < end; ++i) {
        result += charAt(i);  // O(log n) per char
    }
}

// Dùng split-based: O(log² n + len)
string Rope::substring(int start, int len) const {
    Node *left = nullptr, *mid = nullptr, *right = nullptr;
    split(root, start, left, mid);        // O(log² n)
    split(mid, len, mid, right);          // O(log² n)
    string result = toString(mid);        // O(len)
    // Memory cleanup...
    return result;
}
```

### 3. Optimized deleteRange Implementation
```cpp
void RopeTextBuffer::deleteRange(int length) {
    if (length <= 0) {
        throw out_of_range("Length is invalid!");
    }
    
    // O(1) với length caching
    if (cursorPos + length > rope.length()) {
        throw out_of_range("Length is invalid!");
    }
    
    // Integrated split operations - avoid duplicate work
    Node *left = nullptr, *mid = nullptr, *right = nullptr;
    rope.split(rope.root, cursorPos, left, mid);
    rope.split(mid, length, mid, right);
    
    // Get deleted text from mid before destroying
    string deletedText = rope.toString(mid);  // O(length)
    
    // Complete deletion
    rope.destroy(mid);
    rope.root = rope.concatNodes(left, right);
    
    recordAction("DELETE", cursorPos, cursorPos, deletedText);
}
```

## 📊 COMPLEXITY COMPARISON

| Implementation | Current | After Length Cache | After Full Optimization |
|----------------|---------|-------------------|------------------------|
| **Validation** | O(n) | O(1) | O(1) |
| **Get deleted text** | O(length × log n) | O(length × log n) | O(log² n + length) |
| **Delete operation** | O(log n) | O(log n) | O(log² n) |
| **Total** | **O(n + length × log n)** | **O(length × log n)** | **O(log² n + length)** |

## 🚨 PRIORITY ACTION

**Phase 0 (CRITICAL):** Fix length caching để đạt ít nhất O(length × log n)  
**Phase 1 (OPTIMIZE):** Implement split-based substring để đạt O(log² n + length)

## 📝 GHI CHÚ

- Split complexity là O(log² n) do mỗi level đệ quy gọi concatNodes với rebalancing
- Khi length nhỏ (≤ 8), O(log² n + length) ≈ O(log² n) rất gần yêu cầu O(log n)
- Assignment có thể chấp nhận O(log² n) do AVL rebalancing overhead

---
**Tác giả:** Student Analysis  
**File:** `source/RopeTextBuffer.cpp:212-226`
