---
name: plays-archive
description: Sau khi phát hành firmware, lưu trữ ứng dụng đã phát hành vào thư mục docs/reference/ của kho mã upstream FoloToy ai-passport, kèm một bản mô tả chức năng song ngữ do AI tạo (văn bản thuần; ảnh bìa chỉ ghi tên file và định dạng, không commit).
---

<p align="right">
  <strong>Tiếng Việt</strong> · <a href="SKILL.md">English</a>
</p>

# Lưu trữ ứng dụng vào khu tham chiếu

Skill này lưu trữ ứng dụng đã phát hành vào kho hồ sơ ứng dụng `docs/reference/` của kho mã upstream `FoloToy/ai-passport`, để nó có thể được tìm kiếm trong
kho mã và thuận tiện tra cứu sau này. Nó chỉ chạy sau khi firmware đã phát hành (quy trình phát hành xem
`docs/development/release/publish-to-community.md`), và chỉ thực hiện khi lập trình viên yêu cầu lưu trữ ứng dụng đó.

## Cổng an toàn và đồng ý (phải làm trước)

Trước khi tạo, ghi hoặc gửi bất kỳ nội dung nào, phải đáp ứng toàn bộ các cổng sau.

1. **Xác nhận đồng ý trước.** Công việc này liên quan nội dung riêng tư của dự án. Trước tiên xác nhận với lập trình viên xem có đồng ý lưu trữ ứng dụng đó hay không; lập trình viên từ chối thì
   dừng ngay.
2. **Tuyệt đối không sửa hoặc commit trên nhánh hiện tại.** Lấy `main` upstream mới nhất làm nền sạch, tạo một nhánh hoặc worktree độc lập
   để chứa, đẩy lên fork của lập trình viên (`origin`), và mở PR từ nhánh fork đó lên upstream `FoloToy/ai-passport`.
   Giữ nguyên checkout hiện tại không bị thay đổi.
3. **Không ghi thông tin xác thực hoặc dữ liệu riêng tư.** Không bao giờ chứa thông tin xác thực, khóa QR thiết bị, liên kết thiết bị riêng tư, dữ liệu cá nhân hoặc log chưa làm sạch.
   Trước khi gửi bất kỳ nội dung nào hãy chạy `python3 tools/check_repo.py`.

## Xác định nội dung cần lưu trữ

Xác nhận tên ứng dụng, mã nguồn chứa nó (ví dụ một nhánh `demo/*` nào đó hoặc `main/`), và tên người dùng GitHub của người đóng góp.
Tên người dùng và tên ứng dụng dùng chữ thường nối bằng gạch nối, lưu tại đường dẫn `docs/reference/<username>/<app-name>/` tương đối so với thư mục gốc kho mã.
Quy ước đầy đủ xem tại [`../../docs/reference/README.md`](../../docs/reference/README.vi.md).

## Kiểm tra README của dự án

Trước khi tạo mô tả chức năng, kiểm tra README ở **thư mục gốc** của nhánh `main` và nhánh hiện tại:

- `git ls-tree --name-only main README.md` —— nhánh `main` có README không?
- `test -f README.md` —— nhánh hiện tại có README không?

Tuân theo quy tắc kho mã: đường dẫn README gốc được dành cho chủ fork (xem `docs/fork-guide.md`); trừ khi fork thực sự sở hữu
README gốc, đừng tạo nó.

1. **Nếu có README** (`main` hoặc nhánh hiện tại có): khi lưu trữ hãy **gộp nội dung README vào mô tả chức năng**, để mô tả vừa
   phản ánh mô tả dành cho con người, vừa phản ánh mã nguồn. README đã tồn tại thuộc về nhánh chứa nó và được giữ lại.
2. **Nếu không có README**: tóm tắt trực tiếp từ bản cài đặt, không gộp README.
3. **Sau khi lưu trữ xong**, xử lý **riêng từng nhánh** đối với README gốc của mỗi nhánh (không phải một phán quyết gộp chung):
   - Với nhánh **không có** README gốc: tạo (hoặc cập nhật) README trên **chính nhánh đó**, để ứng dụng đã lưu trữ có thể được tìm từ README của chính fork.
   - Với nhánh đã **có** README gốc: **nhắc lập trình viên cập nhật** để phản ánh ứng dụng mới lưu trữ.

## Tạo mô tả chức năng

