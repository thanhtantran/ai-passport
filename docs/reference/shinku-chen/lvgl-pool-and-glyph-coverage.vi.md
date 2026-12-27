<p align="right">
  <a href="lvgl-pool-and-glyph-coverage.md">English</a> · <strong>Tiếng Việt</strong>
</p>

# Bể nhớ LVGL cấu hình theo màn xấu nhất, và dùng cổng chứng minh độ phủ glyph CJK

Kinh nghiệm này rút ra từ quá trình phát hành trình đọc 《Chuyến tàu sao và hành trình màu trắng》.
Trên giao diện nhiều chữ có hai sự cố từng ngốn thời gian thật, mà cách phòng ngừa đều rẻ: một là bể nhớ LVGL cấu hình theo màn demo
chứ không theo màn xấu nhất; hai là tập con glyph CJK sinh từ dữ liệu nhưng lại không kiểm tra "mọi chữ có thể lên màn hình".
Cả hai đều không báo assert, cũng không có lỗi rõ ràng — một cái làm hỏng cả giao diện, cái kia vẽ thành ô vuông trắng.

## Bể phải cấu hình theo màn xấu nhất, không theo trung bình

- Giá trị mặc định của kho mã (24KB, cấu hình theo giao diện demo) không đủ cho trình đọc năm trang, bốn trang danh sách: đối tượng thường trú khoảng 90
  (trang danh sách 7 dòng × 2 nhãn, cộng các trang toàn màn khác). Khi mở trang "Giới thiệu" (văn bản dài + container cuộn) cấp phát thất bại,
  mà LVGL 9 không assert vì việc đó: cả giao diện hỏng thẳng.
- Giá trị khả dụng đo thực tế trên máy là **56KB** (`CONFIG_LV_MEM_SIZE=57344`). Log khi chạy sau đó báo bể 52372 byte,
  trang tiêu đề chiếm khoảng 32KB, dư địa là thật, sự cố cũng biến mất.
- Bẫy cấu hình: **LVGL 9 đã đổi tên khóa**. `CONFIG_LV_MEM_SIZE_KILOBYTES` đã bỏ, khóa chuẩn là
  `CONFIG_LV_MEM_SIZE` (byte). Chỉ viết khóa cũ sẽ giữ bể mặc định, và chỉ in một cảnh báo rất dễ bị lướt qua —
  triệu chứng trông như bug giao diện, chứ không phải bug cấu hình. Khi bắt đầu làm hãy in bể ra (`lv_mem_monitor()`) và đọc lại:
  tổng, đã dùng, rảnh, khối rảnh lớn nhất và tỷ lệ phân mảnh.

## Chứng minh tập con CJK phủ hết chữ trên màn hình

- Tập con sinh từ **dữ liệu** (toàn bộ kịch bản) cộng văn bản giao diện — tác phẩm này là 2708 code point của Noto Sans SC, làm thành
  phông bitmap 4bpp không nén (chiếm khoảng 0,32MB Flash; giải mã từng chữ, không chiếm RAM).
- Vì danh sách glyph đến từ dữ liệu, cổng kiểm tra **bắt buộc phải quét cả mã nguồn**. Có lần chỉ vì một chữ xuất hiện trong chú thích mã
  (U+5E27) đã báo thiếu chữ — nghiêm, nhưng đúng hướng: thêm một glyph tốn vài byte, thiếu một chữ tốn một ô vuông trên màn hình người chơi.
- Sau khi sinh đọc lại file C đã sinh, so từng pixel với kết quả raster hóa lại tại chỗ (bộ sinh tự đọc lại kiểm chứng),
  bắt được sự trôi dạt của bộ sinh; cùng kiểm tra đó cũng ngăn tập con bị thu nhỏ âm thầm khi kịch bản thay đổi.
- Nếu bộ đóng gói và bộ sinh phông dùng chung một kịch bản, hãy đưa cả hai vào cùng một cổng kiểm tra: thêm một chương mà không sinh lại phông,
  đúng là kiểu "gói tài nguyên đạt, chữ thành ô vuông".

## Liên quan

- [Kinh nghiệm giao diện mặt đồng hồ của Y2Lin](../y2lin/meter-ui-smoothing-and-layout.vi.md) — ghi từ phía giao diện
  "cạn bể gây màn trắng".
- [`asset-pack-field-drift.vi.md`](asset-pack-field-drift.vi.md) — một kinh nghiệm khác trong cùng lần phát hành:
  "dữ liệu sinh ra phải được kiểm chứng ở cả hai phía".
