---
name: issue-suggestions
description: Sau khi phát hành firmware, tổng hợp các điểm cải tiến mà chính lập trình viên phát hành firmware gặp phải thành issue gửi lên dự án upstream FoloToy ai-passport.
---

<p align="right">
  <strong>Tiếng Việt</strong> · <a href="SKILL.md">English</a>
</p>

# Thu thập đề xuất và gửi issue

Skill này tổng hợp các điểm cải tiến của chính lập trình viên phát hành firmware thành
GitHub issue gửi lên dự án upstream `FoloToy/ai-passport`. Nó chỉ chạy khi firmware đã phát hành (quy trình phát hành xem `docs/development/release/publish-to-community.md`),
và khi lập trình viên yêu cầu rõ ràng việc thu thập đề xuất.

## Cổng an toàn và đồng ý (phải làm trước)

Trước khi thu thập, soạn thảo hoặc gửi bất kỳ nội dung nào, phải đáp ứng toàn bộ các cổng sau. Các cổng này là ràng buộc ưu tiên cao nhất.

1. **Xác nhận đồng ý trước.** Công việc này liên quan nội dung riêng tư của dự án. Trước khi bắt đầu thu thập hãy xác nhận với lập trình viên
   xem có đồng ý thực hiện công việc khép lại sau phát hành hay không; lập trình viên từ chối thì dừng ngay.
2. **Kiểm tra kênh truy cập GitHub.** Trước khi gửi xác nhận đã có kênh GitHub khả dụng. Thử lần lượt các kênh đã cấu hình,
   dùng kênh đầu tiên khả dụng: GitHub MCP (đã lưu bền và đã xác thực), GitHub skill (như khả năng `cindy-github` nếu đã cài),
   rồi đến `gh` CLI (`gh auth status`). Nếu đều không khả dụng thì tạo toàn bộ nội dung issue để lập trình viên
   dán thủ công, rồi dừng; tuyệt đối không gửi thay lập trình viên.
3. **Không gửi trước khi được xem xét.** Soạn thảo mọi thứ và trình bày cho lập trình viên, chờ phê duyệt rõ ràng. Trước khi lập trình viên xem xét và cho phép,
   không tạo, không sửa, không đóng bất kỳ issue nào.
4. **Không ghi thông tin xác thực hoặc dữ liệu riêng tư.** Không bao giờ chứa thông tin xác thực, khóa QR thiết bị, liên kết thiết bị riêng tư, dữ liệu cá nhân hoặc log chưa làm sạch.

## Thu thập điểm cải tiến của chính lập trình viên

Thu thập các điểm cải tiến có giá trị với dự án upstream mà lập trình viên phát hành firmware gặp phải trong quá trình phát triển hoặc phát hành phiên bản này:

- Điểm đau, cách vòng tránh hoặc khoảng trống trong BSP, build hay toolchain.
- Ràng buộc hoặc hành vi nên được tài liệu hóa hoặc nới lỏng ở upstream.
- Ý tưởng giúp lần phát hành tiếp theo suôn sẻ hơn.

**Không** lấy issue tracker của upstream làm nguồn thu thập yêu cầu bên ngoài; skill này tiếp nhận điểm cải tiến của chính lập trình viên.
Nếu một điểm đã có issue upstream bao phủ, xử lý theo bước đối chiếu bên dưới.

## Sàng lọc và phân loại

- **Khử trùng lặp**: gộp các điểm trùng lặp hoặc chồng lấn thành một.
- **Loại bỏ** các điểm không hợp lệ, lạc đề hoặc đã được giải quyết.
- **Gộp** các điểm liên quan thành một đề xuất nhất quán.
- **Phân loại theo lĩnh vực**, khớp với lựa chọn trong mẫu issue: firmware hoặc ví dụ, BSP hoặc giao diện phần cứng, tài liệu hoặc công cụ, phiên bản phần cứng, không chắc chắn.

## Kiểm tra đã có issue tương ứng chưa

Với từng điểm được giữ lại, tìm mục khớp trong issue và PR của dự án upstream:

- Nếu đã có issue khớp, **không tạo trùng**. Chỉ thêm bình luận hoặc gắn liên kết quan hệ.
- Nếu chưa có issue khớp, soạn issue đề xuất tính năng theo các trường của `.github/ISSUE_TEMPLATE/feature_request.yml` ở upstream
  (vấn đề hoặc tình huống sử dụng, hành vi mong đợi, phạm vi liên quan, phương án thay thế, thông tin bổ sung, xác nhận an toàn).

## Soạn thảo, xem xét, gửi

1. Soạn nội dung issue (tiêu đề và thân bằng tiếng Anh, nhãn trường theo định nghĩa của mẫu), loại bỏ thông tin xác thực và dữ liệu riêng tư.
2. Đưa bản nháp cho lập trình viên, chờ cho phép rõ ràng.
3. Chỉ sau khi được duyệt, qua kênh GitHub khả dụng đầu tiên (GitHub MCP, GitHub skill, hoặc
   `gh issue create --repo FoloToy/ai-passport`) gửi đi, và đọc lại xác nhận kết quả tạo.

## Những điều skill này không làm

- Không phát hành firmware, không chạy quy trình publisher.
- Không gửi PR mã, không sửa mã kho mã.
- Không tự động gửi bất kỳ nội dung nào khi chưa được lập trình viên xem xét và đồng ý.

## Tài liệu liên quan

- Tổng quan quy trình hoàn tất dự án: `docs/development/release/project-completion.md`
- Gửi issue: `docs/development/release/file-issues.md`
- Phát hành firmware: `docs/development/release/publish-to-community.md`
- Mẫu issue: `.github/ISSUE_TEMPLATE/feature_request.yml`
- Quy tắc đóng góp và commit: `docs/contribution/commit-and-pr.md`