Trước tiên thu thập metadata mà lập trình viên điền khi phát hành lên cộng đồng (tiêu đề song ngữ, mô tả song ngữ, và địa chỉ mã nguồn họ gửi), rồi viết
`docs/reference/<username>/<app-name>/README.md` và `.vi.md` ghép cặp, như một mô tả chức năng do AI tạo phục vụ tra cứu sau này
(không phải sản phẩm phát hành). Ghi:

- **Tiêu đề và mô tả phát hành**: tiêu đề song ngữ, mô tả song ngữ mà lập trình viên gửi khi phát hành lên cộng đồng.
- Tên ứng dụng và định vị một câu.
- Ứng dụng làm gì, danh sách chức năng.
- Tương tác và cách chơi (nút bấm, màn hình, quy trình).
- Nguồn ứng dụng, định vị chính xác bằng **địa chỉ mã nguồn lập trình viên gửi khi phát hành** (trang mã nguồn Git HTTPS).
- Tên file và định dạng ảnh bìa, chỉ ghi nhận như metadata phát hành — bản thân ảnh bìa **không** commit (hồ sơ là văn bản thuần).

Nếu có README gốc, gộp nó vào mô tả thay vì bỏ qua mô tả dành cho con người.

Mặc định `.md` dùng tiếng Anh, `.vi.md` ghép cặp dùng tiếng Việt, và căn chỉnh trong cùng một thay đổi.
Đồng thời ghi nhận ứng dụng đó trong cả hai bản tiếng Anh/tiếng Việt của `docs/reference/README.md`, để hồ sơ có thể được tìm thấy từ chỉ mục.

## Ảnh bìa

Hồ sơ là **văn bản thuần**: **không** commit ảnh bìa, chỉ ghi tên file và định dạng của nó trong mô tả chức năng như metadata phát hành. Bản thân ảnh
lưu lại cùng bài phát hành cộng đồng. Nếu cần tạo ảnh bìa cho việc phát hành (không phải lưu trữ), tham khảo
ảnh sản phẩm chính thức dưới [`docs/brand/`](../../docs/brand/README.vi.md): khi tạo bắt buộc truyền một ảnh tham chiếu
(như `ai-passport-front.png` hoặc ảnh render vỏ của một màu) làm đầu vào lời gọi tạo ảnh, giữ nguyên vỏ, nút bấm, cổng kết nối và lỗ móc khóa
của ảnh tham chiếu, chỉ **vẽ lại** vùng màn hình của ảnh tham chiếu thành nội dung hiển thị thật của ứng dụng đó, kích thước, tỷ lệ, góc bo và
vị trí màn hình trong vỏ giữ khớp với ảnh tham chiếu. Quy ước đầy đủ xem tại [`docs/brand/README.md`](../../docs/brand/README.vi.md).

## Gửi

Commit bản tóm tắt trên nhánh độc lập (tiêu đề Conventional Commit dạng mệnh lệnh tiếng Anh, ví dụ
`docs(reference): add <app-name> application archive`). Nếu tạo hoặc cập nhật README gốc, đưa vào cùng một thay đổi.
**Không** lưu firmware hợp nhất `.bin` ở đây; đó là sản phẩm build/phát hành. Báo cáo riêng theo Build, Host tests, Device tests,
Unverified.

Sau khi xem xét, qua kênh GitHub khả dụng đầu tiên (GitHub MCP, GitHub skill, hoặc
`gh pr create --repo FoloToy/ai-passport --base main --head <fork>:<branch>`) mở PR từ nhánh fork
lên upstream `FoloToy/ai-passport`, và đọc lại để xác nhận. Việc mở PR cần xác nhận riêng thêm lần nữa.

## Những điều skill này không làm

- Không phát hành firmware, không chạy quy trình publisher.
- Không sửa mã nguồn sản xuất, không sửa firmware.
- Không lưu trữ file nhị phân firmware `.bin`.
- Không lưu trữ ảnh bìa (hồ sơ là văn bản thuần).
- Không tự động gửi bất kỳ nội dung nào khi chưa được lập trình viên xem xét và đồng ý.

## Tài liệu liên quan

- Quy ước hồ sơ ứng dụng: `../../docs/reference/README.md`
- Tổng quan khép lại sau phát hành: `docs/development/release/project-completion.md`
- Phát hành firmware: `docs/development/release/publish-to-community.md`
- Quy tắc đóng góp và commit: `docs/contribution/commit-and-pr.md`
