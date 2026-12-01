# Hệ thống Theme màu & Âm thanh (SV3 - Cao Thủy Trúc)

## 1. Bảng màu Console (`ThemeColor` trong `Renderer.h`)
- `BORDER_DEFAULT`: Trắng cơ bản cho khung lưới bàn cờ và viền hộp thông tin.
- `TITLE_ACCENT`: Vàng sáng nổi bật cho tiêu đề Menu chính và các nhãn nhấn mạnh.
- `GHOST_PIECE`: Xám tối giúp phân biệt rõ bóng rơi với khối gạch đang rơi.
- `GARBAGE_BLOCK`: Đỏ sáng cảnh báo dòng rác và thanh báo động trong chế độ 1v1.
- `INFO_HIGHLIGHT`: Xanh ngọc sáng cho các chỉ số `SCORE`, `LEVEL`, `LINES`.

## 2. Hiệu ứng âm thanh (`SoundManager` trong `Sound.h`)
- Sử dụng Windows API `Beep()` nhẹ, không yêu cầu thư viện liên kết ngoài khi biên dịch bằng MinGW `g++`.
- Hỗ trợ bật/tắt linh hoạt thông qua `SoundManager::setEnabled()` và `SoundManager::toggle()`.
- Tích hợp phản hồi âm thanh cho hai sự kiện trọng tâm:
  - **Ăn dòng (`playLineClear`)**: Tần số cao hơn khi người chơi đạt Tetris 4 dòng.
  - **Kết thúc trận (`playGameOver`)**: Chuỗi 2 nốt trầm báo hiệu Game Over.