---
name: passport-device-test
description: Cung cấp quy trình phát hiện thiết bị, nạp firmware và quan sát cổng nối tiếp có giới hạn cho việc nạp và nghiệm thu thiết bị thật FoloToy AI Passport đã được phép. Dùng cho yêu cầu kiểm thử thiết bị thật hoặc nạp rõ ràng, không tự chạy chỉ vì build thành công.
---

<p align="right"><strong>Tiếng Việt</strong> · <a href="SKILL.md">English</a></p>

# Nạp firmware và kiểm thử thiết bị thật

Xác định không gian làm việc của người dùng, đọc quy trình bàn giao thiết bị thật trong `AGENTS.md`, `docs/development/ai-guide.vi.md`,
và chính sách nạp/dữ liệu trong `docs/development/engineering/firmware-layout.vi.md`.
Dùng danh sách nghiệm thu phần cứng liên quan đến thay đổi, không yêu cầu kiểm tra toàn bộ ngoại vi mỗi lần.

## Xác nhận quyền truy cập, sản phẩm và sự cho phép

1. Dùng công cụ liệt kê của nền tảng để phát hiện cổng ở chế độ chỉ đọc; Python của IDF khi đã kích hoạt có thể chạy
   `python -m serial.tools.list_ports -v`. Không mở/đặt lại cổng bất kỳ, không giả định
   cổng đầu tiên là thiết bị đích. Nhiều thiết bị hoặc không chắc chắn thì phải xác nhận với người dùng.
2. Khi chưa phát hiện thiết bị, nhắc bật nguồn rồi dùng cáp hỗ trợ truyền dữ liệu nối vào USB máy tính, sau khi người dùng
   xác nhận đã kết nối thì kiểm tra lại. Khi từ xa/máy ảo/WSL không có quyền truy cập, nêu rõ không truy cập được,
   không khẳng định thiết bị vật lý chưa cắm cáp; khi cần thì cung cấp các bước để người dùng thao tác trên máy của họ.
3. Liên kết thiết bị đích với firmware đã kiểm chứng chính xác và yêu cầu giữ dữ liệu của người dùng. Bản lưu trữ của cổng kiểm tra
   dùng `python3 tools/archive_firmware.py verify <archive-directory>`,
   đối chiếu hàm băm ảnh được chọn với danh mục. Các bản build khác cần bằng chứng tương đương về mục tiêu/phân vùng, không giả định
   bất kỳ `.bin` nào cũng là ảnh hợp nhất.
4. Trước khi ghi xác nhận cổng cụ thể, firmware, phạm vi ghi/ảnh hưởng dữ liệu và quyền nạp lần này. Khi đã có sự cho phép rõ ràng
   bao trùm các sự thật này thì không cần hỏi lại. Yêu cầu chỉ build, sự chấp thuận cho phiên bản khác, thiết bị đã
   kết nối hay quyền phát hành đều không đủ.

## Chỉ ghi nội dung người dùng đồng ý

Khi người dùng đồng ý nạp lại toàn bộ, dùng toolchain đã kích hoạt và cổng đã xác nhận, ghi ảnh hợp nhất đã kiểm chứng
từ `0x0`. Dùng trợ giúp của esptool đã cài để xác nhận cú pháp và tham số lệnh; ảnh ứng dụng đơn lẻ không được
ghi vào `0x0`.

Khi cần giữ thiết lập, không mù quáng ghi ảnh hợp nhất: xác nhận phân vùng tương thích, ghi ảnh từng phần đã
kiểm chứng theo offset cấu hình thực tế. Thiếu bằng chứng hoặc sản phẩm khớp thì dừng lại bổ sung. Không dùng lệnh
"biên dịch lại và nạp" có thể âm thầm thay đổi sản phẩm vừa được phê duyệt. Coi `flash_args` là dữ liệu, không thực thi như script shell.
Xóa toàn bộ chip là một lựa chọn phá hủy riêng, không phải phương án sửa chữa mặc định; sao lưu firmware gốc không phải điều kiện tiên quyết.

Khi kết nối/ghi thất bại, ghi nhận lỗi, kiểm tra quyền truy cập, cổng bị chiếm, cáp dữ liệu và trạng thái khởi động. Chỉ thử lại sau khi đã có
sửa chữa liên quan, và mục tiêu cùng phạm vi vẫn được phê duyệt. Không lặp vô hạn, không giết tiến trình không liên quan, hoặc
thay đổi quyền hệ thống hay xóa Flash khi chưa có quyền hạn mới.

## Quan sát và ghi nhận

Sau khi được phép nạp, thu thập log khởi động có giới hạn thời gian, dùng ELF khớp để giải mã; nếu mở monitor
sẽ đặt lại thiết bị thì phải nêu rõ. Nhờ người dùng thao tác chức năng lần này và phản hồi kết quả nhìn thấy/nghe thấy. Ghi lại danh tính ảnh,
thao tác kiểm thử, kết quả và cách tái hiện lỗi. Dừng monitor trước khi trả lại cổng; log thô chỉ giữ cục bộ,
làm sạch trước khi chia sẻ. Khi có `passport-debug`, chuyển crash sang quy trình đó xử lý.

Nạp thành công và log bình thường không chứng minh màn hình, chất lượng âm thanh, nút bấm, tần số vô tuyến hay dòng ngủ đúng. Báo cáo riêng
`Build`, `Host tests`, `Device tests` và `Unverified`, chỉ báo PASS cho kiểm tra thực sự quan sát được. Khi người dùng từ chối hoặc không truy cập được thiết bị thì báo NOT RUN và bàn giao các bước cần kiểm thử. Quy trình này
không ngầm có nghĩa là được commit, push hay phát hành.
