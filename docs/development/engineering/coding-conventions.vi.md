<p align="right">
  <strong>Tiếng Việt</strong> · <a href="coding-conventions.md">English</a>
</p>

# Quy ước mã (Coding Conventions)

- **Ngôn ngữ/phong cách**: C dùng thụt lề 4 dấu cách + ngoặc K&R, theo file lân cận; hàm/biến cục bộ `snake_case`, hằng số phần cứng công khai `BSP_*`, trạng thái trong file có tiền tố `s_`; API của BSP có tiền tố `bsp_`, điểm vào demo `demo_<feature>_<action>`; ký hiệu nội bộ ưu tiên `static`. Văn bản UI demo nền và tài liệu mặc định dùng tiếng Anh; UI ứng dụng có thể dùng tiếng Trung, nhưng phải hiện thực và kiểm chứng hỗ trợ phông chữ. Chú thích giải thích có thể dùng tiếng Trung và giữ thuật ngữ kỹ thuật tiếng Anh phổ biến; giữ các chú thích ghi giá trị thanh ghi phần cứng và ràng buộc bộ nhớ.
- **Bẫy khoảng trắng/ô vuông tiếng Trung**: trước khi thêm UI tiếng Trung phải hoàn tất [danh sách kiểm tra phông chữ](#中文字体与缺字排查); chỉ đổi chuỗi sang UTF-8 sẽ không bù được glyph còn thiếu.
- **Tái sử dụng thành phần sẵn có**: logic phần cứng tái sử dụng đặt trong `components/bsp`; menu/hoạt ảnh/tương tác nghiệp vụ/trang kiểm chứng đặt trong `main`. Đừng phát minh lại bánh xe, hãy theo API BSP sẵn có.
- **Ứng dụng phái sinh bắt buộc thiết kế lại UI**: không được dùng lại trang kiểm thử demo hiện tại hoặc vỏ giao diện `ui_pixel`, đổi tên, đổi màu không tính là thiết kế lại; theo [quy tắc bắt buộc thiết kế lại UI](../ai-guide.vi.md#二次开发-ui-强制重新设计). Giữ chủ đề sẵn có chỉ áp dụng khi bảo trì chính demo kiểm thử phần cứng nền, không áp dụng cho phát triển ứng dụng.
- **Mặc định pin góc trên phải**: giao diện người dùng mặc định hiển thị thông tin pin ở góc trên bên phải, trừ khi lập trình viên chỉ định vị trí khác hoặc nói rõ không cần. Đọc `bsp_battery_soc()` (khi cần dùng `bsp_battery_mv()`), hiển thị bằng biểu tượng pin nhỏ hoặc phần trăm; khi giá trị đọc là `-1` (không khả dụng) thì suy giảm êm. Tránh che nội dung của chính ứng dụng; khi bảo trì chủ đề nền còn phải tránh trang trí đám mây (`add_cloud`, khoảng `x≈188, y≈8`).
- **Yêu cầu chú thích (càng chi tiết càng tốt)**: mã nguồn dự án cần viết mô tả hàm, mô tả biến càng chi tiết càng tốt, bổ sung chú thích mã hoàn chỉnh.
  - **Mô tả hàm**: mọi hàm không tầm thường đều phải có chú thích, nêu: mục đích/trách nhiệm, ý nghĩa tham số, giá trị trả về, giá trị thất bại, tác dụng phụ, hành vi chặn, ngữ cảnh luồng/tác vụ, quyền sở hữu bộ nhớ, điều kiện gọi và thứ tự khởi tạo. Hàm liên quan phần cứng ghi thêm thao tác thanh ghi, ràng buộc thời gian và bẫy đã biết.
  - **Mô tả biến**: biến cấp module/file, macro, trường struct đều phải có chú thích ngữ nghĩa, nêu mục đích, phạm vi giá trị, vòng đời/quyền sở hữu, yêu cầu đồng bộ khi chia sẻ giữa các tác vụ. Chú thích hằng số phần cứng ghi nguồn (datasheet/đo thực tế/suy ra).
  - **Chú thích logic**: logic phức tạp, chuyển trạng thái máy trạng thái, điều kiện biên, phụ thuộc thời gian, điểm đồng thời/đồng bộ đều phải có chú thích giải thích "vì sao làm vậy", không chỉ "đã làm gì". Cấu hình thanh ghi, magic number, thao tác bit, tham số thời gian phải ghi ý nghĩa và căn cứ.
  - **Phạm vi**: thà chú thích hơi nhiều còn hơn để mã khó hiểu; áp dụng như nhau cho mã mới và mã sửa; chú thích dùng tiếng Trung, giữ thuật ngữ kỹ thuật tiếng Anh.
- **Đồng bộ kiểm thử**: khi viết mã hãy thêm ca kiểm thử mới đồng thời, hoặc sửa kiểm thử sẵn có bị ảnh hưởng bởi thay đổi lần này; nếu chưa có chỗ đặt kiểm thử tự động phù hợp, ghi rõ khoảng trống kiểm thử và đường kiểm chứng thủ công trong quy chuẩn dự án.
- **Thành phần bộ đệm**: nếu đưa vào thành phần bộ đệm (như bộ đệm NVS, bộ đệm bộ nhớ), mặc định đặt thời gian hết hạn; bộ đệm dài hạn cần nêu lý do giữ, rủi ro hết hạn và cơ chế dọn dẹp. Firmware hiện tại không chứa bộ đệm cần ràng buộc TTL, không cần xử lý riêng.
- **Ràng buộc tài nguyên**: ESP32-C3 không có PSRAM, trước khi tăng LVGL buffer / cấp phát âm thanh / ngăn xếp tác vụ hãy đối chiếu RAM nội; tổng heap trống đủ không bảo đảm có khối liền mạch đủ lớn.
- **Quan tâm công suất**: thiết bị này là sản phẩm đeo được dùng pin nhỏ, khi viết firmware hãy để ý công suất. Tránh để màn hình sáng lâu: khi màn hình rảnh hãy giảm sáng hoặc tắt đèn nền, kịp thời quay về trạng thái tiêu thụ thấp (light/deep sleep), đừng để nó sáng liên tục khi không có việc gì. Hướng dẫn liên quan giấc ngủ xem [`../hardware-design/AI_HARDWARE_DEVELOPMENT_GUIDE.md`](../../hardware-design/AI_HARDWARE_DEVELOPMENT_GUIDE.vi.md).

<a id="中文字体与缺字排查"></a>
## Phông chữ tiếng Trung và rà soát ký tự thiếu

Mục cấu hình, lệnh chuyển đổi, tích hợp CMake, mã fallback an toàn và ví dụ kiểm tra ký tự thiếu xem [hướng dẫn chi tiết hiển thị tiếng Trung trên LVGL](lvgl-chinese-fonts.vi.md).

Nền tảng bật Montserrat 14 và 20 trong [`sdkconfig.defaults`](../../../sdkconfig.defaults), cả hai đều không chứa glyph tiếng Trung. Vì vậy, dù chuỗi là UTF-8 đúng, tiếng Trung vẫn có thể hiển thị thành ô vuông hoặc trắng. Cổng nối tiếp in được tiếng Trung, máy tính có cài phông tiếng Trung, firmware biên dịch thành công, đều không chứng minh LVGL hiển thị được các chữ này.

### Trước khi phát triển hoặc sửa UI tiếng Trung

1. **Xác định rõ phạm vi ký tự.** Thu thập toàn bộ văn bản hiển thị, gồm tiêu đề, nút, gợi ý, trạng thái rỗng/lỗi, đơn vị, dấu câu và nội dung động. Phông chữ hoặc chuỗi fallback được chọn phải phủ hết chữ cái tiếng Anh, chữ số, dấu câu toàn chiều và biểu tượng `LV_SYMBOL_*` thực sự dùng. Khi văn bản thay đổi, tạo lại các cỡ chữ/tập con bị ảnh hưởng. Tập con CJK tích hợp sẵn hoặc tách từ văn bản UI cố định không bảo đảm phủ mọi tên tiếng Trung, SSID Wi-Fi, máy chủ/đầu vào người dùng; phải khai báo phạm vi ký tự hỗ trợ và chính sách xử lý rõ ràng cho ký tự ngoài phạm vi.
2. **Sinh tài nguyên có thể tái tạo.** Chọn phông chữ được phép cấp phép và phông gốc thực sự chứa glyph cần thiết. Ưu tiên sinh tập con theo cỡ chữ thực tế của ứng dụng, đừng nhét nguyên bộ font family. File nguồn/file sinh ra tái sử dụng được đặt trong `assets/fonts/`, và ghi vào [tài liệu tài nguyên](../../../assets/README.vi.md) giấy phép, phiên bản công cụ chuyển đổi, lệnh, danh sách ký tự, cỡ chữ và độ sâu bit. Kết quả sinh ra phải tương thích phiên bản LVGL được khóa trong [`dependencies.lock`](../../../dependencies.lock) (hiện là 9.5.0). Tùy chọn sinh xem [công cụ chuyển đổi phông chữ chính thức](https://github.com/lvgl/lv_font_conv); nền này không tự mang thư viện chữ tiếng Trung dành riêng cho ứng dụng.
3. **Biên dịch và thực sự chọn phông chữ.** Thêm file `.c` sinh ra vào `SRCS` CMake của thành phần sử dụng, khai báo ký hiệu phông chữ xuất ra bằng `LV_FONT_DECLARE`, rồi gán cho widget/bộ phận thực sự vẽ văn bản. Chỉ chép TTF/OTF hoặc `.c` vào `assets/` sẽ không tự động hoàn tất biên dịch, tải hay chọn dùng. Kiểm tra `CONFIG_LV_TXT_ENC_UTF8=y` trong `sdkconfig` được sinh; chỉ sửa giá trị mặc định không chắc cập nhật cấu hình đã có (xem [xây dựng và kiểm chứng](build-and-test.vi.md)).
4. **Kiểm tra ghi đè kiểu và fallback.** Sửa phông mặc định hoặc phông kế thừa được trên screen sẽ không ghi đè phông do widget con chỉ định rõ. Trong demo nền, `ui_pixel_label()` của `main/ui_pixel.c` đặt phông cục bộ, tiêu đề dùng rõ Montserrat 20; nhãn menu/demo cũng có mã chọn phông trực tiếp. Kiểm tra từng mục tiêu đề, nhãn, bộ phận widget cùng trạng thái focus/nhấn/vô hiệu. Văn bản trộn có thể dùng phông phủ toàn bộ glyph cần thiết, hoặc cấu hình rõ chuỗi fallback. Không được sửa mô tả phông trong Flash bằng cách ép bỏ `const`, không được tạo vòng lặp fallback, cũng không được giải phóng phông khi widget còn dùng nó.
5. **Đánh giá tài nguyên.** Sau khi sinh hãy kiểm tra Flash/RAM tĩnh, khi chạy kiểm tra free heap/largest free block, bao gồm cả tình huống mạng cùng bật. Dữ liệu phông bitmap hằng số có thể nằm trong Flash; tải động, giải mã và bộ đệm vẫn có thể tiêu tốn RAM. Đừng mù quáng mở rộng bể bộ nhớ LVGL hoặc bộ đệm hiển thị chỉ để giải quyết ký tự thiếu; thêm bộ nhớ không sinh ra glyph không có trong phông.

Ví dụ, sau khi sinh và liên kết `app_font_20` chứa glyph cần thiết, hãy chọn rõ nó. Ký hiệu này chỉ là ví dụ, không phải phông kho mã đã cung cấp. Thao tác đối tượng phải thực hiện trong tác vụ LVGL, hoặc giữ `bsp_lvgl_lock()`:

```c
LV_FONT_DECLARE(app_font_20);

/* Inside the application's UI creation function. */
lv_obj_t *label = lv_label_create(parent);
lv_obj_set_style_text_font(label, &app_font_20, LV_PART_MAIN | LV_STATE_DEFAULT);
lv_label_set_text(label, "\u4E2D\u6587 ABC 123");
```

### Thứ tự rà soát

| Hiện tượng | Kiểm tra ưu tiên |
| --- | --- |
| Tiếng Anh bình thường, tiếng Trung trắng hoặc ô vuông | Phông thực tế của widget và độ phủ fallback, đầu vào UTF-8 và `CONFIG_LV_TXT_ENC_UTF8`; tắt `CONFIG_LV_USE_FONT_PLACEHOLDER` chỉ ẩn gợi ý thiếu chữ, không sửa được chữ thiếu |
| Chỉ một số ký tự hoặc văn bản mới bất thường | Tập con thiếu chữ, dấu câu, phông theo từng cỡ chữ và nội dung động ngoài phạm vi hỗ trợ; sinh lại và liên kết tài nguyên bị ảnh hưởng |
| Nội dung bình thường, tiêu đề/nút hoặc trạng thái chọn bất thường | Phông chỉ định cục bộ, ghi đè chủ đề/trạng thái, và phông được bộ phận widget thực sự vẽ văn bản sử dụng |
| Độ phủ glyph đúng nhưng chữ vô hình hoặc bị cắt | Màu chữ/độ trong suốt, cờ ẩn, kích thước nhãn, chiều cao dòng, cắt xén của container cha và lỗi vẽ/cấp phát bộ nhớ; không được quy mọi nhãn trắng là lỗi phông |

### Nghiệm thu bắt buộc

- Với mọi phông/chuỗi fallback thực sự dùng, kiểm tra toàn bộ code point Unicode in được cần thiết. Trong API LVGL đang khóa, `lv_font_get_glyph_dsc()` phải thành công và `is_placeholder` là false; glyph thay thế không tính là phủ. Phải giải mã UTF-8 thành code point trước, không được kiểm tra theo từng byte. Ghi lại các code point chưa phủ, và đưa kiểm tra độ phủ có thể chạy lặp lại vào quy trình sinh phông của ứng dụng.
- Kiểm tra trên thiết bị thật mọi trang, trạng thái lỗi/rỗng, văn bản trộn tiếng Trung/Anh/số/dấu câu/biểu tượng, các cỡ chữ và trạng thái tương tác khác nhau, văn bản dài, và nội dung động trong ngoài phạm vi hỗ trợ. Xác nhận không có ô vuông, trắng, bị cắt và lệch đường cơ sở/chiều cao dòng fallback; không được chỉ dựa vào một nhãn thử hiển thị đúng để kết luận cả ứng dụng đạt.
- Khi bàn giao hãy ghi lại văn bản thử/phạm vi ký tự, cỡ chữ và thay đổi tài nguyên. Host tests nền không kiểm chứng độ phủ phông hay đầu ra màn hình của ứng dụng phái sinh. Khi chưa kiểm tra trên thiết bị thật, báo cáo `Device tests: NOT RUN`, và liệt kê rõ hiển thị tiếng Trung trong `Unverified`.

Ngữ nghĩa chọn phông và fallback xem [tổng quan phông LVGL 9.5](https://docs.lvgl.io/9.5/main-modules/fonts/overview.html), xử lý ký tự thiếu xem [bản cài đặt LVGL 9.5](https://github.com/lvgl/lvgl/blob/v9.5.0/src/font/lv_font.c).
