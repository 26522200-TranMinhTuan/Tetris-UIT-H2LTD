"Tetris UIT-H2LTD" 

## Danh sách thành viên
- Trần Minh Tuấn (265222200)
- Nguyễn Thành Luân (26521164)
- Cao Thủy Trúc (26522140)
- Nguyễn Bảo Huy (26520716) 
- Nguyễn Tất Bảo Doanh (26520326)

## Kiến trúc OOP & Tính năng

### Lõi bàn cờ & Hệ thống tính điểm (Core)
- Quản lý trạng thái độc lập cho từng người chơi qua cấu trúc `PlayerState` với lưới bàn cờ `25x14`.
- Kiểm tra va chạm biên/khối qua `canMove()`, cố định khối bằng `lockBlock()` và dồn hàng bằng `clearLines()`.
- Bảng điểm theo số dòng ăn cùng lúc: 1 dòng (`100`), 2 dòng (`300`), 3 dòng (`500`), 4 dòng Tetris (`800`) nhân hệ số Level.

### Hệ thống khối đa hình & Cơ chế xoay (OOP Blocks)
- Áp dụng lập trình hướng đối tượng với lớp cơ sở trừu tượng `Blocks` và 7 lớp dẫn xuất (`I, O, T, S, Z, J, L`).
- Hỗ trợ xoay khối đa hình kèm thuật toán **Wall Kick** (đẩy tường `{0, -1, 1, -2, 2}`), bóng rơi **Ghost Piece** và giữ khối **Hold Block**.
