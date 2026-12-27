<p align="right">
  <strong>Tiếng Việt</strong> · <a href="file-issues.md">English</a>
</p>

# Gửi issue

Trang này giải thích cách gửi một đề xuất dưới dạng GitHub issue lên dự án thượng nguồn `FoloToy/ai-passport`. Đây là tài liệu đi kèm
cho skill `issue-suggestions`; skill phụ trách dẫn dắt quy trình, còn trang này giải thích quy tắc và quy ước.

Issue dùng để gửi đề xuất của người dùng, yêu cầu tính năng và phản hồi sử dụng xoay quanh firmware, BSP, phần cứng hoặc tài liệu. Chúng được gửi lên dự án thượng nguồn,
chứ không phải bản fork.

## Loại issue và mẫu

Kho lưu trữ định nghĩa các mẫu issue trong `.github/ISSUE_TEMPLATE/`. Hãy chọn loại phù hợp với báo cáo:

- `feature_request.yml`: tính năng mới hoặc cải tiến.
- `usage_question.yml`: cần hỗ trợ về build, nạp firmware, cấu hình hoặc sử dụng thiết bị.

Điền đầy đủ các trường của mẫu. Đề xuất tính năng dùng các trường sau:

- Vấn đề hoặc tình huống sử dụng
- Hành vi mong muốn và tiêu chí nghiệm thu
- Phạm vi liên quan (firmware hoặc ví dụ, BSP hoặc giao diện phần cứng, tài liệu hoặc công cụ, phiên bản phần cứng, không chắc)
- Các phương án thay thế đã cân nhắc
- Thông tin bổ sung
- Xác nhận an toàn

With an upstream-facing issue, write the title and body in English; keep the template's field labels bilingual as defined by the template.

## Thu thập và sàng lọc

Thu thập các điểm cải tiến mà nhà phát triển phát hành firmware gặp phải trong lúc phát triển hoặc phát hành phiên bản này, rồi sàng lọc:

- Gộp các đề xuất trùng lặp hoặc chồng lấn thành một.
- Loại bỏ các mục không hợp lệ, lạc đề hoặc đã được giải quyết.
- Gộp các mục liên quan thành một đề xuất tính năng chặt chẽ.
- Đối chiếu với issue và PR đã có; đừng tạo mục trùng lặp.

## Rà soát và đồng ý trước khi gửi

Gửi issue là hành động công khai, nhìn thấy được từ bên ngoài và liên quan đến nội dung của dự án. Hãy tuân thủ các điều kiện sau:

1. Xác nhận với nhà phát triển rằng họ đồng ý bắt đầu đợt tổng kết này.
2. Xác nhận có kênh GitHub khả dụng, lần lượt thử GitHub MCP, GitHub skill, rồi mới đến `gh` CLI; nếu tất cả đều không khả dụng,
   thì đưa bản nháp cho nhà phát triển tự dán thủ công.
3. Soạn issue, trình cho nhà phát triển và chờ phê duyệt rõ ràng.
4. Sau khi được phê duyệt, tạo issue qua kênh GitHub khả dụng đầu tiên (GitHub MCP, GitHub skill, hoặc
   `gh issue create --repo FoloToy/ai-passport`), rồi đọc lại để xác nhận.

## An toàn

Tuyệt đối không bao gồm thông tin xác thực, khóa QR của thiết bị, liên kết thiết bị riêng tư, dữ liệu cá nhân hoặc log chưa làm sạch. Lỗ hổng bảo mật phải đi qua
`.github/SECURITY.md`, không dùng issue công khai.

## Tài liệu liên quan

- Tổng quan quy trình hoàn tất phát triển dự án: [project-completion.vi.md](project-completion.vi.md)
- Issue skill: [`../../skills/issue-suggestions/SKILL.md`](../../../skills/issue-suggestions/SKILL.vi.md)
- Phát hành firmware: [publish-to-community.vi.md](publish-to-community.vi.md)
