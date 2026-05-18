# Redo Logic Index Edge Case - TextBuffer Assignment v1.2

## Vấn Đề

**Thắc mắc**: Tại sao hàm `canRedo()` check điều kiện `currentActionIndex < actionNames.size() - 1` thay vì `currentActionIndex < actionNames.size()`?

**Liên quan**: Logic của `getRedoActionName()` lấy action ở vị trí `currentActionIndex + 1`

## Phân Tích Logic

### 1. Cấu trúc dữ liệu
```cpp
// Khởi tạo
currentActionIndex = -1;  // Chưa có action nào

// Sau khi add action
currentActionIndex = actionNames.size() - 1;  // Luôn ở action cuối cùng
```

### 2. Ví dụ minh họa

#### Trường hợp 1: Chỉ có 1 action
```
actionNames: [A]
size = 1
currentActionIndex = 0

canRedo() = currentActionIndex < actionNames.size() - 1
          = 0 < 1 - 1  
          = 0 < 0
          = false ✓

→ Không thể redo (đúng vì chỉ có 1 action)
```

#### Trường hợp 2: Có 2 actions, đang ở action cuối
```
actionNames: [A, B]
size = 2
currentActionIndex = 1

canRedo() = 1 < 2 - 1
          = 1 < 1
          = false ✓

→ Không thể redo (đúng vì đã ở action cuối)
```

#### Trường hợp 3: Sau khi undo từ B về A
```
actionNames: [A, B]
size = 2
currentActionIndex = 0

canRedo() = 0 < 2 - 1
          = 0 < 1
          = true ✓

→ Có thể redo để đến action B (index 1)
getRedoActionName() = actionNames.get(0 + 1) = actionNames.get(1) = B
```

### 3. Tại sao cần `-1`?

Nếu check `currentActionIndex < actionNames.size()`:
- Khi `currentActionIndex = 2` và `actionNames.size() = 3`
- `2 < 3` → **true** (có thể redo)
- Nhưng thực tế không có action nào ở index 3 để redo!

### 4. Thắc mắc về Action Index = 0

**Câu hỏi**: Nếu `getRedoActionName()` lấy action ở vị trí `currentActionIndex + 1`, vậy action ở index = 0 có bao giờ được lấy không?

**Trả lời**: 
- Action ở index = 0 **KHÔNG BAO GIỜ** được lấy bởi `getRedoActionName()`
- Vì nó luôn là action hiện tại (`currentActionIndex`), không phải action để redo
- Action để redo luôn ở vị trí `currentActionIndex + 1`

### 5. Thắc mắc về `currentActionIndex + 1`

**Câu hỏi**: Tại sao action để redo luôn ở vị trí `currentActionIndex + 1`?

**Phân tích**:

#### Ý nghĩa của `currentActionIndex`
`currentActionIndex` đại diện cho **trạng thái hiện tại** của buffer, không phải action cuối cùng được thực hiện.

#### Ví dụ minh họa chi tiết
```
Sequence: insert('a') → insert('b') → insert('c')

Ban đầu: buffer = ""
currentActionIndex = -1

Sau insert('a'): buffer = "a"
actionNames: [insert_a]
currentActionIndex = 0  ← Đang ở trạng thái có 'a'

Sau insert('b'): buffer = "ab"  
actionNames: [insert_a, insert_b]
currentActionIndex = 1  ← Đang ở trạng thái có 'ab'

Sau insert('c'): buffer = "abc"
actionNames: [insert_a, insert_b, insert_c]
currentActionIndex = 2  ← Đang ở trạng thái có 'abc'
```

#### Khi thực hiện Undo
```
Sau undo từ "abc" về "ab":
buffer = "ab"
actionNames: [insert_a, insert_b, insert_c]  ← Vẫn giữ nguyên
currentActionIndex = 1  ← Lùi về trạng thái có 'ab'

→ Để redo về "abc", cần thực hiện action ở index 2 (insert_c)
→ getRedoActionName() = actionNames.get(1 + 1) = actionNames.get(2) = "insert_c"
```

#### Tại sao phải là `+1`?
**Nguyên tắc**: 
- `currentActionIndex` = trạng thái hiện tại
- Action để redo = action tiếp theo để đạt được trạng thái kế tiếp

**Ví dụ cụ thể**:
```
Trạng thái hiện tại: "ab" (currentActionIndex = 1)
Trạng thái muốn đạt: "abc" 
→ Cần thực hiện action ở index 2 (insert_c)
→ getRedoActionName() = actionNames.get(1 + 1) = actionNames.get(2)
```

#### So sánh với Undo
```
Trạng thái hiện tại: "abc" (currentActionIndex = 2)
Trạng thái muốn đạt: "ab"
→ Cần undo action ở index 2 (insert_c)
→ getUndoActionName() = actionNames.get(2)  ← Không cần +1
```

#### Logic tổng quát
```
Undo:  currentActionIndex → currentActionIndex - 1
       (thực hiện action ở currentActionIndex để lùi về trước)

Redo:  currentActionIndex → currentActionIndex + 1  
       (thực hiện action ở currentActionIndex + 1 để tiến về sau)
```

#### Minh họa bằng timeline
```
Timeline: [A] → [B] → [C] → [D]
Index:     0     1     2     3

currentActionIndex = 1 (đang ở trạng thái B)
- Undo: thực hiện action ở index 1 → về trạng thái A
- Redo: thực hiện action ở index 2 → đến trạng thái C

currentActionIndex = 2 (đang ở trạng thái C)  
- Undo: thực hiện action ở index 2 → về trạng thái B
- Redo: thực hiện action ở index 3 → đến trạng thái D
```

### 6. Logic thực tế

Action ở index = 0 chỉ được lấy khi:
1. Có ít nhất 2 actions: `[A, B]`
2. `currentActionIndex = 0` (đang ở action A)
3. `canRedo()` = true (vì 0 < 2-1)
4. `getRedoActionName()` = `actionNames.get(1)` = B

## Kết Luận

### Điều kiện `-1` là cần thiết vì:
1. **Đảm bảo an toàn**: Tránh truy cập index ngoài bounds
2. **Logic chính xác**: Chỉ cho phép redo khi còn action phía sau
3. **Tương thích với `getRedoActionName()`**: Đảm bảo `currentActionIndex + 1` luôn hợp lệ

### Action index = 0:
- Không bao giờ được lấy bởi `getRedoActionName()`
- Đây là thiết kế đúng vì nó luôn là action hiện tại
- Chỉ được lấy bởi `getUndoActionName()` khi `currentActionIndex = 0`

### Tại sao `currentActionIndex + 1`:
1. **`currentActionIndex`** = trạng thái hiện tại của buffer
2. **Action để redo** = action cần thực hiện để đạt trạng thái tiếp theo
3. **Trạng thái tiếp theo** = trạng thái ở index `currentActionIndex + 1`
4. **Thiết kế nhất quán**: 
   - Undo: thực hiện action ở `currentActionIndex` để lùi về trước
   - Redo: thực hiện action ở `currentActionIndex + 1` để tiến về sau

## Test Cases Liên Quan

- Cần test các trường hợp: 1 action, 2 actions, nhiều actions
- Test undo/redo sequence để đảm bảo logic chính xác
- Test edge cases khi buffer rỗng hoặc chỉ có 1 ký tự

---
*Created: 30/07/2025*
*Related to: HistoryManager logic, canRedo(), getRedoActionName()*
