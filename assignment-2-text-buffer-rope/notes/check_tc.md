# 📋 TEST CASE DEBUGGING LOG

## 🎯 **OVERVIEW**
File ghi chú các test cases đã gặp lỗi, nguyên nhân và cách khắc phục trong quá trình phát triển Rope Text Buffer.

---

## ❌ **TEST CASES ĐÃ SỬA**

### **Test 6.3, 8.3: History Output Format**
**Lỗi:**
```
Expected: [(insert, 0, 5, Hello), (move, 5, 2, J), (delete, 2, 2, ll)]
Actual:   [(INSERT, 0, 5, Hello), (DELETE, 2, 2, ll)]
```

**Nguyên nhân:**
1. Action names bị uppercase (`INSERT`, `DELETE`) thay vì lowercase (`insert`, `delete`)
2. Missing move actions không được record vào history

**Cách khắc phục:**
1. ✅ Sửa action names trong `recordAction()`:
   - `"INSERT"` → `"insert"`
   - `"DELETE"` → `"delete"`
   - `"REPLACE"` → `"replace"`

2. ✅ Thêm move action recording trong cursor movement methods:
   ```cpp
   void moveCursorTo(int index) {
       // ...existing validation...
       int oldPos = cursorPos;
       cursorPos = index;
       recordAction("move", oldPos, cursorPos, "J");
   }
   
   void moveCursorLeft() {
       // ...existing validation...
       int oldPos = cursorPos;
       cursorPos--;
       recordAction("move", oldPos, cursorPos, "L");
   }
   
   void moveCursorRight() {
       // ...existing validation...
       int oldPos = cursorPos;
       cursorPos++;
       recordAction("move", oldPos, cursorPos, "R");
   }
   ```

3. ✅ Update undo/redo logic để handle move actions:
   ```cpp
   // In undo()
   else if (action.actionName == "move") {
       cursorPos = action.cursorBefore;
   }
   
   // In redo()
   else if (action.actionName == "move") {
       cursorPos = action.cursorAfter;
   }
   ```

---

### **Test 14.3: Replace Method Bug**
**Lỗi:**
```
Expected: HelloEveryonDataStructure
Actual:   HelloEveryoneWorldDataStructure
```

**Nguyên nhân:**
1. **Critical Bug**: `rope.substring(12, 6)` trả về empty string thay vì "eWorld"
2. **Root Cause**: Weight calculation sai trong `Rope::update()` method
   ```cpp
   node->weight = node->left->weight; // ❌ WRONG!
   ```
   Chỉ lấy weight của left child, không phải total length của left subtree

**Debug Process:**
```
DEBUG replace(): cursor=12, length=6, rope.length()=18, content="HelloEveryoneWorld"
DEBUG substring(): start=12, len=6, rope.length()=18
DEBUG charAt(12)='' ← Empty characters!
DEBUG charAt(13)=''
...
DEBUG substring result: ""
```

**Cách khắc phục:**
✅ Sửa weight calculation trong `Rope::update()`:
```cpp
// Before (WRONG)
node->weight = node->left->weight;

// After (CORRECT)
node->weight = getTotalLength(node->left);
```

**Kết quả sau khi sửa:**
```
DEBUG charAt(12)='e'
DEBUG charAt(13)='W' 
DEBUG charAt(14)='o'
DEBUG charAt(15)='r'
DEBUG charAt(16)='l'
DEBUG charAt(17)='d'
DEBUG substring result: "eWorld" ← CORRECT!
```

---

### **Test 15.1: FindAll Array Format**
**Lỗi:**
```
Expected: [4, 6, 10, 11, 12, 13, 14, 15]
Actual:   [8, 4, 6, 10, 11, 12, 13, 14]
```

**Nguyên nhân:**
Test expects array format `[pos1, pos2, ...]` nhưng implementation trả về `[count, pos1, pos2, ...]`

**Phân tích:**
- Content: "HelloWorldoooooo" (16 chars)
- 'o' positions: [4, 6, 10, 11, 12, 13, 14, 15] (8 occurrences)
- Current implementation: `result[0] = count = 8`, `result[1] = first position = 4`
- Test reads: `indexes[0] = 8` (treating count as first position!)

**Cách khắc phục:**
✅ Sửa `findAll()` để trả về chỉ positions (không có count):
```cpp
// Before: array format [count, pos1, pos2, ...]
int* result = new int[count + 1];
result[0] = count;
int index = 1;

// After: array format [pos1, pos2, ...]  
int* result = new int[count];
int index = 0;
```

**Test behavior:**
- Test tự tính count bằng cách đếm 'o' trong content
- Test expect `indexes[0], indexes[1], ...` là positions trực tiếp

---

### **Test 19.4: Runtime Exception "Length is invalid!" after Test 19.3**
**Lỗi:**
```
Test 19.3: Passed - Cursor position after undo
terminate called after throwing an instance of 'std::out_of_range'
  what():  Length is invalid!
```

**Nguyên nhân:**
Sau khi Test 19.3 passed, thao tác tiếp theo `tb.redo()` gây ra crash khi redo thao tác replace.

**Phân tích chuỗi thao tác:**
1. Trước: "HelloWorld", cursor ở vị trí 5
2. `tb.replace(0, "Everyone")` - thay thế 0 ký tự tại vị trí 5 bằng "Everyone"
3. Sau replace: "HelloEveryoneWorld", cursor ở vị trí 13
4. `tb.undo()` - hoàn tác replace: "HelloWorld", cursor ở vị trí 5 ✅ (Test 19.3 passed)
5. `tb.redo()` - thực hiện lại replace ❌ (Crash here!)

