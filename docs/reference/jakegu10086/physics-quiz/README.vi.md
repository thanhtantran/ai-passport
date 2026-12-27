<p align="right">
  <a href="README.md">English</a> · <strong>Tiếng Việt</strong>
</p>

# Vượt ải vật lý

Bài luyện vật lý bỏ túi cho AI Passport: mỗi vòng 10 câu ngẫu nhiên, ba phím, nộp bài chấm ngay, mỗi câu kèm phân tích một câu.

## Thông tin phát hành

- **Tiêu đề**: Vượt ải vật lý
- **Giới thiệu**: Biến AI Passport thành máy luyện vật lý bỏ túi. Mỗi vòng bốc ngẫu nhiên 10
  trong 60 câu, dùng phím lên/xuống chọn đáp án, nhấn OK chấm điểm; mỗi câu cho ngay đúng sai và một câu phân tích, kết thúc vòng
  hiển thị điểm và tỷ lệ đúng. Câu hỏi phủ cơ học, điện học, quang học, nhiệt học và âm học, giữa giờ hoặc trên đường đi làm lướt một
  vòng, xem trực giác vật lý còn chuẩn không.
- **Dự án cộng đồng**: `community-f72107a3` (dự án `2642`, sửa đổi `6635`).
- **Ảnh bìa**: `cover.jpg`, JPEG, 1680 × 2240 (3:4). Chỉ ghi như metadata phát hành, trong kho mã không lưu ảnh.

## Chức năng

- **Vào thẳng khi bật**: không có menu khởi động, trang chủ hiển thị ngay "Mỗi vòng 10 câu" và số câu kho đề hiện tại "Kho đề 60 câu".
- **Bốc ngẫu nhiên**: mỗi vòng bốc 10 câu không trùng từ kho đề 60 câu, xáo lại mỗi vòng.
- **Chấm ngay**: sau khi nộp phán ngay lựa chọn đã chọn; trả lời sai sẽ đánh dấu đáp án đúng.
- **Phân tích một câu**: mỗi câu đều có phân tích ngắn, trả lời sai vẫn học được điều gì, không chỉ mất một điểm.
- **Kết quả vòng này**: hiển thị số câu đúng (điểm tối đa 10), tỷ lệ đúng phần trăm và một câu nhận xét.
- **Hiển thị pin**: trang chủ hiển thị phần trăm pin đọc từ đồng hồ điện đo của bo mạch.
- **Hoàn toàn ngoại tuyến**: kho đề và phông tiếng Trung đều biên dịch vào Flash, không cần nối mạng hay cấu hình mạng.

## Tương tác

- **Trang chủ — OK**: bắt đầu một vòng.
- **Trang trả lời — Lên / Xuống**: di chuyển tô sáng trong bốn lựa chọn.
- **Trang trả lời — OK**: nộp lựa chọn hiện tại, chuyển sang khung chấm điểm và phân tích.
- **Khung phân tích — OK**: vào câu tiếp; sau câu thứ 10 vào trang kết quả.
- **Trang kết quả — OK**: chơi thêm một vòng.
- **Nhấn giữ OK (bất kỳ giao diện nào trừ trang chủ)**: quay về trang chủ.

## Kiểm chứng

- **Build**: PASS — ảnh hợp nhất 850.912 byte, ghi từ `0x0`; kiểm tra bố cục firmware và kiểm tra lưu trữ đều đạt. Cổng chính thức
  `tools/validate.sh --firmware` không chạy được trên môi trường build của máy này (Git Bash/MSYS) (ESP-IDF từ chối môi trường MSYS), nên thay bằng
  tự chạy riêng build, `merge-bin`, `verify_firmware.py` và `archive_firmware.py`, tất cả đều đạt.
- **Host test**: PASS — `tests/test_quiz_model.c` bao phủ tính toàn vẹn kho đề, cả bốn lựa chọn A/B/C/D từng được đặt làm đáp án
  đúng, bốc đề không trùng và cùng hạt giống cho kết quả xác định, vòng tròn lựa chọn, chấm điểm, kết thúc vòng và làm tròn tỷ lệ đúng.
- **Kiểm thử thiết bị thật**: PASS — nạp vào ESP32-C3 AI Passport (8 MB Flash, màn 240 × 320); log khởi động cho thấy
  panel hiển thị, LVGL, ADC ba phím, codec âm thanh I²C cùng đồng hồ điện, khởi tạo pin đều bình thường, không có panic hay vòng lặp khởi động lại. Hiển thị màn
  hình, luồng phím và hiển thị pin của firmware 40 câu phiên bản trước đã được xác nhận trên thiết bị thật.
- **Chưa kiểm chứng**: âm thanh (ứng dụng này không có âm), Bluetooth, Wi-Fi, ngủ sâu và ổn định lâu dài; bản 60 câu xác nhận khởi động bình thường, nhưng chưa đi lại toàn bộ luồng UI trên thiết bị thật.

## Mã nguồn

Khi phát hành chưa điền địa chỉ mã nguồn công khai. Bản cài đặt nằm ở nhánh cục bộ
`feature/physics-quiz` của kho mã AI Passport (`main/app_physics.c`, `main/quiz_model.c`,
`main/quiz_bank.c`, cùng tập con phông bitmap CJK sinh ra trong `assets/fonts/`).

## Ghi chú

- Giao diện là tiếng Trung giản thể; phông bitmap 16 px và 22 px là tập con làm từ Noto Sans SC theo chuỗi ký tự thực tế của ứng dụng.
- Kho đề tổng 60 câu trắc nghiệm một lựa chọn, phủ cơ học, điện học, quang học, nhiệt học và âm học; `QUIZ_BANK_MAX` dự trữ đến 96 câu.
- Một câu cơ học được viết lại sau rà soát, làm rõ hướng chuyển động, để kết quả hợp lực 14 N không còn mơ hồ.
