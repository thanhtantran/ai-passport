[English](/.github/SECURITY.md) | Tiếng Việt

# Báo cáo lỗ hổng bảo mật

Vui lòng không công bố lỗ hổng bảo mật chưa được sửa, thông tin xác thực, token hoặc
chi tiết có thể khai thác trực tiếp trong issue công khai, Pull Request, khu thảo luận hoặc trò chuyện.

## Kênh báo cáo

Ưu tiên cổng báo cáo lỗ hổng riêng tư của GitHub:

<https://github.com/FoloToy/ai-passport/security/advisories/new>

Nếu cổng đó không khả dụng với bạn, hãy gửi một issue công khai, nhưng chỉ yêu cầu người duy trì cung cấp cách liên hệ bảo mật riêng tư,
không được ghi chi tiết lỗ hổng hoặc tài liệu tái hiện; chờ người duy trì cung cấp kênh riêng tư rồi tiếp tục báo cáo.

## Nội dung báo cáo

Vui lòng cung cấp càng đầy đủ càng tốt:

- Phiên bản, commit hoặc kênh phát hành bị ảnh hưởng;
- Bo mạch, thành phần và cấu hình bị ảnh hưởng;
- Các bước tái hiện, PoC tối thiểu hoặc log (vui lòng xóa thông tin xác thực và dữ liệu cá nhân trước);
- Tác động tiềm tàng, điều kiện khai thác và hướng sửa chữa đề xuất.

Kho mã này chứa firmware cho thiết bị AI đeo được. Vấn đề bảo mật có thể liên quan firmware ESP32-C3, đầu vào âm thanh, năng lực không dây
hoặc xử lý giao thức. Nếu vấn đề đồng thời liên quan tới máy chủ hoặc dịch vụ được duy trì độc lập, hãy nêu rõ endpoint bị ảnh hưởng và phiên bản
client, để chúng tôi chuyển cho người duy trì tương ứng.

## Cách xử lý

Sau khi nhận báo cáo chúng tôi sẽ xác nhận, tái hiện và đánh giá tác động, và cập nhật báo cáo khi biện pháp sửa chữa hoặc giảm nhẹ có thể công bố.
Nhịp phản hồi mục tiêu: **xác nhận đã nhận và đưa ra đánh giá sơ bộ trong vòng 5 ngày làm việc**; sau khi xác nhận là lỗ hổng hợp lệ, chúng tôi thúc đẩy sửa chữa và công bố
theo **cửa sổ công bố phối hợp 90 ngày** (có thể điều chỉnh thương lượng với người báo cáo). Nếu quá 7 ngày không nhận được
phản hồi nào, vui lòng nhắc chúng tôi qua kênh khác (email hoặc GitHub).

## Lưu ý cho người đóng góp

- Đừng ghi dữ liệu người dùng thật, token truy cập, khóa riêng hoặc endpoint nội bộ vào issue, fixture kiểm thử hay commit.
- Nếu bạn vô tình gửi thông tin nhạy cảm, hãy báo cáo riêng tư ngay; chỉ xóa file trong không gian làm việc không bảo đảm bí mật trong lịch sử Git đã vô hiệu.
- Lỗi thông thường, vấn đề tài liệu và yêu cầu tính năng hãy dùng issue công khai, đừng chiếm kênh công bố bảo mật.
