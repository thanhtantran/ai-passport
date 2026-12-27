<p align="right">
  <strong>Tiếng Việt</strong> · <a href="three-key-reader-interaction.md">English</a>
</p>

# Tương tác trình đọc ba phím trên AI Passport

Rút ra từ lần phát hành **trình đọc 《Saya no Uta》**, đo trên thiết bị thật với log cổng nối tiếp mở. Dùng chung được cho mọi ứng dụng ba phím trên bo mạch này.

> **Trạng thái kiểm chứng.** Các hành vi dưới đây đều đã quan sát trên thiết bị thật với firmware phát hành: chuỗi sự kiện của driver phím chụp trực tiếp từ log cổng nối tiếp,
> danh sách, cổng trang cảnh báo và hành vi tua nhanh đều được thao tác thực tế trên thiết bị để kiểm chứng.

## Driver phím gộp các lần nhấn nhanh — phải xử lý nhấp đôi

`iot_button` gộp các lần nhấn rơi trong cửa sổ nhấn ngắn của nó thành một nhóm. Hai lần nhấp nhanh sinh ra
`PRESS_UP`, `PRESS_UP`, rồi một `BUTTON_DOUBLE_CLICK`; callback nhấp một lần của hai lần nhấp này **không** được gửi bù.
Nên ứng dụng chỉ xử lý `SINGLE_CLICK` sẽ âm thầm mất những nhập liệu mà người đọc thấy hoàn toàn bình thường (bấm liên tục để tiến hội thoại).
Từ 3 lần nhấn trở lên trong cửa sổ sinh ra `BUTTON_MULTIPLE_CLICK`, mặc định cũng chưa đăng ký.

Quy tắc thực dụng: xử lý `BSP_BTN_DOUBLE` như một lần nhấp thường; nếu ứng dụng cần biết số lần nhấn liên tiếp,
mới đăng ký `MULTIPLE_CLICK` theo số lần nhấn rõ ràng. Cách xác nhận nhanh nhất là log: in tên phím và tên sự kiện cho mỗi sự kiện nhấn không phải thô,
chuỗi sự kiện sẽ lộ ngay hành vi gộp.

```text
I (24200) saya: <Phím> Lên <Sự kiện> Nhả
I (24420) saya: <Phím> Lên <Sự kiện> Nhả
I (24545) saya: <Phím> Lên <Sự kiện> Nhấp đôi      ← hai lần nhấp chỉ đến một sự kiện
```

(Ghi chú: firmware in sự kiện bằng ngôn ngữ của dự án; trên đây chú thích theo thứ tự tiếng Anh. Tìm tên sự kiện nhấp đôi trong log là thấy hành vi gộp.)

## "Giữ để lặp lại" cần ngưỡng nhấn giữ + sự kiện nhả

Đăng ký đồng thời `BUTTON_LONG_PRESS_START` và `BUTTON_PRESS_UP`: nhấn giữ 1 giây bắt đầu tua nhanh, nhả tay thì dừng.
Nếu giữ ngưỡng 300 ms thì gần như không thể nhấn một lần mà không kích hoạt tua nhanh — nên ngưỡng nhấn giữ là tham số tương tác,
không chỉ là chi tiết driver (BSP của bo này dùng `BSP_BTN_LONG_MS = 1000`).

## Con trỏ danh sách đừng quay vòng

Danh sách quay vòng, nhấn "xuống" ở dòng cuối sẽ nhảy lên dòng đầu; người dùng sẽ mô tả biểu hiện này là "phím lên xuống bị ngược",
trông như bug phần cứng hay ánh xạ, thực ra ánh xạ không sai. Chỉ cần kẹp ở hai đầu, danh sách hai lựa chọn cũng vậy:
nhấn "lên" ở mục đầu thì đứng yên tại chỗ.

## Trang cảnh báo lần đầu bật máy: đọc hết mới cho qua

Với cảnh báo nội dung bắt buộc phải thực sự được đọc, đưa chính văn vào container `LV_LABEL_LONG_WRAP` để cuộn,
và dùng `lv_obj_get_scroll_bottom()` (gọi `lv_obj_update_layout()` trước) để phán định đã đọc hết chưa:

- Chưa đọc hết thì hiện nhắc "cuộn đọc đến đáy", và nhấn OK chỉ lật một màn xuống, không vào ứng dụng;
- Đọc hết rồi thì đổi nhắc thành "nhấn OK để tiếp tục", mới nhận phím đó.

Nhắc cuộn chỉ hiện khi nội dung thực sự vượt khung, nếu không sẽ tạo cảm giác "cuộn được mà chẳng có gì xem".
Cùng bộ hàm phụ trợ này cũng dùng cho trang "Giới thiệu".

## Để hình học màn hình độc lập với nội dung

Hai quy tắc sắp chữ được giữ lại qua rà soát trên thiết bị thật: hộp văn bản cho chiều cao cố định và chừa lề dưới,
thay vì để nó sát mép màn hình (nếu không dòng cuối dính vào viền); tên người nói đặt ngoài hộp văn bản
(phía trên hộp, trong vùng hình), như vậy tên dài không đẩy chính văn đi mất. Hai điểm này làm đúng lúc build rất dễ,
phát hiện trên thiết bị mới thì rất phiền.
