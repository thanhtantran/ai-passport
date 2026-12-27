<p align="right">
  <strong>Tiếng Việt</strong> · <a href="CI-sync-main.md">English</a>
</p>

# Đồng bộ với upstream (CI / Upstream Sync)

Kho mã này cung cấp một pipeline đồng bộ upstream tự động dựa trên GitHub Actions, dùng để định kỳ đồng bộ các cập nhật nhánh `main` của upstream `FoloToy/ai-passport` vào nhánh `main` của fork này.

Tệp này được duy trì cùng `.github/workflows/sync-main.yml`; khi hành vi workflow thay đổi phải cập nhật tương ứng.

## Điều kiện kích hoạt

- **schedule**: Tự động chạy mỗi ngày một lần lúc 00:00 (UTC).
- **workflow_dispatch**: Có thể kích hoạt thủ công trên trang GitHub Actions (để đồng bộ ngay / xử lý sự cố).

> Workflow này chỉ có hiệu lực khi kho mã là **fork** (`if: github.event.repository.fork`); kho không phải fork sẽ không chạy.

## Pipeline làm gì

1. **Checkout kho đích**: `actions/checkout` đặt rõ `ref: main`, nên kể cả khi chọn nhánh khác khi kích hoạt thủ công, nó vẫn checkout `main` của fork hiện tại, và tắt lưu thông tin xác thực Git. Action đồng bộ cần nhánh `main` cục bộ trước khi fetch; nếu không, `git checkout main` có thể xử lý thư mục `main/` trong kho như một đường dẫn thay vì chuyển nhánh.
2. **Đồng bộ upstream**: Dùng `aormsby/fork-sync-with-upstream-action` được ghim vào commit SHA đầy đủ (tương ứng v3.4.3), đồng bộ `main` của `FoloToy/ai-passport` vào `main` của fork này. `target_repo_token` dùng `GITHUB_TOKEN` tự sinh chỉ có quyền `contents: write`, không cần cấu hình thủ công.
3. **Kiểm tra thất bại**: Khi đồng bộ thất bại, xuất thông báo — thay đổi tệp workflow upstream có thể khiến GitHub tạm dừng đồng bộ tự động, cần Sync Fork thủ công một lần.

## Lưu ý

- Nhánh đích và nhánh upstream đều là `main`, đi cùng quy ước của người dùng fork (`main` chỉ cho phép sửa `README.md` ở thư mục gốc và `docs/assets/`): `main` luôn được giữ đồng bộ với baseline mới nhất của upstream, không phát sinh xung đột.
- **Ngoại lệ khi phát triển trực tiếp trên `main`**: Nếu người dùng nhất định phát triển trực tiếp trên nhánh `main`, phải **vô hiệu hóa/tắt workflow này** (trang Actions → Disable), nếu không việc đồng bộ tự động hằng ngày sẽ ép buộc hợp nhất thay đổi upstream vào `main`, gây xung đột hoặc ghi đè nội dung phát triển cục bộ.
- Nếu đồng bộ thất bại, xem log Actions để xác nhận có phải do thay đổi tệp workflow upstream hay không; khi cần, làm theo hướng dẫn để Sync Fork thủ công trên trang GitHub.
- Khi nâng cấp Action, phải đối chiếu từ kho chính thức commit SHA đầy đủ của phiên bản đích, và cập nhật đồng bộ chú thích phiên bản ở cuối dòng workflow.

## Tệp liên quan

- `.github/workflows/sync-main.yml`: Định nghĩa pipeline này.
