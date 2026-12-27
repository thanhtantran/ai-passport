<p align="right">
  <strong>Tiếng Việt</strong> · <a href="lvgl-chinese-fonts.md">English</a>
</p>

# Hiển thị tiếng Trung trong LVGL: tích hợp và xử lý sự cố

Dùng hướng dẫn này khi thêm văn bản tiếng Trung, thay đổi phông chữ/cỡ chữ hoặc hiển thị nội dung từ người dùng/mạng. [Danh sách kiểm tra mã nguồn](coding-conventions.vi.md#中文字体与缺字排查) xác định các yêu cầu nghiệm thu; trang này cung cấp quy trình tích hợp cho phiên bản LVGL 9.5.0 đang được cố định trong kho mã này. Đây đều là ví dụ ứng dụng, không có nghĩa là cấu hình nền tảng đã bật sẵn các thiết lập này.

## 1. Phân biệt mã hóa, độ bao phủ glyph và lựa chọn kiểu

Để hiển thị đúng, cần đồng thời thỏa mãn các điều kiện sau:

| Lớp | Điều kiện bắt buộc | Biểu hiện lỗi thường gặp |
| --- | --- | --- |
| Đầu vào văn bản | UTF-8 hợp lệ, không cắt ngang ký tự nhiều byte | Hiển thị lỗi ngay cả khi phông chữ đúng |
| Tài nguyên phông chữ | Mọi điểm mã Unicode cần thiết đều có trong phông chữ hoặc chuỗi fallback | Tiếng Anh bình thường, tiếng Trung bị trống/ô vuông |
| Tích hợp biên dịch | Tệp nguồn phông chữ đã được biên dịch, liên kết và bật | Ký hiệu phông chữ chưa được định nghĩa, hoặc phông chữ dự kiến không hề được dùng |
| Kiểu của widget | Thành phần thực sự vẽ văn bản đang chọn phông chữ đó ở trạng thái hiện tại | Chỉ tiêu đề, hộp thoại hoặc mục đang được chọn hiển thị bất thường |
| Bố cục/vẽ | Màu sắc/độ mờ hiển thị được, không gian đủ, vòng đời phông chữ và bộ nhớ vẽ hợp lệ | Glyph có tồn tại nhưng văn bản bị cắt hoặc không nhìn thấy |

Montserrat 14/20 trong cấu hình mặc định không có glyph tiếng Trung. UTF-8 chỉ quy định cách giải mã văn bản, không cài đặt bộ chữ. Source Han Sans SC được tích hợp sẵn trong phiên bản LVGL này cũng chỉ là một tập con, không phải bộ chữ tiếng Trung đầy đủ. Phải kiểm tra đồng thời tài nguyên phông chữ và kiểu của widget; xem [Tổng quan phông chữ LVGL](https://docs.lvgl.io/9.5/main-modules/fonts/overview.html).

## 2. Kiểm tra cấu hình ứng dụng thực sự sử dụng

Trong `idf.py menuconfig`, tìm các ký hiệu sau và kiểm tra tệp `sdkconfig` được sinh ra:

```text
CONFIG_LV_TXT_ENC_UTF8=y
CONFIG_LV_USE_FONT_PLACEHOLDER=y
```

Hãy giữ bật ký tự thay thế cho glyph bị thiếu trong quá trình phát triển để vấn đề luôn hiển thị rõ. Tắt ký tự thay thế có thể biến phần chữ bị thiếu thành khoảng trắng, chứ không bổ sung glyph. Không sửa các tệp tiêu đề được sinh ra hoặc các tệp trong `managed_components/` để cưỡng ép ghi đè các cấu hình này.

Lưu tệp nguồn và tài nguyên văn bản dưới dạng UTF-8. Chuỗi thoát JSON cần được giải mã trước khi hiển thị, và đầu vào dùng mã hóa cũ cần được chuyển đổi tại ranh giới ứng dụng. Không cắt UTF-8 theo số byte tùy ý; vừa phải chừa chỗ cho ký tự NUL kết thúc, vừa phải bảo đảm vị trí cắt nằm trên ranh giới ký tự hoàn chỉnh. `lv_label_set_text()` sao chép chuỗi, còn `lv_label_set_text_static()` yêu cầu bộ đệm được truyền vào phải tiếp tục hợp lệ; không được để bộ đệm cục bộ trên stack hết phạm vi rồi vẫn dùng địa chỉ đó qua API sau.

Khi biên dịch cục bộ, hãy kiểm tra tệp `sdkconfig` ở thư mục gốc được sinh ra, không chỉ xem `sdkconfig.defaults`. Cổng kiểm tra chương trình cố định của kho mã sẽ sinh cấu hình cô lập từ các tệp defaults đã được theo dõi. Hãy ghi các thiết lập ứng dụng cố ý sử dụng vào tệp defaults đã được theo dõi của ứng dụng đó, rồi kiểm tra cả hai cấu hình theo [Biên dịch và kiểm tra](build-and-test.vi.md).

## 3. Phương án A: xác minh nhanh bằng tập con CJK tích hợp sẵn

Với thử nghiệm sơ bộ quy mô nhỏ, có thể bật trong cấu hình ứng dụng:

```text
CONFIG_LV_FONT_SOURCE_HAN_SANS_SC_16_CJK=y
```

Biên dịch lại, sau đó chỉ định rõ phông chữ này trên nhãn. Hàm dưới đây chỉ được gọi sau khi LVGL/màn hình đã khởi tạo, phải nằm trong tác vụ LVGL hoặc đang giữ `bsp_lvgl_lock()`; truyền vào đối tượng cha hiển thị được và có đủ không gian:

```c
#include "lvgl.h"

lv_obj_t *app_create_cjk_probe(lv_obj_t *parent)
{
    lv_obj_t *label = lv_label_create(parent);
    lv_obj_set_style_text_font(label, &lv_font_source_han_sans_sc_16_cjk,
                               LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_label_set_text(label, "\u4E2D\u6587 ABC 123");
    return label;
}
```

Các chuỗi thoát biểu diễn U+4E2D và U+6587, tức "中文", nhằm giữ ví dụ trong tài liệu tiếng Trung và tiếng Anh luôn nhất quán; mã nguồn UTF-8 hợp lệ cũng có thể viết trực tiếp chữ Trung. Phép thử này chỉ kiểm tra một số ký tự. Trước khi dùng cho sản phẩm, phải kiểm tra văn bản thực tế, dấu câu, tên riêng và đầu vào được hỗ trợ. Bật phông chữ không có nghĩa là chọn nó trên toàn cục; thiết lập phông chữ chủ đề/mặc định cũng không thay thế phông chữ được chỉ định rõ trên các widget hiện có.

## 4. Phương án B: sinh tập con ứng dụng có thể tái lập

Chuẩn bị phông chữ TTF/OTF được cấp phép cho phép sử dụng và có đủ các glyph cần thiết. Đặt tài nguyên có thể tái sử dụng trong `assets/fonts/`, ghi lại nguồn/giấy phép trong [README tài nguyên](../../../assets/README.vi.md). Cài đặt [công cụ chuyển đổi phông chữ chính thức](https://github.com/lvgl/lv_font_conv) với phiên bản cố định, ghi lại phiên bản và đối chiếu tham số bằng `lv_font_conv --help`.

Trước hết tạo thư mục tài nguyên, thay đường dẫn đầu vào bằng phông chữ thực tế, rồi chạy từ thư mục gốc của kho mã:

```bash
lv_font_conv \
  --font /path/to/licensed-cjk-font.otf \
  --range 0x20-0x7E,0x4E2D,0x6587,0xFF0C,0x3002 \
  --size 20 --bpp 4 --format lvgl --no-compress \
  --lv-font-name app_font_20 --lv-include lvgl.h \
  --output assets/fonts/app_font_20.c
```

Ví dụ chỉ yêu cầu ASCII in được, "中文", dấu phẩy toàn khổ và dấu chấm câu tiếng Trung, không phải danh sách ký tự của ứng dụng chính thức. Hãy thay dải mã bằng toàn bộ điểm mã cần thiết, hoặc dùng tham số `--symbols` của công cụ chuyển đổi để nhập văn bản thực tế. Glyph không có trong phông chữ nguồn sẽ không thể được tạo ra chỉ bằng cách liệt kê điểm mã; phải kiểm tra cảnh báo của công cụ chuyển đổi và phạm vi bao phủ của kết quả sinh ra, không được coi lệnh chạy thành công là glyph đã đầy đủ.

Đưa danh sách ký tự và lệnh chuyển đổi vào quản lý phiên bản. Sinh riêng cho từng cỡ chữ thực tế, dùng các tên khác nhau như `app_font_16`, `app_font_20`. Lần tích hợp đầu tiên chưa nên nén, tránh bộ giải mã/cấu hình không khớp; nếu sau này dùng phông chữ nén, hãy bật `CONFIG_LV_USE_FONT_COMPRESSED=y` và đo ảnh hưởng đến việc vẽ và bộ nhớ. Không nên bật toàn bộ các cỡ chữ hoặc cả họ phông chữ CJK chỉ để bổ sung một ký tự.

### Biên dịch và khai báo tệp nguồn được sinh

Đối với thành phần `main` của kho mã hiện tại, hãy thêm đoạn sau vào sau lệnh `idf_component_register(...)` hiện có trong `main/CMakeLists.txt`, không thay thế danh sách tệp nguồn hoặc phụ thuộc ban đầu:

```cmake
target_sources(${COMPONENT_LIB} PRIVATE
    "${CMAKE_CURRENT_LIST_DIR}/../assets/fonts/app_font_20.c"
)
```

Cũng có thể thêm tệp nguồn vào danh sách `SRCS` sẵn có của thành phần, chỉ cần chọn một trong hai cách. Không biên dịch trùng cùng một phông chữ, cũng không được dùng `#include` với tệp `.c` của phông chữ trong tệp nguồn khác. Trong tệp nguồn ứng dụng hoặc tệp tiêu đề phông chữ dùng chung, hãy bao gồm `lvgl.h` và dùng `LV_FONT_DECLARE(app_font_20)`; khai báo phải khớp với ký hiệu được sinh ra, bản thân khai báo không định nghĩa hay liên kết phông chữ. Nếu tạo riêng một thành phần phông chữ độc lập, thành phần đó phải khai báo phụ thuộc LVGL.

## 5. Kết nối văn bản với biểu tượng, không sửa phông chữ chỉ đọc

Nếu `app_font_20` có tiếng Trung và ASCII nhưng không có biểu tượng LVGL mà ứng dụng sử dụng, có thể fallback về Montserrat 20 đã được bật mặc định. Với phông chữ tĩnh được sinh như ở đây, hãy giữ một descriptor ghi được có cùng vòng đời với ứng dụng và khởi tạo một lần trước khi bất kỳ widget nào sử dụng nó:

```c
#include "lvgl.h"

LV_FONT_DECLARE(app_font_20);
static lv_font_t s_app_font_with_symbols;

void app_fonts_init(void)
{
    s_app_font_with_symbols = app_font_20;
    s_app_font_with_symbols.fallback = &lv_font_montserrat_20;
}

lv_obj_t *app_create_font_probe(lv_obj_t *parent)
{
    lv_obj_t *label = lv_label_create(parent);
    lv_obj_set_style_text_font(label, &s_app_font_with_symbols,
                               LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_label_set_text(label, "\u4E2D\u6587\uFF0C ABC 123\u3002 " LV_SYMBOL_OK);
    return label;
}
```

Hoàn tất khởi tạo LVGL trước, rồi gọi `app_fonts_init()`, cuối cùng mới tạo nhãn. Thao tác giao diện vẫn phải được thực hiện trong tác vụ LVGL hoặc bên trong `bsp_lvgl_lock()`. Sao chép nông descriptor ở đây chỉ áp dụng cho phông chữ bitmap tĩnh trong ví dụ, không phải cách sao chép dùng chung cho các engine phông chữ tải động. Descriptor và dữ liệu được tham chiếu phải tồn tại trong suốt thời gian sử dụng; không được cưỡng chế bỏ `const` của phông chữ gốc, cũng không được tạo vòng lặp fallback.

Fallback có hướng: ở đây sẽ tra phông chữ ứng dụng trước, chỉ dùng Montserrat khi thiếu glyph. Các chữ Trung vắng mặt ở cả hai phông chữ vẫn không thể hiển thị. Cỡ danh nghĩa giống nhau không bảo đảm đường cơ sở và chiều cao dòng giống nhau; phải kiểm tra các dòng trộn và chừa đủ chiều cao, khi cần thì sinh lại phông chữ có số đo tương thích. Nếu muốn tiếng Anh ưu tiên dùng một phông chữ khác, hãy điều chỉnh rõ hướng phông chữ chính/fallback thông qua descriptor do ứng dụng nắm giữ, rồi kiểm tra lại số đo và độ bao phủ.

Kiểm tra liên kết widget thực tế, không chỉ xem phông chữ màn hình/mặc định. `ui_pixel_label()` thiết lập phông chữ cục bộ, tiêu đề của `ui_pixel_screen_create()` dùng Montserrat 20, các nhãn menu/demo cũng có cấu hình Montserrat được chỉ định rõ. Ứng dụng mới nên tự triển khai hàm hỗ trợ giao diện/phông chữ của riêng mình. Widget phức hợp cần kiểm tra thành phần thực sự vẽ văn bản, cùng danh sách bật lên được tạo riêng; mọi trạng thái được focus, nhấn, chọn và vô hiệu hóa đều phải kiểm tra.

## 6. Xác minh độ bao phủ glyph, xác định phông chữ hiện tại

Hàm hỗ trợ dưới đây kiểm tra điểm mã Unicode, chứ không phải từng byte của UTF-8 hoặc hằng ký tự nhiều ký tự trong C:

```c
#include "lvgl.h"

bool app_font_has_glyph(const lv_font_t *font, uint32_t codepoint)
{
    if (font == NULL) return false;
    lv_font_glyph_dsc_t glyph = {0};
    return lv_font_get_glyph_dsc(font, &glyph, codepoint, 0)
        && !glyph.is_placeholder;
}
```

Với nhãn hiện có, hãy gọi `lv_obj_get_style_text_font(label, LV_PART_MAIN)` bên trong khóa LVGL để kiểm tra phông chữ thực tế nhận được, thay vì kiểm tra một ký hiệu phông chữ toàn cục không liên quan. Getter này phân giải theo trạng thái hiện tại; sau mỗi lần chuyển đổi trạng thái liên quan đều phải kiểm tra lại. Trả về thành công chỉ cho biết descriptor/fallback đã bao phủ glyph, không chứng minh việc giải mã bitmap và xuất ra màn hình thành công.

Giải mã toàn bộ văn bản cố định thành điểm mã Unicode, kiểm tra các ký tự thực sự cần thiết cho từng cỡ chữ/kiểu; các ký tự điều khiển như xuống dòng không đưa vào kiểm tra glyph in được. Ghi ký tự thiếu dưới dạng `U+XXXX`. Với tập con được sinh ở trên, nếu phông chữ nguồn có các glyph được yêu cầu thì U+4E2D/U+6587/U+FF0C/U+3002 phải vượt qua; U+9F98 cố ý không được thu thập, nên phải thất bại khi dùng Montserrat fallback trong ví dụ. Hãy thêm ca phản ví dụ có ký tự đã biết là thiếu để tránh kiểm tra độ bao phủ vượt qua vô điều kiện.

Nội dung động phải có quy ước rõ ràng: chỉ chấp nhận bộ ký tự đã khai báo, bổ sung glyph đã được xác minh, hoặc hiển thị ký tự thay thế/thông báo không hỗ trợ được thiết kế có chủ đích và hiển thị đúng. Không được âm thầm bỏ qua ký tự không xác định, cũng không được mô tả tập con menu cố định là hỗ trợ mọi tên riêng và văn bản từ mạng. Khi phạm vi hỗ trợ thay đổi, hãy sinh lại phông chữ và chạy kiểm tra độ bao phủ.

### Cổng kiểm tra độ bao phủ tĩnh

`./tools/validate.sh --static` sẽ chạy [`tools/check_glyphs.py`](../../../tools/check_glyphs.py). Nó đọc các điểm mã thực sự có trong phông chữ được sinh dưới `assets/fonts/` và `main/` từ bảng `lv_font_fmt_txt_cmap_t` (không phải các ký tự được yêu cầu khi sinh), thất bại khi chuỗi ký tự trong `main/` dùng ký tự không phải ASCII nằm ngoài phông chữ, và liệt kê từng ký tự thiếu theo dạng `tệp:dòng: U+XXXX`. Nó giải mã chuỗi thoát `\uXXXX`, kiểm tra nội dung `#define` và chuỗi định dạng `snprintf`, bỏ qua chú thích, khối `#if 0`, đường dẫn `#include`, cùng các chuỗi ký tự được truyền vào `ESP_LOG*`, `printf`, `puts` hoặc macro assert. Dòng không bao giờ hiển thị có thể thêm chú thích `glyph-check: ignore` để bỏ qua. Dự án không có phông chữ tích hợp sẵn (như nền tảng cơ sở này) sẽ báo `SKIPPED`.

Cổng kiểm tra này xem xét hợp của mọi phông chữ tích hợp sẵn, không thể xác định widget thực sự chọn phông chữ nào, không thấy văn bản được nối lúc chạy, nhập từ người dùng hoặc do mạng gửi xuống, và cũng không chứng minh glyph có thể vẽ đúng. Vẫn cần thực hiện kiểm tra theo từng phông chữ ở trên và kiểm tra trên thiết bị thật ở mục 8.

## 7. Xác định lỗi theo thứ tự

| Hiện tượng | Bước tiếp theo |
| --- | --- |
| undefined reference tới phông chữ | Kiểm tra chính tả ký hiệu, đăng ký tệp nguồn CMake, macro bật phông chữ, và khi dùng trong C++ thì có khai báo tương thích C hay không |
| Tệp phông chữ tồn tại nhưng giao diện không thay đổi | Kiểm tra phông chữ thực tế được chọn; sao chép tài nguyên hoặc khai báo ký hiệu đều chưa đủ |
| ASCII bình thường, tiếng Trung trống/ô vuông | Kiểm tra mã hóa, độ bao phủ theo từng điểm mã và chuỗi fallback thực tế; không tắt ký tự thay thế |
| Văn bản nội dung bình thường, tiêu đề/hộp thoại bất thường | Kiểm tra phông chữ cục bộ, thành phần widget, đối tượng con/hộp thoại được tạo riêng và ghi đè trạng thái |
| Kiểm tra glyph vượt qua nhưng vẫn trống | Kiểm tra định dạng bitmap/bộ giải mã, vòng đời phông chữ, màu sắc/độ mờ văn bản, cờ ẩn và lỗi cấp phát LVGL |
| Ký tự chồng lấn hoặc bị cắt trên/dưới | Kiểm tra chiều cao dòng, đường cơ sở, vùng cắt của đối tượng cha, chiều rộng/chiều cao nhãn và số đo fallback |
| Biên dịch thành công nhưng văn bản mới bất thường | Sinh lại toàn bộ tập con/cỡ chữ bị ảnh hưởng, kiểm tra cấu hình thực tế, và xác nhận thiết bị đang chạy bản dựng đích |

## 8. Ranh giới kiểm tra và bàn giao

Chạy [cổng kiểm tra đầy đủ của kho mã](build-and-test.vi.md) và kiểm thử độ bao phủ ký tự của chính ứng dụng. Dùng `idf.py size-components`/`idf.py size-files` để kiểm tra Flash/RAM tĩnh, đồng thời ghi lại free heap và largest free block khi giao diện thật và mạng được bật. Phông chữ nằm trong Flash chỉ đọc không đồng nghĩa với việc phân bổ toàn bộ bộ chữ vào heap, nhưng việc vẽ/tải/bộ đệm vẫn có thể cần RAM nội bộ.

Trên thiết bị thật, hãy kiểm tra từng trang, từng trạng thái với văn bản trộn/biểu tượng, văn bản dài, các cỡ chữ khác nhau và đầu vào động trong và ngoài phạm vi hỗ trợ. Cũng phải kiểm tra sau khi tạo lại trang và khởi động lại, không chỉ xem nhãn đầu tiên. Ghi lại phiên bản chương trình cố định, phiên bản phông chữ/công cụ chuyển đổi, danh sách ký tự kiểm thử, chụp ảnh khi cần, và liệt kê mọi vấn đề thiếu glyph hay bố cục. Khi chưa hoàn tất các kiểm tra này, hiển thị tiếng Trung vẫn thuộc trạng thái `Unverified`; việc kiểm thử host của nền tảng cơ sở hoặc biên dịch chương trình cố định thành công đều không thể xác minh hiệu ứng hiển thị thực tế của các ví dụ này.
