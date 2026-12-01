# Changelog – Tetris OOP Console (UIT-Nhom11)

## [v1.1] - Refactor & Polish
### Core (SV1 - Trần Minh Tuấn)
- Chuẩn hóa hằng số tọa độ spawn (`SPAWN_X`, `SPAWN_Y`) trong `Game.h`.
- Bổ sung kiểm tra an toàn biên khi khởi tạo khối ngẫu nhiên.
- Hoàn thiện chú thích kỹ thuật cho các hàm xử lý bàn cờ (`canMove`, `lockBlock`, `clearLines`).
- Cập nhật tài liệu `README.md` và bổ sung `CHANGELOG.md`.

## [v1.0] - Initial Release
- Hoàn thiện chế độ chơi đơn (1P Solo) lưu điểm cao và đối kháng 2 người (1v1 Versus) trên Console Windows.
- Xây dựng hệ thống 7 khối đa hình kế thừa từ lớp cơ sở `Blocks`.
- Hỗ trợ Wall Kick, Ghost Piece, Hold Block, DAS/ARR, Lock Delay và cơ chế ném/triệt tiêu dòng rác.