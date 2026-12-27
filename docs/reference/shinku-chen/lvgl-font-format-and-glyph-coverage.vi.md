<p align="right">
  <a href="lvgl-font-format-and-glyph-coverage.md">English</a> · <strong>Tiếng Việt</strong>
</p>

# Bẫy định dạng glyph LVGL và cổng chống thiếu chữ

Tổng kết sau khi phát hành **trình đọc ATRI**: giao diện tiếng Trung của dự án cần một tập con phông 16px phủ 2.770
code point (khoảng 0,39 MB Flash, 4bpp, không nén), nguồn là gói tài nguyên kịch bản cộng văn bản giao diện của chính ứng dụng.

## `FORMAT0_FULL` khiến LVGL 9.6 sụp, TINY và SPARSE_TINY thì không

Phông bản đầu dùng bố cục lớn nhất (`render_mode=FULL`, tức bảng mô tả ký tự dày đặc). Biên dịch liên kết đều bình thường,
chuỗi cũng là UTF-8 hợp lệ — nhưng thiết bị sụp ngay trong bước tra ký tự trước lần vẽ nhãn tiếng Trung đầu tiên. Sinh lại cùng dữ liệu điểm ảnh đó thành:
ASCII dùng `FORMAT0_TINY`, phần còn lại dùng `SPARSE_TINY` (mảng code point có thứ tự + mảng chỉ số tương ứng),
hành vi không đổi chút nào, sụp biến mất.

Với bất kỳ tập con CJK nào, bố cục thưa vốn cũng tiết kiệm hơn: bảng vị trí chỉ liệt kê những code point thực dùng, 2.770 chữ không cần
một bảng dày đặc 20.992 mục. Hãy coi "định dạng ký tự" là một phần của công việc chuyển giao, chứ không phải chi tiết của bộ sinh — trước khi dựng các
giao diện khác, hãy dùng một chuỗi tiếng Trung thật để kiểm chứng nó trên thiết bị.

## Kiểm chứng "phông tạo ra", chứ không phải "công cụ tạo phông"

Mọi vấn đề phông trong dự án này đều được bắt bằng hai kiểm tra rẻ tiền:

- **Đọc lại từng pixel**: sau khi sinh mã C then phân tích lại, đối chiếu từng bit điểm ảnh của mỗi chữ với kết quả raster hóa FreeType sinh ra nó
  từng điểm. Như vậy bug của bộ sinh sẽ làm build thất bại, chứ không hiện thành chữ nhòe trên màn hình.
- **Kiểm tra độ phủ trên mã nguồn**: trích tất cả ký tự không ASCII trong chuỗi literal của ứng dụng, khẳng định chúng đều có trong danh
  sách ký tự. Sau này thêm một dòng giao diện có ký tự chưa ánh xạ sẽ thất bại ở giai đoạn cổng tĩnh — rẻ hơn nhiều so với phát hiện một
  ô vuông trên thiết bị.

Danh sách ký tự commit dưới dạng file văn bản, để giai đoạn cổng không cần toolchain phông.

## Kinh nghiệm bộ sinh

- `lv_font_conv` 1.5.3 dưới Node.js mới hơn sẽ ghi ra bitmap hỏng, trên thiết bị biểu hiện thành màn hình đầy nhiễu. Một bộ sinh
  trong kho mã "lỗi là báo to" đáng tin hơn là ghim Node.js vào bản cũ.
- Phông nguồn được khởi tạo theo trọng lượng cần (từ phông biến đổi lấy `wght=400`), `.ttf` không vào kho mã; chỉ commit file
  C sinh ra và danh sách phủ.
- In mức dùng bể nhớ LVGL trong log khởi động. Trang "Giới thiệu" của cùng dự án từng làm cạn bể mặc định, cả màn hình hỏng và không hồi phục trước khi
  khởi động lại; nâng lên 56KB thì bình thường, mà log khởi động có thể phơi bày việc này trước khi người dùng gặp phải.
