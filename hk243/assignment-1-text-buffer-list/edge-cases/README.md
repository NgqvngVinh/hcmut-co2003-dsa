# Edge Cases Collection - TextBuffer Assignment v1.2

## Mục Lục

### 1. [Undo Cursor Position với deleteAllOccurrences](./Undo_Cursor_Position_Edge_Case.md)
- **Vấn đề**: Cursor position > buffer.size() sau undo operations
- **Nguyên nhân**: deleteAllOccurrences không được track nhưng thay đổi buffer
- **Giải pháp**: Tuân thủ assignment - luôn restore cursor từ history
- **Test cases**: 94, 95

### 2. [Redo Logic Index Edge Case](./Redo_Logic_Index_Edge_Case.md)
- **Vấn đề**: Logic của `canRedo()` và `getRedoActionName()` với `currentActionIndex`
- **Thắc mắc**: Tại sao check `actionNames.size() - 1` thay vì `actionNames.size()`?
- **Phân tích**: Action index = 0 không bao giờ được lấy bởi `getRedoActionName()`
- **Kết luận**: Logic đúng để đảm bảo an toàn và chính xác

### 3. [Placeholder for Future Edge Cases]
- Chờ phát hiện thêm edge cases khác...

## Quy Tắc Ghi Nhận Edge Cases

1. **Mô tả rõ scenario gây ra edge case**
2. **Phân tích theo yêu cầu assignment**
3. **Liệt kê các giải pháp đã thử (đúng/sai)**
4. **Đưa ra giải pháp cuối cùng với lý do**
5. **Ghi nhận test cases liên quan**

## Nguyên Tắc Ưu Tiên

1. **Assignment requirements > Logic thông thường**
2. **Test cases có thể sai nếu vi phạm assignment**
3. **Đọc kỹ changelog và notes trong assignment**
4. **Kiểm tra Example cases để hiểu intent**

---
*Last updated: 30/07/2025*
