# Kiến trúc OOP – Hệ thống khối `Blocks` (SV2)

## 1. Cây kế thừa đa hình (Polymorphism)
- **Lớp cơ sở trừu tượng:** `Blocks`
  - Quản lý tọa độ `(x, y)`, trạng thái xoay và ma trận hình dạng `4x4`.
  - Định nghĩa giao diện ảo cho phép `Game` thao tác đồng nhất qua con trỏ lớp cha `Blocks*` (hoặc `std::unique_ptr<Blocks>`).
- **7 lớp dẫn xuất:** `BlockI`, `BlockO`, `BlockT`, `BlockS`, `BlockZ`, `BlockJ`, `BlockL`.
  - Mỗi lớp cài đặt lại (`override`) hình dạng ma trận khởi tạo, tâm xoay và mã màu đặc trưng.

## 2. Cơ chế hỗ trợ người chơi
- **Wall Kick:** Khi xoay sát tường hoặc sát gạch đã khóa, hệ thống thử lần lượt các độ lệch ngang `{0, -1, 1, -2, 2}` trước khi hủy thao tác xoay.
- **Ghost Piece:** Sao chép tọa độ khối hiện tại và hạ dần theo trục `Y` cho đến điểm va chạm đầu tiên để hiển thị bóng rơi.
- **Hold Block:** Cho phép cất 1 khối dự phòng và hoán đổi tối đa 1 lần cho mỗi lượt khóa khối.