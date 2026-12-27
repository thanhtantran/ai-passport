---
name: passport-setup
description: Chuẩn bị hoặc chẩn đoán môi trường phát triển ESP-IDF cục bộ khi dùng FoloToy AI Passport lần đầu, thiếu công cụ, hoặc kích hoạt toolchain và chuẩn bị phụ thuộc thất bại. Không dùng cho crash runtime của firmware.
---

<p align="right"><strong>Tiếng Việt</strong> · <a href="SKILL.md">English</a></p>

# Chuẩn bị môi trường phát triển

Xác định không gian làm việc đích, đọc `AGENTS.md` và
`docs/development/engineering/environment-setup.vi.md` của nó. Mọi đường dẫn trong văn bản đều tương đối
so với không gian làm việc đó. Giữ nguyên hệ điều hành, đường dẫn cài đặt, proxy và công cụ sẵn có mà người dùng đã chọn, không thay thế bản cài ESP-IDF
của phiên bản khác.

## Kiểm tra trước, rồi mới sửa

- Chạy `git status --short --branch`; nhận diện hệ điều hành, kiến trúc, shell, và môi trường thực thi như máy cục bộ,
  WSL, máy ảo, container hoặc agent từ xa.
- Kiểm tra `idf.py --version` hiện tại và bản cài được chọn. Shell chưa kích hoạt không có nghĩa là cần cài lại
  toolchain; nếu có ESP-IDF 5.5.3 thì ưu tiên kích hoạt ngay trong shell hiện tại.
- Trước khi tải xuống, kiểm tra phụ thuộc build và khóa phụ thuộc; không in toàn bộ biến môi trường hoặc cấu hình xác thực.
- Khi liên quan tới yêu cầu, chỉ đọc liệt kê USB/cổng nối tiếp mà không mở cổng. Sẵn sàng biên dịch và truy cập được thiết bị
  vật lý của người dùng là hai trạng thái khác nhau.

## Chỉ sửa những vấn đề có bằng chứng

Tuân theo hướng dẫn môi trường cho nền tảng và tuyến tải xuống tương ứng. Nêu rõ việc cài đặt hoặc sửa cấu hình dự định thực hiện; trước khi cài gói
hệ thống, kết nối mạng, chuyển tiếp USB, sửa nhóm người dùng hoặc ghi ra thư mục ngoài không gian làm việc, phải được phê duyệt theo yêu cầu của môi trường hiện tại.
Không được vô hiệu hóa kiểm tra TLS, chống vi rút hay các kiểm soát an toàn khác để cài đặt thành công.

Không được coi các phương án khôi phục phá hủy, xóa bộ nhớ đệm công cụ/không gian làm việc, sửa cấu hình Git/shell toàn cục là
bước thường lệ. Giữ lại bản cài dở dang và bản cài sẵn có của người dùng; khi việc sửa chữa cần xóa hoặc thay thế nội dung quan trọng,
xác định chính xác đối tượng rồi hỏi trước. Sau khi thử lại, xem bằng chứng mới, không lặp vô hạn cùng một thao tác thất bại.
Khi tiến độ cần quyền hạn hoặc người dùng lựa chọn, dừng thao tác đó, nêu trở ngại và tiếp tục các kiểm tra an toàn có thể làm độc lập.

Trước khi sinh cấu hình, xác nhận môi trường được chọn báo ESP-IDF 5.5.3. Giữ nguyên các sửa đổi `sdkconfig`
và phân vùng có chủ đích. Windows gốc dùng terminal ESP-IDF mà tài liệu chỉ định; cổng shell của kho mã
còn cần một môi trường shell tương thích. Không được dùng lệnh POSIX như lệnh PowerShell, cũng không được khẳng định
WSL mặc nhiên truy cập được USB.

## Kiểm chứng và bàn giao

Khi người dùng yêu cầu chuẩn bị môi trường và build, chạy cổng kiểm tra hiện có trong môi trường đã kích hoạt, ưu tiên build cách ly,
thay vì đặt lại cấu hình người dùng. Yêu cầu chỉ chẩn đoán thì chỉ báo nguyên nhân và gợi ý sửa chữa, không cài đặt hay thay đổi cấu hình.
Quy trình này không ngầm có nghĩa là được phép nạp firmware.

Báo cáo hệ điều hành/shell thực tế, phiên bản IDF, tình trạng sẵn sàng build, trạng thái truy cập USB và thao tác còn chờ người dùng.
Khi liệt kê được nhưng không phát hiện thiết bị, nhắc bật nguồn trước rồi dùng cáp hỗ trợ truyền dữ liệu nối vào USB của máy tính;
khi môi trường không truy cập được USB cục bộ thì phải nêu rõ giới hạn đó.
Báo cáo riêng `Build`, `Host tests`, `Device tests` và `Unverified`, không được chỉ vì lệnh đã tồn tại mà báo cáo kiểm tra đã đạt.
