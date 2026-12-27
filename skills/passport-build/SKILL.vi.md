---
name: passport-build
description: Kiểm chứng và đóng gói firmware FoloToy AI Passport, bàn giao ảnh hợp nhất đã kiểm chứng cùng tài nguyên gỡ lỗi khớp. Dùng cho yêu cầu build, kiểm thử và đóng gói firmware; không thực hiện nạp, commit hay phát hành.
---

<p align="right"><strong>Tiếng Việt</strong> · <a href="SKILL.md">English</a></p>

# Build và đóng gói firmware

Xác định không gian làm việc đích, chạy `git status --short --branch`, đọc `AGENTS.md`,
`docs/development/engineering/build-and-test.vi.md` và
`docs/development/engineering/firmware-layout.vi.md` của nó. Các lệnh dưới đây đều chạy tại thư mục gốc
của không gian làm việc đó, không đoán đường dẫn IDF riêng của lập trình viên.

## Build cấu hình người dùng yêu cầu

1. Xác nhận ESP-IDF 5.5.3 đã được kích hoạt. Khi thiếu, dùng `passport-setup` nếu có, hoặc
   hướng dẫn môi trường tương ứng. Nhận quyền mạng/hệ thống cần thiết, không vượt qua phê duyệt.
2. Đối chiếu defaults, phụ thuộc và phân vùng đã theo dõi xem có khớp ứng dụng của người dùng không. Cổng kiểm tra sinh cấu hình cách ly từ
   `sdkconfig.defaults`, không dùng `sdkconfig` ở thư mục gốc bị bỏ qua.
   Khi người dùng cần mang thiết lập riêng cục bộ vào firmware, giải quyết rõ ràng khác biệt, không âm thầm ghi đè cấu hình hoặc
   build một phiên bản khác.
3. Trong lúc lặp chạy kiểm tra nhỏ nhất liên quan, trước khi bàn giao cuối chạy `./tools/validate.sh`. Tái sử dụng cổng kiểm tra
   hiện có, không tạo quy trình build mới. Cho phép phân vùng tùy chỉnh hợp lệ. Chỉ kiểm tra build có thể chạy
   `./tools/validate.sh --firmware`, và nêu rõ trong báo cáo các host test chưa chạy.
4. Thất bại lần này không chứng minh các file cũ còn lại trong `build/` vẫn hợp lệ. Sửa lỗi trong phạm vi hoặc báo
   trở ngại, không được nộp sản phẩm cũ thay cho kết quả của lần build thất bại.

## Xác định chính xác sản phẩm bàn giao

Cổng kiểm tra giữ `build/FoloToy-AI-Passport-full.bin`, và lưu trữ theo hàm băm nội dung tại
`build/firmware/<full-bin-sha256>/`. Trước khi bàn giao chạy:

```text
python3 tools/archive_firmware.py verify <archive-directory>
```

Báo cáo đường dẫn lưu trữ thực tế, hàm băm của ảnh đầy đủ, và danh tính ELF khớp trong `manifest.json`.
Bản lưu trữ giữ ELF, MAP, ảnh hợp nhất, ảnh ứng dụng, bootloader, bảng phân vùng và `flash_args`.
Ảnh phân vùng tùy chỉnh thêm không được lưu riêng, khi cần nạp từng phần phải lấy riêng. Lưu trữ lặp cùng firmware
theo hướng dẫn build sẽ tái sử dụng MAP đã kiểm chứng đầu tiên. Không được lấy ELF biên dịch lại sau đó thay thế, nhất là bản build có
thay đổi chưa commit. Hàm băm dùng để liên kết sản phẩm, không có nghĩa kiểm chứng
phần cứng đã đạt, cũng không có nghĩa đã xác minh danh tính tin cậy của nhà cung cấp.

Bàn giao `full.bin` hợp nhất đã kiểm chứng, được nạp từ `0x0`, không được ghi file `.bin` ứng dụng đơn lẻ vào
địa chỉ đó. Nêu rõ việc nạp hợp nhất có thể đặt lại dữ liệu; muốn giữ thiết lập có thể cần quy trình nạp từng phần tương thích
theo quy chuẩn phân vùng. Không cần sao lưu firmware gốc không có nghĩa là được phép xóa toàn bộ chip.

Không được commit các file nhị phân và gói gỡ lỗi được sinh ra. Firmware/ELF có thể chứa bí mật nhúng trong ứng dụng; trước khi kiểm tra nội dung và
nhận quyền, không tải lên file gỡ lỗi hoặc sản phẩm phát hành.

## Báo cáo

Báo cáo riêng `Build`, `Host tests`, `Device tests`, `Unverified`, liệt kê thực tế
các kiểm tra và khác biệt cấu hình. Sau khi hoàn tất sửa firmware theo hướng dẫn AI mời kiểm thử trên thiết bị thật. Chỉ build/đóng gói
không cấp quyền nạp qua USB, ghi Git hay phát hành.
