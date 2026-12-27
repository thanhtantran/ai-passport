---
name: passport-develop
description: Triển khai hoặc mở rộng ứng dụng FoloToy AI Passport theo yêu cầu người dùng, tổ chức việc thực hiện, kiểm chứng và bàn giao kiểm thử trên thiết bị thật. Không dùng cho tư vấn thuần túy, chẩn đoán chỉ từ log hoặc phát hành.
---

<p align="right"><strong>Tiếng Việt</strong> · <a href="SKILL.md">English</a></p>

# Phát triển ứng dụng AI Passport

Quy trình này dùng để triển khai yêu cầu, không có nghĩa là được phép mở dự án khác. Lựa chọn rõ ràng của người dùng được ưu tiên hơn cách
làm mặc định của kỹ năng này. Dùng `git rev-parse --show-toplevel` để xác định không gian làm việc đích; các đường dẫn dưới đây đều
tương đối so với không gian làm việc đó, không phải thư mục cài đặt kỹ năng. Trước tiên đọc `AGENTS.md` và
`docs/development/ai-guide.vi.md`, rồi đọc tài liệu cần thiết theo định tuyến nhiệm vụ.
Trước tiên chạy `git status --short --branch`.

## Biến yêu cầu thành phần tăng dần hoạt động được

1. Xác định rõ hành vi cần có và cách nghiệm thu: tùy nhu cầu mà bao gồm trang, thao tác ba nút, dữ liệu lưu bền, kết nối mạng/
   âm thanh và trạng thái lỗi. Chỉ hỏi thêm những câu thực sự ảnh hưởng tới việc triển khai, nêu rõ các mặc định hợp lý. Không được
   tự ý thêm Wi-Fi, dịch vụ đám mây, dây nối mới hoặc phụ thuộc trả phí cho yêu cầu ngoại tuyến; không được đoán sự thật phần cứng còn thiếu.
2. Ứng dụng đã có thì tiếp tục trên nhánh đích của nó. Ứng dụng mới tạo `feature/*` từ nền tảng đã thống nhất, giữ nguyên công việc
   chưa commit. Không được chuyển nhánh, cất tạm, đặt lại hoặc ghi đè thay đổi của người khác để có điểm xuất phát sạch. Khi công việc
   chồng lấn hoặc chưa rõ chọn nhánh nào thì giải quyết với người dùng trước. Chưa được phép thì không commit, push hay phát hành.
3. Xem các nhánh ví dụ liên quan và `docs/reference/README.vi.md`. Chỉ rút ra mẫu cần thiết,
   không chép nguyên nhánh cũng như BSP/cấu hình cũ. Tuân theo quy tắc bắt buộc thiết kế lại giao diện trong hướng dẫn AI: ứng dụng
   phái sinh phải có trang và tương tác riêng, không được dùng menu kiểm thử demo hiện tại, các trang hoặc
   vỏ giao diện; đổi tên, đổi màu không tính là thiết kế lại. Có thể tái sử dụng API của BSP và logic độc lập, đừng
   viết lại trình điều khiển chỉ để đổi giao diện.
4. Triển khai hành vi hoàn chỉnh nhỏ nhất, thêm kiểm thử cho logic thuần. Trạng thái và tác vụ ứng dụng đặt ở `main`, tái sử dụng
   BSP. Thực hiện các quy tắc hiện có về khóa LVGL, callback, dọn dẹp khi thoát, RAM và phân vùng có thể cấu hình; chỉ khi yêu cầu
   liên quan mới đọc hướng dẫn phông chữ tiếng Trung hoặc cấu hình mạng Wi-Fi.
5. Trong lúc sửa chạy kiểm thử có mục tiêu, trước bàn giao chạy đủ cổng kiểm tra của kho mã. Sửa các lỗi do thay đổi lần này gây ra,
   không che kiểm tra, không biến lỗi không liên quan thành việc của nhiệm vụ hiện tại. Trở ngại môi trường phải kèm bằng chứng và bước tiếp theo khả thi.

## Dùng quy trình chuyên biệt khi cần

Khi các kỹ năng dưới đây đã được cài đặt thì dùng theo từng giai đoạn; nếu chưa cài thì đọc tài liệu kho mã tương ứng và thực hiện quy trình cùng phạm vi.
Không được tuyên bố đã gọi kỹ năng mà agent hiện tại không có.

| Tình huống | Kỹ năng | Lối vào tài liệu dự phòng của kho mã |
| --- | --- | --- |
| Toolchain thiếu hoặc bất thường | `passport-setup` | `docs/development/engineering/environment-setup.vi.md` |
| Kiểm chứng và đóng gói firmware | `passport-build` | `docs/development/engineering/build-and-test.vi.md` |
| Người dùng đồng ý kiểm thử trên thiết bị thật | `passport-device-test` | quy trình bàn giao thiết bị thật trong `docs/development/ai-guide.vi.md` |
| Lỗi vận hành hoặc crash | `passport-debug` | nội dung xử lý sự cố trong `docs/hardware-design/AI_HARDWARE_DEVELOPMENT_GUIDE.vi.md` |

## Bàn giao và tiếp tục phát triển

Báo cáo hành vi đã triển khai, kiểm chứng thực tế, các mục chưa kiểm chứng và bước tiếp theo. Mô tả các trang đã thiết kế lại và tương tác nút bấm,
kiểm tra luồng khởi động và điều hướng không còn vào giao diện kiểm thử gốc, rồi mới được tuyên bố ứng dụng hoàn thành. Với nhiệm vụ nhiều giai đoạn, lưu một điểm kiểm tra ngắn gọn trong ghi chú sẵn có của ứng dụng:
yêu cầu đã xác nhận, việc đã xong/còn tồn đọng, nhận dạng bản build chính xác và kết quả trên thiết bị.
Khi thực sự cần thêm tài liệu Markdown được duy trì, tạo cặp tài liệu tiếng Anh/tiếng Việt dưới `docs/`; không được lưu
bí mật hoặc log chưa làm sạch. Không tạo cả một bộ tài liệu tiến độ cho thay đổi nhỏ.

Sau mỗi lần hoàn tất triển khai yêu cầu firmware, theo `docs/development/ai-guide.vi.md` chủ động mời
kiểm thử thiết bị thật. Biên dịch xong hoặc USB đã kết nối không có nghĩa là được phép nạp. Khi công việc còn lại cần quyền hạn mới,
dừng lại chờ người dùng quyết định, không tự động chuyển sang phát hành.

Báo cáo riêng `Build`, `Host tests`, `Device tests` và `Unverified`.
Công việc chỉ sửa tài liệu không cần nạp firmware không liên quan vào thiết bị.
