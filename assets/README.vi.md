<p align="right">
  <strong>Tiếng Việt</strong> · <a href="README.md">English</a>
</p>

# Thư mục tài nguyên (Assets)

Thư mục này tập trung lưu tài nguyên tái sử dụng được (thư viện chữ, hình ảnh, âm nhạc, tham số pin, v.v.), quản lý theo thư mục con theo loại tài nguyên. Mỗi tài nguyên đặt trong thư mục con tương ứng với loại của nó, và ghi lại đường dẫn, cách đặt tên, cách tích hợp và nguồn/giấy phép. Tài nguyên nhị phân (font, ảnh, âm thanh) không thuộc tài liệu markdown thuần, vui lòng không để lẫn với tài liệu. Tài nguyên có liên quan bản quyền/cấp phép cần ghi rõ nguồn và giấy phép.

## Thư viện chữ (fonts)

File thư viện chữ tái sử dụng được và mã nguồn thư viện chữ được sinh ra đặt trong `fonts/`.

- Tên gọi nên phản ánh họ chữ, độ đậm, cấp cỡ chữ và định dạng.
- Ghi lại nguồn, giấy phép, phạm vi ký tự, lệnh chuyển đổi và đường dẫn đích.
- Trước khi thêm thư viện chữ hãy đánh giá ảnh hưởng Flash và RAM nội; ESP32-C3 không có PSRAM.
- Không gửi thư viện chữ mà giấy phép không cho phép phân phối.

## Hình ảnh (images)

Ảnh nguồn tái sử dụng được và tài nguyên hiển thị được sinh ra đặt trong `images/`.

| File | Kích thước và định dạng | Mục đích và nguồn |
| --- | --- | --- |
| [`images/home.jpg`](images/home.jpg) | 3840 × 2160, JPEG | Hình chủ lực sản phẩm nhúng trong README tiếng Trung/tiếng Anh, làm nổi bật hình ảnh sản phẩm AI Passport và ý tưởng mở, ai cũng có thể sáng tạo. |
| [`images/readme-hardware-specs.png`](images/readme-hardware-specs.png) | 2172 × 724, PNG RGBA | Giữ làm hình tham khảo kỹ thuật tùy chọn, không còn dùng cho hình chủ lực trang chủ. Được sinh cho kho mã này ngày 2026-09-17 bằng công cụ sinh ảnh tích hợp; đã đối chiếu sáu nhãn và tham số trong hình theo hợp đồng năng lực phần cứng trong tài liệu. |
| [`images/logo-wordmark.png`](images/logo-wordmark.png) | 1648 × 336, PNG RGBA | Chữ hiệu màu đen được cắt chính xác từ `images/logo.png` gốc của kho mã và đã xóa nền; dùng cho chủ đề sáng của README tiếng Trung/tiếng Anh. |
| [`images/logo-wordmark-dark.png`](images/logo-wordmark-dark.png) | 1648 × 336, PNG RGBA | Phiên bản màu trắng của chữ hiệu; README dùng `<picture>` để hiển thị dưới chủ đề tối của GitHub. |

- Dùng cách đặt tên mô tả được, và ghi lại kích thước, định dạng pixel, các bước chuyển đổi và đường dẫn đích.
- Ưu tiên định dạng phù hợp hiển thị 240 × 320 RGB565, và đưa Flash cùng RAM nội vào cân nhắc.
- Khi giấy phép cho phép hãy giữ file nguồn có thể chỉnh sửa, và ghi lại nguồn và giấy phép.
- Hình ảnh không được chứa bí mật QR thiết bị, thông tin xác thực hoặc dữ liệu cá nhân.

## Âm nhạc và hiệu ứng âm thanh (music)

Mã nguồn âm nhạc và hiệu ứng âm thanh tái sử dụng được đặt trong `music/`.

- Ghi lại nguồn, giấy phép, tần số lấy mẫu, độ sâu bit, số kênh, lệnh chuyển đổi và đường dẫn đích.
- Khi khớp với đường tín hiệu âm thanh hiện tại của BSP, ưu tiên dùng PCM 16 kHz, 16 bit, đơn kênh.
- Trước khi nhúng âm thanh hãy đánh giá chi phí Flash và RAM nội; bản ghi dài nên phát theo dòng hoặc chia khối.
- Không gửi file media nếu không có giấy phép phân phối lại.

<a id="电池参数battery"></a>
## Tham số pin (battery)

[`battery/wanli-500mah-profile2-xil40x-20261020.txt`](battery/wanli-500mah-profile2-xil40x-20261020.txt)
lưu tham số CW2017 của cell pin 万锂新能源 500 mAh (profile2, XIL40X, 2026-10-20).
File này là bản sao nguyên văn của file dự án cung cấp `喜梨_智能工卡_万锂新能源500mAh_profile2_XIL40X_20261020.txt`,
được giữ theo yêu cầu của người duy trì cho đợt cập nhật firmware này; file gốc không kèm tuyên bố giấy phép riêng.

Định dạng là 80 dòng số thập lục phân hai chữ số, mỗi dòng một byte, sắp xếp theo thứ tự thanh ghi.
BSP nhúng 80 byte này trong `components/bsp/src/bsp_battery.c`, kiểm tra máy chủ sẽ xác nhận
file nguồn và nội dung mảng hoàn toàn nhất quán. SHA-256 file văn bản:
`7ea96eba4634f4495a37c25ffacd54c1deaa0693b162c892d671a2ba68460919`. SHA-256 sau khi giải mã 80 byte:
`fa7365671093ef449c5bdcfb4adb279e3d275f888109f50b6b2f21e9b96220d5`.
Đây là tham số đồng hồ đo điện tích, không phải cấu hình sạc, và không thể dùng chung cho mọi cell 500 mAh; chi tiết xem
[hướng dẫn phần cứng](../docs/hardware-design/AI_HARDWARE_DEVELOPMENT_GUIDE.vi.md#9-cw2017-电池计).
