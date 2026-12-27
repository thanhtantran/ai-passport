<p align="right">
  <a href="lossless-sprite-compositing-without-psram.md">English</a> · <strong>Tiếng Việt</strong>
</p>

# Hợp thành toàn màn hình không PSRAM: nền JPEG, lớp trên dùng nén không mất

Tổng kết sau khi phát hành **trình đọc ATRI**: vẽ màn hình tiểu thuyết hình ảnh 240 × 320 trên bo mạch không PSRAM
— nền, dải chữ bán trong suốt, sprite toàn thân và hiệu ứng chồng lớp, mỗi khung đều hợp thành trước vào cùng một canvas.

## Bộ đệm giải mã quyết định thiết kế tổng thể

Sau khi LVGL, codec âm thanh và ngăn xếp Bluetooth/Wi-Fi đều chạy, heap rảnh của ứng dụng này chỉ còn khoảng 40KB. Giải mã JPEG toàn màn hình
cần work buffer riêng, nên cách tiết kiệm nhất là để **chính canvas làm đích giải mã**: nền giải mã thẳng vào khung người dùng
sắp thấy, không cấp riêng bộ nhớ cho nó.

Điều này cũng ràng buộc lớp trên: mỗi khung không còn dư để giải thêm một ảnh toàn màn hình. Vì vậy lớp trên chuyển sang lưu không mất.

| Lớp | Số lượng | Định dạng | Chi phí |
| --- | --- | --- | --- |
| Nền | 73 | JPEG q88, 240 × 320 | Tổng 1.395 KB (khoảng 19 KB mỗi ảnh) |
| Hiệu ứng chồng lớp | 14 | RGB565 + mask alpha 4bpp, cắt theo hộp bao alpha | Tính trong 1.322 KB |
| Sprite toàn thân | 5 | RGB565 + mask alpha 4bpp, ảnh nguồn tối đa 750 × 920, cắt theo hộp bao | Tính trong 1.322 KB |

Văn bản kịch bản (12.188 câu) là phần thứ ba trong gói tài nguyên 3,83 MB, chiếm 563 KB.

## Lợi ích của nén không mất

Sprite vẽ trên nền đơn sắc, nhiễu vòng JPEG rất chói mắt, mà nhân vật lại đúng là thứ người đọc chăm chú nhìn. Cắt theo hộp bao alpha
đưa chi phí về mức hợp lý: sprite lớn nhất của tác phẩm này hợp thành một lần 101 × 295 pixel (khoảng 14 KB pixel, mask thêm
một phần tư), một lần hợp thành khoảng 13.700 pixel — vài mili giây, thừa sức trong ngân sách một khung. Mask 4bpp (16 mức alpha)
ở kích thước này đã đủ sạch; 8bpp sẽ nhân đôi chi phí mask mà mắt không thấy khác.

Hai chi tiết đáng bắt chước:

- Cắt lúc đóng gói, chứ không phải lúc vẽ. Cắt lúc đóng gói đồng thời thu nhỏ gói tài nguyên commit vào kho mã, phía firmware từ đó chỉ xử lý
  hộp bao.
- Sprite đặt theo mép vùng hình (ở đây cách mép phải 6px), chứ không theo vị trí trong canvas nguồn — nếu không nhân vật sẽ đè lên chữ người đọc
  đang đọc.

## Không có camera vẫn kiểm chứng được lớp

Một lệnh nối tiếp kết xuất bất kỳ cảnh nào vào vùng hình rồi truyền lại khung gốc (`ATRISHOT <chương> <cảnh>`) đáng giá chỗ Flash nó chiếm:
sai thứ lớp, sai offset hay sprite không làm mới, đều lộ ngay thành một khung chụp được — mà bo mạch này vừa không có
camera vừa không có phím chụp màn hình.
