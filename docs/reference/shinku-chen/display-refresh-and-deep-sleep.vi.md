<p align="right">
  <strong>Tiếng Việt</strong> · <a href="display-refresh-and-deep-sleep.md">English</a>
</p>

# Làm mới hiển thị và ngủ sâu trên ESP32-C3 (không PSRAM)

Đúc kết sau khi phát hành firmware một ứng dụng "Hôm nay ăn gì". Đây là kinh nghiệm chung, có ích cho upstream, áp dụng được cho mọi
ứng dụng AI Passport, chứ không phải tùy biến riêng của fork.

> **Trạng thái kiểm chứng.** Mục "Đánh thức GPIO khi ngủ sâu trên ESP32-C3" đã được kiểm chứng trên thiết bị thật với firmware "Móc khóa hiệu ứng âm thanh" của dự án này
> (commit `63f0ebd`): rảnh 5 phút thì vào ngủ, phím bất kỳ đánh thức vào lại ứng dụng. Các sự kiện còn lại (thứ tự byte LCD,
> đặc trưng sụp LVGL) vẫn đến từ quan sát của chính dự án, chưa kèm commit/tag nguồn cố định, phiên bản bo mạch thử chính xác hay
> đo lường tái hiện, hãy coi là ghi chú hiện trường chưa kiểm chứng.

## Vẽ trực tiếp một hình chữ nhật ảnh

Với giao diện chỉ cần vẽ lại vùng ảnh cố định mỗi khung, bỏ qua đường vẽ lại cục bộ của LVGL và điều khiển trực tiếp panel LCD
dễ kiểm soát hơn:

- `bsp_display_panel()` lộ `esp_lcd_panel_handle_t`; dùng
  `esp_lcd_panel_draw_bitmap(panel, x1, y1, x2, y2, color_data)` **chỉ đẩy hình chữ nhật ảnh**.
- Tầng panel **không** đổi thứ tự byte (swap là cờ của `esp_lvgl_port`), nên đường SPI ST7789
  phải đẩy **RGB565 big-endian**.
- Ảnh bitmap chỉ mục LVGL I8 **do dự án này sinh** nhúng bảng màu 256×4 (B,G,R,A) ngay trước byte chỉ mục pixel;
  dùng bộ đệm dòng nhỏ giải mã từng dòng thành RGB565, tránh chiếm RAM cả khung trên mẫu không PSRAM. Bố cục bảng màu đó là
  quy ước I8 của LVGL trong dự án này, không phải quy tắc chung cho mọi dữ liệu I8.
- Tùy chọn hai lượt xen kẽ (dòng chẵn trước, dòng lẻ sau) làm mỗi lượt SPI giảm nửa số pixel, đổi lại có xé hình thấy được — hợp để A/B
  so tốc độ và xé hình.
- Để gốc (x, y) của hình chữ nhật ảnh dùng chung giữa bố cục LVGL và vẽ trực tiếp, bảo đảm hai đường nhất quán.

## Đánh thức GPIO khi ngủ sâu trên ESP32-C3

ESP32-C3 **không có** đánh thức EXT0/EXT1. Dùng `esp_deep_sleep_enable_gpio_wakeup()` đánh thức trên
RTC GPIO. Nút ADC của bo này là GPIO0, có kéo lên ngoài 10k (bình thường cao), nên đánh thức **mức thấp**
(`ESP_GPIO_WAKEUP_GPIO_LOW`) kích hoạt khi nhấn bất kỳ phím nào.

> **Bẫy (đã kiểm chứng trên thiết bị thật).** Tham số thứ nhất của `esp_deep_sleep_enable_gpio_wakeup()` là
> **bitmask chân**, không phải số chân. Nếu truyền `GPIO_NUM_0` (giá trị 0), hàm coi `gpio_pin_mask == 0`
> là không hợp lệ, trả thẳng `ESP_ERR_INVALID_ARG`, **không nguồn đánh thức nào được cấu hình**; rồi bỏ qua giá trị trả về
> gọi `esp_deep_sleep_start()`, đó là một lần ngủ sâu không có nguồn đánh thức — kéo GPIO0 xuống thấp mãi mãi
> không đánh thức được (biểu hiện là "ngủ rồi bấm không tỉnh"). Phải truyền `1ULL << GPIO_NUM_0`, và phán định + ghi log giá trị trả về,
> thất bại thì ghi log chứ không lặng lẽ ngủ chết. Khi xử lý "ngủ rồi bấm không tỉnh", trước tiên xác nhận nguồn đánh thức có thực sự được cấu hình không.

- Thứ tự: trước tiên dùng `gpio_config()` cấu hình GPIO đó thành đầu vào số, rồi
  `esp_deep_sleep_enable_gpio_wakeup(1ULL << GPIO_NUM_0, ESP_GPIO_WAKEUP_GPIO_LOW)`,
  cuối cùng `esp_deep_sleep_start()`.
- `esp_deep_sleep_start()` không trả về; thức dậy là ứng dụng khởi động lạnh, cần khởi tạo lại các
  ngoại vi mà ngủ sâu đã thay thế và handle nút ADC. Ngủ sâu ESP32-C3 làm console USB-Serial/JTAG mất hiệu lực (thao tác cổng báo
  "thiết bị không nhận lệnh này"); sau khi bật lại console hồi phục, log khởi động in lý do đánh thức từ `esp_sleep_get_wakeup_cause()`
  — đó là cách xác nhận đánh thức GPIO trên thiết bị thật.
- Lưu ý ESP-IDF 5.5.3 mặc định bật điện trở nội của RTC GPIO
  (`CONFIG_ESP_SLEEP_GPIO_ENABLE_INTERNAL_RESISTORS=y`), sẽ chồng thêm kéo lên nội bên trên kéo lên ngoài 10 kΩ. Nếu ý định là
  **chỉ** dựa vào kéo lên ngoài, cần tắt rõ cấu hình đó — hành vi này chưa được kiểm chứng trên thiết bị thật.
- Chỉ đánh thức bằng hẹn giờ sẽ gây khởi động lại định kỳ, không phải "tắt máy" thật; ý định là ngủ đến khi người dùng thao tác thì nên dùng
  đánh thức GPIO.

## Dùng sai kiểu đối tượng LVGL và đặc trưng sụp của nó

Truyền một `lv_obj_t*` không phải label (như panel) cho `lv_label_set_text()` sẽ phá heap:
LVGL coi đối tượng đó là label, giải phóng một con trỏ văn bản rác, lỗi trong `lv_tlsf_block_size` —
`Load access fault`, `MTVAL` gần một offset nhỏ (như `0x68`), và khởi động lại lặp mãi. Hãy lưu trong một biến riêng
`lv_obj_t*` thực sự được `lv_label_create()` tạo ra và dùng biến đó, chứ không dùng container.
