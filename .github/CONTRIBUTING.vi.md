[English](/.github/CONTRIBUTING.md) | Tiếng Việt

# Hướng dẫn đóng góp

Cảm ơn bạn đã đóng góp mã, tài liệu, firmware và phản hồi cho FoloToy AI Passport. Kho mã này là nền phát triển mã nguồn mở cho
phần cứng AI đeo được hướng tới AI agent. Nó thường được fork để phát triển phái sinh; quy ước cho người dùng fork xem
[`docs/fork-guide.vi.md`](/docs/fork-guide.vi.md).

## Trước khi bắt đầu

- Đọc [`AGENTS.vi.md`](/AGENTS.vi.md) trước: đây là cửa ngõ và chỉ mục có thẩm quyền về các quy tắc AI agent cần tuân theo, không thay thế hướng dẫn này.
- Đọc trước hợp đồng năng lực phần cứng trong [`README.vi.md`](/docs/README.vi.md), và
  toàn bộ ngữ cảnh phần cứng trong [Hướng dẫn phát triển phần cứng AI](/docs/hardware-design/AI_HARDWARE_DEVELOPMENT_GUIDE.vi.md).
- Khi tham gia cộng đồng hãy tuân theo [`CODE_OF_CONDUCT.vi.md`](/.github/CODE_OF_CONDUCT.vi.md); câu hỏi sử dụng thông thường xem [`SUPPORT.vi.md`](/.github/SUPPORT.vi.md).
- Không gửi thông tin xác thực, token, file cấp quyền hoặc dữ liệu cá nhân.
- Nhánh `main` của kho mã luôn được đồng bộ với nền upstream; người dùng fork phát triển tính năng trên nhánh `feature/*` (xem `docs/fork-guide.md`).

## Phát triển và kiểm chứng

Dùng ESP-IDF 5.5.3. Máy mới trước tiên hoàn tất cài đặt theo
[hướng dẫn môi trường](/docs/development/engineering/environment-setup.vi.md).

Khi biên dịch ưu tiên chạy cổng firmware của kho mã, khi nạp ưu tiên ghi ảnh hợp nhất đã kiểm chứng vào `0x0`. Các lệnh
IDF trực tiếp dưới đây chỉ dùng cho phát triển tăng dần.

```bash
source <ESP-IDF-v5.5.3-duong-dan>/export.sh
idf.py --version             # Phải in ra ESP-IDF v5.5.3
./tools/validate.sh --firmware # Ưu tiên tạo firmware hợp nhất
idf.py set-target esp32c3     # Cấu hình chip đích (chạy sau fresh checkout/đổi target)
idf.py build                  # Tùy chọn: biên dịch app tăng dần
idf.py flash monitor          # Tùy chọn: nạp app tăng dần
idf.py fullclean              # Xóa trạng thái sinh ra khi cấu hình cũ (đừng dùng để dọn thay đổi mã người dùng)
```

Nền hiện tại có một kiểm thử logic thuần chạy không cần phần cứng:

```bash
cc -std=c11 -Wall -Wextra -Werror -Imain \
  tests/test_ui_pixel_math.c main/ui_pixel_math.c \
  -o /tmp/test_ui_pixel_math
/tmp/test_ui_pixel_math
```

Kho mã này cung cấp cùng một cửa ngõ kiểm chứng cho phát triển cục bộ và CI:

```bash
./tools/validate.sh --static
./tools/validate.sh --firmware  # Cần kích hoạt môi trường ESP-IDF 5.5.3 trước
./tools/validate.sh             # Cổng kiểm tra đầy đủ
```

Khi không thể kết nối mạng, chạy `ACTIONLINT=offline ./tools/validate.sh --static`. Nó dùng `actionlint` đã cài hoặc
đã lưu đệm, không bao giờ tải xuống; khi cả hai đều không có thì in `actionlint: SKIPPED` và tiếp tục chạy
các kiểm tra còn lại, trong PR nên ghi bước này là chưa chạy. `ACTIONLINT=/path/to/actionlint` có thể chỉ định file thực thi cụ thể,
chi tiết xem `./tools/validate.sh --help`.

Tuân theo yêu cầu kiểm chứng trong [`docs/development/engineering/build-and-test.vi.md`](/docs/development/engineering/build-and-test.vi.md):
`idf.py build` sạch là kiểm tra tự động tối thiểu, không phải nghiệm thu phần cứng; kết quả build và kết quả trên thiết bị thật
ghi nhận riêng, cấm mô tả biên dịch thành công là kiểm chứng phần cứng thành công.

## Gửi Pull Request

1. Tạo nhánh `feature/*` ngắn hạn từ `main`, mỗi PR chỉ giải quyết một vấn đề rõ ràng.
2. Tiêu đề PR dùng `<type>(<scope>): <mô tả ngắn>`, ví dụ `feat(bsp): ...`, `docs: ...`.
   Các type khả dụng xem [`docs/contribution/commit-and-pr.vi.md`](/docs/contribution/commit-and-pr.vi.md).
3. Xem xét toàn bộ diff, xác nhận không có thông tin xác thực, file sinh ra không liên quan hoặc thay đổi ngoài ý muốn.
4. Tuân theo yêu cầu PR trong `docs/contribution/commit-and-pr.md`: nêu phần cứng/phiên bản đã kiểm thử,
   tóm tắt thay đổi hành vi, kết quả build và thiết bị thật, liên kết issue liên quan, và với thay đổi chân, xoay màn hình, xung codec,
   ADC, DMA phải ghi rõ kết quả quan sát được trên thiết bị thật.
5. Chờ CI và review; trừ ngoại lệ rõ ràng của người duy trì, đừng đẩy trực tiếp lên `main`.

Các sửa nhỏ tài liệu cũng hoan nghênh gửi PR trực tiếp. Với thay đổi lớn liên quan phần cứng, kiến trúc hoặc dữ liệu người dùng, nên mở issue trước
để thảo luận phạm vi và khả năng tương thích.

## Giấy phép đóng góp

Kho mã này dùng giấy phép [MIT](/LICENSE). Gửi đóng góp tức là bạn đồng ý hợp nhất đóng góp theo điều khoản MIT của kho mã này.

## Lỗ hổng bảo mật

Không được công bố lỗ hổng, thông tin xác thực hoặc chi tiết khai thác được trong issue công khai, Pull Request hoặc thảo luận. Hãy xử lý theo
quy trình báo cáo riêng tư trong [`SECURITY.vi.md`](/.github/SECURITY.vi.md).
