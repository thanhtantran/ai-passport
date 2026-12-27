<p align="right">
  <strong>Tiếng Việt</strong> · <a href="commit-and-pr.md">English</a>
</p>

# Quy chuẩn commit và PR (Commit & PR)

## Quy chuẩn commit

- Tiêu đề commit dùng câu mệnh lệnh tiếng Anh theo định dạng Conventional Commit: `type(scope): description`.
- `type` dùng `feat`, `fix`, `docs`, `refactor`, `perf`, `test`, `chore`, `build` hoặc `ci`; tiêu đề không quá 72 ký tự, không có dấu chấm cuối.
- Một commit chỉ diễn đạt một thay đổi logic có thể review độc lập, message mô tả diff cuối cùng, không ghi lại quá trình gỡ lỗi.
- Trước khi commit kiểm tra toàn bộ diff, chạy kiểm thử áp dụng được, và loại trừ thông tin xác thực, firmware sinh ra và file không liên quan.
- Commit tính năng, ứng dụng và tài liệu thông thường không sửa changelog tiếng Anh/tiếng Việt. Ảnh hưởng hành vi người dùng thấy được, tương thích và quy trình phát hành ghi vào thân PR; chỉ thay đổi chuẩn bị phát hành trước khi gắn tag mới tổng hợp thống nhất nội dung đã hợp nhất vào hai file changelog.
- Tạo commit không tự động cấp quyền push, tạo PR, phát hành Release hay hợp nhất; các thao tác bên ngoài này do người dùng yêu cầu hoặc luồng công việc cho phép rõ ràng.
- Khi yêu cầu hình thành ràng buộc sản phẩm, định dạng dữ liệu, quyết định kiến trúc hoặc tiêu chuẩn nghiệm thu cần duy trì lâu dài, hãy viết lại vào tài liệu thiết kế/quy chuẩn tương ứng; thảo luận tạm thời và ghi chú gỡ lỗi không cần lưu kho mã.

## Quy ước PR

- Tiêu đề PR dùng tiếng Anh, theo định dạng Conventional Commit và câu mệnh lệnh tiếng Anh, ví dụ `docs: streamline AI development workflow`.
- Thân PR dùng tiếng Anh, ít nhất điền tóm tắt, tương thích và kết quả kiểm chứng trong `.github/PULL_REQUEST_TEMPLATE.md`.
- Build, Host tests và Device tests phải báo cáo riêng; các mục thiết bị thật chưa chạy ghi vào `Unverified`, không được lấy biên dịch thành công thay cho kiểm chứng thiết bị thật.
- Với thay đổi chân, xoay màn hình, xung codec, ADC, DMA, bố cục Flash hoặc hành vi nguồn, phải ghi phiên bản bo mạch và kết quả quan sát được trên thiết bị thật; chưa kiểm chứng thì không được đánh dấu ready for merge.
- Thay đổi hiển thị kèm ảnh hoặc chụp màn hình; thay đổi liên quan dây nối, ánh xạ chân, định dạng lưu bền hoặc tương thích phải nêu rõ ràng.
- Trong PR gửi lên dự án upstream `FoloToy/ai-passport`, không được thêm hoặc sửa `README.md` ở thư mục gốc và các bản ngôn ngữ của nó — README gốc là nội dung riêng của chủ fork (tổng quan upstream nằm ở `docs/README.md`).
