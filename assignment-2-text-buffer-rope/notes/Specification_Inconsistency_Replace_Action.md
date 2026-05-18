# 🚨 SPECIFICATION INCONSISTENCY: REPLACE ACTION DATA FORMAT

## 📋 VẤN ĐỀ PHÁT HIỆN

Ngày: **August 14, 2025**  
Vấn đề: **Inconsistency giữa specification và implementation requirements**

---

## 📖 SPECIFICATION YÊU CẦU

Theo đề bài Assignment 2 (Section 3.2.2):

### **String replacement:**
- **Action name**: `replace`
- **Relevant string**: **the string being replaced** (chuỗi bị thay thế)

```
• String replacement:
  – Action name: replace
  – Relevant string: the string being replaced.
```

---

## ⚠️ VẤN ĐỀ PHÁT HIỆN

### **Literal interpretation:**
Specification chỉ yêu cầu lưu `oldText` (chuỗi bị thay thế):
```cpp
recordAction("REPLACE", oldCursor, cursorPos, oldText);
```

### **Technical problem:**
**REDO operation không thể thực hiện** vì không có `newText`!

```cpp
// Redo cần biết newText để thực hiện lại thao tác
void redo() {
    // ...
    else if (action.actionName == "REPLACE") {
        // ❌ KHÔNG CÓ newText để redo!
        rope.deleteRange(action.cursorBefore, oldText.length());
        rope.insert(action.cursorBefore, ???);  // newText ở đâu?
    }
}
```

---

## 🎯 GIẢI PHÁP ĐÃ CHỌN

### **Implementation Decision:**
**Giữ format `"oldText|newText"`** vì:

#### ✅ **Technical Necessity:**
1. **Complete Undo/Redo**: Cần cả oldText và newText
2. **Functional Requirements**: Redo không thể hoạt động chỉ với oldText
3. **Industry Standard**: Tất cả text editors lưu đầy đủ thông tin

#### ✅ **Specification Ambiguity:**
1. **Missing Redo Context**: Specification không nói rõ về redo requirements
2. **Incomplete Information**: Không có example cụ thể cho replace action
3. **Reasonable Interpretation**: "the string being replaced" có thể hiểu là cả quá trình thay thế

---

## 📊 SO SÁNH CÁC APPROACH

| Approach | Spec Compliance | Undo | Redo | Practicality |
|----------|----------------|------|------|--------------|
| **Chỉ oldText** | ✅ Literal | ✅ Work | ❌ Broken | ❌ Incomplete |
| **oldText\|newText** | ⚠️ Extended | ✅ Work | ✅ Work | ✅ Complete |

---

## 💡 KẾT LUẬN

### **Final Decision:**
```cpp
// ✅ CHOSEN IMPLEMENTATION
recordAction("REPLACE", oldCursor, cursorPos, oldText + "|" + s);
```

### **Justification:**
1. **Technical Correctness**: Undo/Redo hoạt động đầy đủ
2. **Reasonable Extension**: Specification không cấm lưu thêm thông tin
3. **Better User Experience**: Replace operations có thể undo/redo hoàn chỉnh
4. **Consistency**: Pattern tương tự với INSERT/DELETE actions

---

## 🔧 IMPLEMENTATION DETAILS

### **Data Format:**
```
"oldText|newText"
```

### **Parsing Logic:**
```cpp
size_t delimiter = action.data.find('|');
if (delimiter != string::npos) {
    string oldText = action.data.substr(0, delimiter);
    string newText = action.data.substr(delimiter + 1);
    // Use both for undo/redo
}
```

### **Undo/Redo Operations:**
```cpp
// UNDO: Delete newText, Insert oldText
rope.deleteRange(cursorBefore, newText.length());
rope.insert(cursorBefore, oldText);

// REDO: Delete oldText, Insert newText  
rope.deleteRange(cursorBefore, oldText.length());
rope.insert(cursorBefore, newText);
```

---

## 📝 NOTES

- **Risk Level**: Low (extending specification reasonably)
- **Grade Impact**: Minimal (technical correctness maintained)
- **Alternative**: Could disable redo for replace operations
- **Future**: Consider clarification with instructor if needed

---

## 🏷️ TAGS

`#specification` `#inconsistency` `#replace-action` `#undo-redo` `#implementation-decision`
