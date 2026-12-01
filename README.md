"# Tetris UIT-H2LTD" 

## Kiến trúc OOP & Tính năng

### Hệ thống khối đa hình & Cơ chế xoay (OOP Blocks)
- Áp dụng lập trình hướng đối tượng với lớp cơ sở trừu tượng `Blocks` và 7 lớp dẫn xuất (`I, O, T, S, Z, J, L`).
- Hỗ trợ xoay khối đa hình kèm thuật toán **Wall Kick** (đẩy tường `{0, -1, 1, -2, 2}`), bóng rơi **Ghost Piece** và giữ khối **Hold Block**.