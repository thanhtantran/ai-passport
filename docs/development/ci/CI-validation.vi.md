<p align="right">
  <strong>Tiếng Việt</strong> · <a href="CI-validation.md">English</a>
</p>

# Tự động kiểm chứng PR (CI Validation)

Hai workflow kiểm chứng PR: `.github/workflows/static-checks.yml` và
`.github/workflows/firmware-checks.yml`. Cả hai chạy khi có Pull Request, push lên `main` và khi kích hoạt thủ công,
dùng chung `tools/validate.sh` với cục bộ.

## Workflow

- **Static checks** (`static-checks.yml`): kiểm tra Markdown song ngữ mặc định tiếng Anh, liên kết tương đối, GitHub Action
  SHA đầy đủ, cấu trúc cơ bản của Issue Form, file khóa phụ thuộc, dấu xung đột và thông tin nhạy cảm nghi ngờ; sau đó chạy `actionlint` và
  host tests. Nó chạy trên mỗi pull request.
- **Firmware checks** (`firmware-checks.yml`): trong thư mục build/cấu hình cách ly hoàn toàn mới, dùng ESP-IDF 5.5.3 /
  ESP32-C3 chạy `./tools/validate.sh --firmware`, kiểm chứng biên dịch, offset và nội dung firmware hợp nhất 0x0, và giữ artifact
  Actions trong 7 ngày.

## Lọc đường dẫn

`firmware-checks.yml` bỏ qua các đường dẫn không ảnh hưởng build firmware: `docs/**`, `skills/**` và `*.md`.
Vì vậy pull request chỉ sửa tài liệu chỉ chạy static checks, bỏ qua build firmware. `assets/**` **cố ý không** bị bỏ qua: `assets/`
lưu phông chữ, ảnh, âm nhạc và hiệu ứng âm thanh tái sử dụng được, có thể được nhúng vào firmware trong tương lai, nên mọi thay đổi tài nguyên đều phải kích hoạt build firmware.

## Tương thích giữa lọc đường dẫn và required check

Workflow bị lọc đường dẫn bỏ qua sẽ không sinh check run cho job đó. Nếu sau này đặt firmware job là trạng thái kiểm tra **required**,
pull request chỉ sửa tài liệu sẽ không có firmware check nào để thỏa mãn, do đó có thể chặn hợp nhất. Hãy nhớ điều này trước khi đặt firmware job
là required; nếu thực sự cần required, phải xem lại lọc đường dẫn (ví dụ tách một job cứng pass/fail riêng cho tài liệu, hoặc chuyển sang một workflow đơn vô điều kiện).

Cả hai workflow chỉ có quyền `contents: read`, không dùng secret của kho mã, nên có thể an toàn kiểm chứng PR từ fork.
Mọi GitHub Actions cố định theo commit SHA đầy đủ; khi nâng cấp phải đối chiếu phiên bản chính thức, cập nhật chú thích SHA và chạy `actionlint`.

## Tái hiện cục bộ

```bash
./tools/validate.sh --static
source <ESP-IDF-v5.5.3-duong-dan>/export.sh
./tools/validate.sh --firmware
```

Chưa cài ESP-IDF 5.5.3 thì dựng theo [hướng dẫn môi trường](../engineering/environment-setup.vi.md) trước. Khi CI
thất bại hãy chạy cùng mode ở cục bộ trước. Đừng sao chép thêm một bộ lệnh build hay kiểm chứng khác trong workflow.
