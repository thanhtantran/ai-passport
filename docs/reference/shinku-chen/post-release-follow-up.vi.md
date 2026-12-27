<p align="right">
  <strong>Tiếng Việt</strong> · <a href="post-release-follow-up.md">English</a>
</p>

# Hoàn tất sau phát hành: nối tiếp quy trình phát hành AI Passport

Đúc kết sau khi phát hành firmware **Voice Keychain** lên chợ cộng đồng AI Passport. Mục này ghi lại kinh nghiệm chung, có thể tái sử dụng cho
bất kỳ lần phát hành AI Passport nào, khi dùng đường hoàn tất sau phát hành để khép kín một lần phát hành của fork.

## Xác nhận đích phát hành trước rồi mới phân nhánh

Tài liệu phát hành có viết "đăng lên cộng đồng" hay "đăng lên Git", nhưng nhà phát triển thường chỉ nói "phát hành dự án". Hãy hỏi rõ đích trước,
rồi mới phân nhánh tới quy trình tương ứng, thay vì giả định một bên. Lựa chọn đôi này (chợ cộng đồng hay kho mã quản lý phiên bản) tránh chạy nhầm quy trình.

## Tải lên cộng đồng cần ba đầu vào, tách rõ khỏi nhau

Quy trình publisher cần: một file firmware hợp nhất `.bin` duy nhất (nạp từ `0x0`), một ảnh bìa đại diện (≤10 MiB),
một trang mã nguồn Git HTTPS công khai. Trong đó hai thứ chuẩn bị được từ kho mã sẵn có, URL mã nguồn phân tích từ `git remote -v`
(có mơ hồ thì đổi SSH sang HTTPS). Ảnh hợp nhất do `idf.py merge-bin` tạo ra **chỉ gồm bootloader/bảng phân vùng/app**,
**không gồm phân vùng dữ liệu âm thanh SPIFFS** — ảnh phân vùng đó sinh riêng, dễ bị bỏ sót lúc phát hành, khiến firmware ra được
giao diện mà không có tiếng. Bên phát hành nên gộp phân vùng dữ liệu đó vào `full.bin`, hoặc phát hành riêng kèm release và ghi rõ địa chỉ nạp.

## Cấp quyền qua trang chính thức, tuyệt không đụng thông tin xác thực

Skill publisher dùng quy trình mã thiết bị: chạy `authorize` sẽ mở trang nhà sáng tạo chính thức và sinh một mã mười phút;
nhà sáng tạo đăng ký hoặc đăng nhập trên trang và phê duyệt mã hiển thị. Trợ lý **không bao giờ** hỏi, nhận hay lưu mật khẩu của nhà sáng tạo,
và **không** tự động thử lại lần tải lên bị từ chối.

## Hoàn tất sau phát hành có ngưỡng đồng ý riêng

Sau phát hành có thể theo ba đường độc lập: lưu trữ ứng dụng vào `docs/reference/<username>/<app-name>/` tương đối với gốc kho mã, nộp đề xuất cải tiến thành issue upstream, nộp kinh nghiệm phát triển tái sử dụng
thành PR tài liệu upstream. Mỗi đường đều liên quan nội dung riêng tư của dự án, đều cần nhà phát triển đồng ý rõ ràng, kênh GitHub khả dụng,
và rà soát trước khi nộp. Cả ba đều không được sửa nhánh hiện tại của nhà phát triển.

## Tổng quát hóa cho lần phát hành sau

- Trước khi phát hành nhất định xác nhận đích (cộng đồng hay Git).
- Xác nhận ảnh hợp nhất có gồm (hoặc phát hành kèm) phân vùng dữ liệu cần để ra tiếng; đừng giả định "một file = cả thiết bị".
- Mỗi đường sau phát hành chỉ quay về upstream khi kinh nghiệm mang tính chung; tùy biến riêng của fork theo `fork-guide.md` giữ tại chỗ.

## Tài liệu liên quan

- `docs/development/release/publish-to-community.md` — quy trình phát hành.
- `docs/development/release/project-completion.md` — quy trình và ngưỡng hoàn tất dự án.
- `docs/reference/README.md` — chỉ mục của mục này.