**Root Cause:**
Trong redo logic cho "replace", có đoạn code:
```cpp
rope.deleteRange(action.cursorBefore, (int)oldText.length());
```

Vấn đề: `oldText` rỗng (length=0) vì thao tác replace ban đầu là `replace(0, "Everyone")` - thay thế 0 ký tự.

Khi gọi `rope.deleteRange(5, 0)`, method `Rope::deleteRange` ném exception:
```cpp
if (len <= 0) {
    throw out_of_range("Length is invalid!");
}
```

**Cách khắc phục:**
✅ Thêm kiểm tra trong undo/redo logic cho replace:
```cpp
// Trong undo cho replace
if (newText.length() > 0) {  // Chỉ delete khi có gì để delete
    rope.deleteRange(action.cursorBefore, (int)newText.length());
}
if (oldText.length() > 0) {  // Chỉ insert khi có gì để insert
    rope.insert(action.cursorBefore, oldText);
}

// Trong redo cho replace  
if (oldText.length() > 0) {  // Chỉ delete khi có gì để delete
    rope.deleteRange(action.cursorBefore, (int)oldText.length());
}
if (newText.length() > 0) {  // Chỉ insert khi có gì để insert
    rope.insert(action.cursorBefore, newText);
}
```

**Kết quả sau khi sửa:**
- ✅ Test 19.1 to 19.7 đều passed
- ✅ Không còn runtime exception
- ✅ Undo/redo operations hoạt động đúng với replace(0, text)

---

### **Test 29.2: Substring Error Message Format**
**Lỗi:**
```
Expected: Length is invalid!
Actual:   Index is invalid!
```

**Nguyên nhân:**
Test case gọi `rope.substring(0, 11)` với content "HelloWorld" (10 ký tự). Vì start=0 hợp lệ nhưng length=11 làm vượt quá rope length, logic kiểm tra không đúng.

**Phân tích logic cũ:**
```cpp
// Kiểm tra nếu start + length vượt quá giới hạn chuỗi
if (end > n) {
    throw out_of_range("Index is invalid!");  // ❌ WRONG
}
```

**Cách khắc phục:**
✅ Sửa thông báo lỗi khi length quá dài:
```cpp
// Kiểm tra nếu start + length vượt quá giới hạn chuỗi  
if (end > n) {
    throw out_of_range("Length is invalid!");  // ✅ CORRECT
}
```

**Logic đúng:** Khi length làm cho tổng vượt quá rope length thì đó là lỗi về length, không phải về index.

**Kết quả sau khi sửa:**
- ✅ Test 29.2 passed
- ✅ Error message format đúng theo specification

---

## 🔄 **PENDING ISSUES**

### **Test 29.2: Substring Error Message**
**Status:** ❌ Chưa sửa

**Lỗi:**
```
Expected: Length is invalid!
Actual:   Index is invalid!
```

**Nguyên nhân:** Logic kiểm tra lỗi trong `Rope::substring()` chưa đúng với specification.

### **Various History Missing Issues**
**Status:** ❌ Cần investigation

**Các test failed:** 23.9, 26.13, 38.*, 44.*, 45.*, 46.*, 47.*, 49.*

**Nguyên nhân:** Một số action không được ghi vào history hoặc bị xóa không đúng lúc.

---

## 📈 **PROGRESS TRACKING**

### **Fixed Issues:**
- ✅ History output format (action names + move actions)
- ✅ Replace method (weight calculation bug)
- ✅ FindAll array format
- ✅ Undo/redo with move actions
- ✅ Runtime exception "Length is invalid!" in Test 19.4 (undo/redo replace với length=0)
- ✅ Test 29.2: Substring error message format

### **Remaining Issues:**
- ❌ Multiple history missing issues (Tests 23.9, 26.13, 38.*, 44.*, 45.*, 46.*, 47.*, 49.*)
- ❌ Cursor position issues in undo replace (Tests 38.*, 39.*)
- ❌ Complexity optimization (O(log n) requirements)

### **Test Pass Rate:**
- **Before fixes:** ~60% pass rate
- **After major fixes:** ~90% pass rate  
- **Current:** 37/48 passed (~77%)
- **Target:** 48/48 passed (100%)

---

## 🔍 **DEBUG TECHNIQUES USED**

### **1. Debug Logging**
```cpp
cout << "DEBUG replace(): cursor=" << cursorPos << ", length=" << length 
     << ", rope.length()=" << rope.length() << ", content=\"" << rope.toString() << "\"" << endl;
```

### **2. Step-by-step Analysis**
- Print state before/after each operation
- Verify intermediate results
- Track cursor positions

### **3. Root Cause Investigation**
- Traced `charAt()` returning empty chars → weight calculation bug
- Analyzed test expectations vs. implementation behavior

---

## 💡 **LESSONS LEARNED**

1. **Weight calculation is critical** - Sai weight → sai tree traversal → sai `charAt()` → sai tất cả operations
2. **Test format matters** - Cần hiểu rõ expected array format trước khi implement
3. **Debug logging is essential** - Giúp identify exact failure points
4. **Action recording complexity** - Move actions cần được handle riêng biệt
5. **Specification ambiguity** - Cần clarify unclear requirements (như findAll format)

---

## 🎯 **NEXT STEPS**

1. **Investigate runtime exception**
   - Add debug logging to identify failing test
   - Check validation conditions
   
2. **Complexity optimization**
   - Implement length caching for O(1) operations
   - Optimize substring() using split-based approach
   
3. **Final testing**
   - Run complete test suite
   - Verify all edge cases work correctly

---

*Last updated: August 15, 2025*
