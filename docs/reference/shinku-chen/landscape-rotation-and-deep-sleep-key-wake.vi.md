<p align="right">
  <strong>Tiếng Việt</strong> · <a href="landscape-rotation-and-deep-sleep-key-wake.md">English</a>
</p>

# Xoay màn ngang và đánh thức bằng phím khi ngủ sâu

Kinh nghiệm rút ra từ lần phát hành **Bốn quân liên tiếp**: nó chạy trên màn ngang 320 × 240, và khi rảnh tự tắt máy đi ngủ. Hai việc đều rơi trên cùng một bo mạch — màn hình và ba phím dùng chung bộ chia ADC.

## Đặt phép xoay ở tầng LVGL, đừng đặt trong trang

Màn hình là ST7789P3 dọc 240 × 320. Ứng dụng cần màn logic ngang 320 × 240, nên `bsp_lvgl_set_landscape()` gọi `lv_display_set_rotation(disp, LV_DISPLAY_ROTATION_90)` sau `bsp_lvgl_init()`. Bản thân phép xoay không tốn gì: `esp_lvgl_port` nhận sự kiện đổi độ phân giải và sửa MADCTL của panel (MV cộng một mirror), panel tự làm phép biến đổi, không cần bộ đệm thêm cũng không tốn CPU.

Hai hệ quả kéo theo dễ bỏ sót:

- **Mọi trang phải đọc độ phân giải logic hiện tại.** Tầng truy cập hiển thị ghi màu đen vào bộ đệm nạp cục bộ để che bốn góc bo tròn. Mặt nạ này trước đây viết cứng `240 × 320`, dưới màn ngang sẽ âm thầm bôi đen một cạnh; giờ nó hỏi driver hiển thị kích thước logic, cùng bán kính 30px đều đúng cả dọc lẫn ngang.
- **Hướng xoay chỉ xác nhận được trên thiết bị.** MV+MX là xoay 90°, MV+MY là xoay cùng chiều 180° ngược lại; hướng nào là đúng phải xem cách cầm sản phẩm. Đặt hằng số này ở một chỗ và ghi chú "hình bị lộn ngược thì đổi sang cái kia", rồi xem trên phần cứng, chứ không suy đoán từ datasheet.

Giao diện phải dựng sau khi xoay: chạy bố cục trước rồi mới xoay sẽ tính hình học theo kích thước dọc một lần, và phải đợi lần dựng lại tiếp theo mới đúng.

## Đánh thức GPIO mức thấp có thể đã thỏa trước khi vào ngủ

Ba phím dùng chung một chân ADC qua bộ chia điện trở (GPIO0), đó cũng là nguồn đánh thức ngủ sâu duy nhất của bo này. Chúng ta trang bị đánh thức mức thấp bằng `esp_deep_sleep_enable_gpio_wakeup(1ULL << 0, ESP_GPIO_WAKEUP_GPIO_LOW)`, kết quả là thiết bị vừa ngủ chưa được một giây đã tự tỉnh.

Nguyên nhân gốc ở chân nối chứ không ở nguồn đánh thức: **chỉ cần ADC còn chiếm GPIO0, mức logic số của nó đọc ra 0**, kể cả khi bo đã gắn điện trở kéo lên ngoài 10 kΩ. Bộ so mức thấp dựa trên giá trị này đã thỏa ngay lúc chip vào ngủ sâu.

Cách sửa gồm hai bước, đều đặt trong BSP:

1. Trước khi ngủ nhả ADC unit dùng chung, trả chân về đầu vào số thường và bật kéo lên (`bsp_button_prepare_deep_sleep()`). Hàm này trả lại mức chân, bên gọi dựa vào đó từ chối vào ngủ khi phím đang được giữ.
2. Ghi mức này vào log, và để lại một dấu trong bộ nhớ RTC, để lần khởi động sau phân biệt được "thức dậy thật từ ngủ sâu" với khởi động lạnh/khởi động lại.

Sau khi sửa, khi không bấm phím chân đó đọc ra 1, thiết bị giữ ngủ ổn định; khi nhấn phím `esp_sleep_get_wakeup_cause()` báo đánh thức GPIO. Lưu ý ESP32-C3 không có API RTC-IO cổ điển (`SOC_RTCIO_PIN_COUNT` bằng 0), cấu hình kéo lên GPIO thường là lựa chọn duy nhất.

## Ngưỡng thời gian phím nên đặt trong header cấp bo

Giá trị mặc định của thành phần button (phán định nhấp 180ms, nhấn giữ 1500ms) làm trò chơi trông chậm chạp. Giờ BSP lấy hai giá trị này từ `bsp_pins.h`, để cùng chỗ với cửa sổ điện áp — sự thật điện học và cảm giác nhập liệu ở cùng một chỗ được rà soát.
