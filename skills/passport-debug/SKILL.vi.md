---
name: passport-debug
description: Chẩn đoán lỗi runtime firmware FoloToy AI Passport dựa trên log và các hiện tượng như khởi động lại, lỗi stack, watchdog, chữ trắng, màn hình đen hoặc không có âm thanh. Chỉ sửa chữa khi người dùng yêu cầu; không dùng cho vấn đề cài đặt toolchain.
---

<p align="right"><strong>Tiếng Việt</strong> · <a href="SKILL.md">English</a></p>

# Chẩn đoán lỗi firmware

Xác định không gian làm việc bị ảnh hưởng, đọc `AGENTS.md`, trước tiên chạy `git status --short --branch`.
Làm rõ người dùng muốn giải thích hay sửa chữa: chẩn đoán không cấp quyền sửa, build lại, nạp hay push.
Log có thể đến từ một firmware khác, không gian làm việc hiện tại không tự động tương ứng với mã nguồn tương ứng.

## Thiết lập bằng chứng

- Ghi lại hiện tượng, thao tác người dùng có thể tái hiện, lỗi liên quan sớm nhất, loại đặt lại/ngoại lệ, tác vụ, phiên bản firmware
  và ELF SHA trong log. Chỉ yêu cầu thông tin còn thiếu làm thay đổi kết luận, không yêu cầu thông tin xác thực, nội dung QR
  của thiết bị hoặc toàn bộ thông tin môi trường riêng.
- Phân biệt sự thật quan sát được, nguyên nhân có thể và phỏng đoán chờ kiểm chứng. Con trỏ stack vượt ra ngoài biên ngăn xếp tác vụ do log cung cấp
  là bằng chứng trực tiếp của lỗi stack; hàm cấp phát/gọi chính xác vẫn cần ký hiệu khớp.
- Khi phân tích mã ứng dụng hiện tại hãy đọc header và bản cài đặt liên quan. Tra cứu hiện tượng trong
  `docs/hardware-design/AI_HARDWARE_DEVELOPMENT_GUIDE.vi.md`, không áp dụng chân hoặc giả định
  của bo phát triển ESP32 thông dụng.

## Khớp ký hiệu trước, rồi giải mã địa chỉ

Với bản build được cổng kiểm tra giữ lại, chạy
`python3 tools/archive_firmware.py verify <archive-directory>` để kiểm chứng bản lưu trữ,
so sánh danh tính ELF của log crash/khởi động với `app_elf_sha256` trong danh mục. Hàm băm bị cắt phải
khớp duy nhất với một ứng viên; khi có mơ hồ phải yêu cầu danh tính đầy đủ. Các bản build khác phải lấy được ELF đã tạo ra ảnh
được nạp và bằng chứng về danh tính. File biên dịch lại từ phiên bản Git gần đây hoặc biên dịch lại sau đó không được thay thế.

Chỉ sau khi khớp mới dùng
`riscv32-esp-elf-addr2line -pfiaC -e <matching.elf> <addresses>` của toolchain đã kích hoạt để giải mã PC ngoại lệ,
địa chỉ trả về và khung gọi đáng tin cậy. Các con số trong stack thô không phải tất cả đều là địa chỉ trả về. Khi thiếu ký hiệu, nêu rõ chỉ từ
log có thể xác nhận được gì, và yêu cầu sản phẩm khớp; không bịa file/dòng mã nguồn, không lấy bản biên dịch lại của mã nguồn hiện tại
thay cho firmware cũ.

## Thu hẹp nguyên nhân

Kiểm tra theo đường dẫn liên quan: ngăn xếp tác vụ/bộ đệm cục bộ và độ sâu gọi, lỗi cấp phát và khối heap liền mạch
lớn nhất còn dùng được, luồng giao diện/phông chữ/kiểu, khởi tạo ngoại vi, hoặc tác vụ/callback còn sống sau khi trang thoát. Với vấn đề
tiếng Trung đọc `docs/development/engineering/lvgl-chinese-fonts.vi.md`. Không được
che ký tự thiếu bằng ký tự thay thế, không tắt watchdog/bảo vệ stack, cũng không mù quáng tăng mọi bộ đệm/ngăn xếp tác vụ
khi chưa đánh giá ngân sách bộ nhớ không có PSRAM.

Khi chỉ chẩn đoán, việc thêm probe, biên dịch lại hoặc thử nghiệm phần cứng là bước tiếp theo được đề xuất, không có nghĩa đã được phép sửa.
Sau khi người dùng yêu cầu sửa chữa, thực hiện thay đổi nhỏ nhất có bằng chứng, thêm kiểm thử hồi quy, build theo quy trình bình thường và bàn giao
kiểm thử thiết bị thật. Phân biệt kết quả mô phỏng/host test với kết quả phần cứng thật.

## Đưa ra kết luận có thể hành động

Nêu rõ lỗi đã quan sát, nguyên nhân có bằng chứng và mức độ tin cậy, các điểm chưa biết, và kiểm tra tối thiểu tiếp theo hoặc
bản sửa chữa đã được phép. Sau khi thực sự sửa chữa, báo cáo riêng `Build`, `Host tests`, `Device tests` và
`Unverified`. Dừng lại khi tiến độ cần firmware thật, quyền truy cập thiết bị hoặc quyết định mới từ người dùng, không sửa mã không liên quan,
không lặp lại các thử nghiệm không mang thông tin mới.
