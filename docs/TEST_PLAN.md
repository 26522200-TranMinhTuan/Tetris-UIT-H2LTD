# Kế hoạch Kiểm thử Giao diện & Chế độ chơi (SV4 - Nguyễn Bảo Huy)

## 1. Kiểm thử Menu & Điều hướng
- [x] Di chuyển mục chọn bằng `[W/S]` và `[UP/DOWN]`, xác nhận bằng `[ENTER]`.
- [x] Hiển thị đúng `1P HIGH SCORE` đọc từ `highscore.txt` khi khởi động lại game.
- [x] Nhấn `[P]` tạm dừng / tiếp tục trận đấu và `[ESC]` quay về Menu không bị kẹt phím.

## 2. Kiểm thử Chế độ 1P Solo
- [x] Khung bàn cờ `25x14`, `NEXT`, `HOLD`, `STATS` hiển thị rõ nét, không nhấp nháy.
- [x] Bóng rơi (Ghost Piece) bám đúng đáy va chạm; Hard Drop (`SPACE`) khóa khối tức thì.
- [x] Ăn 1–4 dòng cập nhật đúng `SCORE`, `LINES`, `LEVEL` và tự lưu kỷ lục mới khi Game Over.

## 3. Kiểm thử Chế độ 1v1 Versus & Dòng rác
- [x] Hai người chơi điều khiển độc lập (`A/D/W/S/SPACE/C` và `Left/Right/Up/Down/ENTER/M`) không xung đột phím.
- [x] Ăn từ 2 dòng trở lên đẩy đúng số dòng rác vào hàng chờ `pendingGarbage` của đối thủ và hiện cột cảnh báo `!`.
- [x] Cơ chế triệt tiêu rác (Garbage Cancellation) trừ trực tiếp vào `pendingGarbage` trước khi gửi phần dư sang đối thủ.
- [x] Hiển thị đúng màn hình thắng/thua/hòa (`drawResultBanner`) khi một trong hai bàn cờ chạm đỉnh.