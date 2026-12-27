<p align="right">
  <strong>Tiếng Việt</strong> · <a href="CI-build-and-release.md">English</a>
</p>

# Build và phát hành tự động (CI / Build & Release)

Kho mã này cung cấp một chuỗi công cụ build và phát hành tự động dựa trên GitHub Actions, dùng để tự động biên dịch firmware và phát hành Release khi gắn tag.

File này được duy trì cùng `.github/workflows/build-firmware.yml`, khi hành vi workflow thay đổi phải cập nhật đồng bước.

## Điều kiện kích hoạt

- **push tag**: khi đẩy tag vào kho mã (như `v1.0.0`, `v0.1.0-feature/xxx`) sẽ kích hoạt build tự động, và sau khi build thành công tự động tạo Release (kèm sản phẩm firmware).
- **workflow_dispatch**: có thể kích hoạt thủ công trên trang GitHub Actions (dùng cho gỡ lỗi/xác minh trước phát hành).

> Thông thường push lên nhánh (không phải tag) **không** kích hoạt build; chỉ gắn tag mới kích hoạt.

## Chuỗi công cụ làm gì

1. **Khôi phục bộ đệm ccache**: dùng `actions/cache` lưu bộ đệm sản phẩm trung gian biên dịch (`.ccache`), lần biên dịch sau nhanh lên đáng kể. Khóa bộ đệm chứa ref và commit SHA; thời gian giữ bộ đệm theo cấu hình GitHub Actions của kho mã.
2. **Biên dịch và kiểm chứng** (ESP-IDF 5.5.3 / esp32c3): chạy `./tools/validate.sh --firmware` giống cục bộ. Script dùng `sdkconfig.defaults` và `partitions.csv` để build firmware, rồi chạy `idf.py merge-bin`.
3. **Kiểm chứng firmware đầy đủ**: script xác nhận từng byte bootloader, partition-table và app theo offset thực tế sinh từ `flash_args`, xác nhận dùng Flash 8 MB, và kiểm tra bố cục phân vùng đã cấu hình hiện tại, cuối cùng xuất `build/FoloToy-AI-Passport-full.bin`. Offset mặc định của kho mã là `0x0`, `0x8000` và `0x10000`; bảng phân vùng tùy chỉnh của người dùng có thể thay đổi offset app.
4. **Tải lên artifact**: mỗi lần build thành công đều tải lên `FoloToy-AI-Passport-full.bin`. Nhánh thường chỉ build khi chạy thủ công `workflow_dispatch` từ nhánh đó; push thường không kích hoạt.
5. **Phát hành tag**: sau khi build tag xong, job release độc lập tải artifact nêu trên và tạo GitHub Release.

Job build chỉ có quyền `contents: read`; chỉ job release mới được `contents: write` khi phát hành tag. Mọi Action đều cố định theo commit SHA đầy đủ, chú thích cuối dòng giữ phiên bản phát hành tương ứng, khi nâng cấp phải đối chiếu đồng thời SHA và phiên bản.

## Sản phẩm

- `FoloToy-AI-Passport-full.bin`: firmware đầy đủ sau khi hợp nhất, nạp trực tiếp được (sản phẩm duy nhất).

## Nạp trực tuyến

Dùng trình duyệt ghi và kiểm chứng ngay trên máy, firmware không tải lên máy chủ. Mở **công cụ nạp trực tuyến**:

`https://ai-passport.folotoy.cn/tools/web-flasher/`

Các bước: kết nối thiết bị (USB JTAG/serial debug unit) → chọn firmware hợp nhất `FoloToy-AI-Passport-full.bin` của Release này → chọn tốc độ baud (ví dụ 460800) → bắt đầu ghi. Mục tiêu là bo mạch Flash 8 MB, không cần tham số khác.

## Tiêu đề Release

Khi kho mã này phát hành nhiều ứng dụng khác nhau từ cùng một cây mã nguồn, chỉ số phiên bản không cho biết Release này là ứng dụng nào. Hãy đặt cho mỗi tag một tên
gồm cả phiên bản và tên ứng dụng, và bảo đảm tiêu đề Release hiển thị cả hai.

- **Quy ước đặt tên Tag**: đặt theo `v<phiên bản>-<tên ứng dụng>` chữ thường nối bằng gạch nối, ví dụ `v0.1.0-voice-keychain`,
  `v1.0.0-pocket-pomodoro`. `<tên ứng dụng>` là ứng dụng được build cho Release đó (xem
  cách đặt tên hồ sơ `docs/reference/<username>/<app-name>/` tương đối so với thư mục gốc kho mã). Khi nhiều ứng dụng dùng chung một cây, tag chỉ ghi phiên bản sẽ mơ hồ.
- **Sau khi phát hành thành công, đối chiếu tiêu đề Release**: workflow sẽ đặt tiêu đề là tên tag, nên tag đặt tên đúng tự hiển thị thành
  `v0.1.0-voice-keychain`. Nếu tag không kèm tên ứng dụng, hoặc tiêu đề không nhìn ra ứng dụng nào, hãy sửa Release đó
  (GitHub: `Edit release`; GitLab: sửa tag), để tiêu đề là `<phiên bản> <tên ứng dụng>`, ví dụ `v0.1.0 Voice
  Keychain`. Quét nhanh danh sách Release là phân biệt được mỗi Release là ứng dụng nào.
- **Giữ tiêu đề và tag nhất quán**: dùng `<phiên bản>-<tên ứng dụng>` để tên ứng dụng hiển thị cả ở danh sách tag lẫn danh sách Release. Đừng chỉ dựa vào
  phần thân dành cho con người đọc để mang tên ứng dụng.

## Chuẩn bị changelog

PR tính năng, ứng dụng và tài liệu thông thường không sửa changelog tiếng Anh/tiếng Việt. Trước khi tạo và đẩy tag phát hành, người phụ trách phát hành cần:

1. Xác nhận phiên bản trước, và kiểm tra các PR đã hợp nhất từ đó tới nay, cùng tài liệu có thẩm quyền về sản phẩm và ứng dụng tương ứng.
2. Tổng hợp tính năng người dùng thấy được, sửa lỗi, thay đổi tương thích và thay đổi quy trình phát hành; bỏ qua tái cấu trúc nội bộ, bảo trì CI, sửa chính tả và làm mới file sinh ra.
3. Cập nhật đồng thời `docs/CHANGELOG.md` và `docs/CHANGELOG.vi.md`, đưa các mục của lần phát hành này vào dưới tiêu đề
   `## <tag> - YYYY-MM-DD`, giữ một mục `Unreleased` mới, rồi commit thay đổi chuẩn bị phát hành.

Các mục `Unreleased` hiện có chỉ là đầu vào cần đối chiếu: phải đối chiếu với nội dung thực tế đã hợp nhất và phiên bản đích, không được chép nguyên. Thay đổi chuẩn bị phát hành đó
là nơi ghi duy nhất của changelog dùng chung, và phải nằm trong commit mà tag trỏ tới.

## Ghi chú Release

Release do tag kích hoạt chỉ đầy đủ khi firmware hợp nhất được phát hành cùng ghi chú Release của nó. Sau khi phát hành Release, hãy viết một
ghi chú giải thích bản build này cho người dùng có thể chưa đọc kho mã. Bao gồm ba phần:

- **Tính năng (What's new / 功能)**: tính năng, hành vi hoặc sửa lỗi được thêm hay thay đổi so với phiên bản trước. Hướng tới người dùng,
  không phải commit log.
- **Cách làm (How to build / 方法)**: chạy `./tools/validate.sh --firmware` để sinh và kiểm chứng firmware hợp nhất,
  nêu rõ sản phẩm nạp từ `0x0` là `FoloToy-AI-Passport-full.bin`. Chỉ chạy `idf.py build`
  chỉ biên dịch tăng dần, không sinh và không kiểm chứng ảnh hợp nhất đầy đủ, không thể thay thế lệnh bàn giao.
- **Sử dụng (How to use / 使用)**: cách nạp (công cụ nạp trực tuyến ở trên), cùng tương tác hoặc yêu cầu phần cứng
  quan trọng của Release này.

Viết ghi chú Release bằng tiếng Anh (khi dự án song ngữ thì kèm bản tiếng Việt), và liên kết chúng trên GitHub/GitLab Release.
Tóm tắt người dùng thấy được lấy theo changelog của giai đoạn chuẩn bị phát hành, bảo đảm hai bên nhất quán.

## File liên quan

- `.github/workflows/build-firmware.yml`: định nghĩa chuỗi công cụ này.
- Chi tiết phần cứng/nạp xem `docs/hardware-design/AI_HARDWARE_DEVELOPMENT_GUIDE.md`.
