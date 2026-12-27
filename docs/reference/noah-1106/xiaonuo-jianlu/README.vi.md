<p align="right">
  <a href="README.md">English</a> · <strong>Tiếng Việt</strong>
</p>

# Xiaonuo Jianlu (Danh sách AI bằng giọng nói)

Một hệ thống ghi chú AI biến AI Passport thành thẻ danh sách giọng nói "ghi bất cứ lúc nào, tự sắp xếp bất cứ lúc nào".
Giữ OK để nói — máy chủ trung chuyển giọng nói thành văn bản và dùng AI phân loại thành thẻ ghi vắn tắt; danh sách trình bày
dưới dạng một chồng thẻ, đồng bộ thời gian thực giữa thẻ, giao diện Web và trợ lý AI.

## Thông tin phát hành

- **Tiêu đề**: Xiaonuo Jianlu · Danh sách AI vừa nói vừa ghi / Xiaonuo Jianlu · Talk-to-Note AI Lists
- **Giới thiệu**: Giữ thẻ nói một câu, nó nghe hiểu, phân loại, sinh thẻ ghi vắn tắt; danh sách xếp chồng trên màn hình như một chồng
  thẻ thật. Mất mạng vẫn ghi được (âm thanh lưu cục bộ phát lại được), kết hợp máy chủ mã nguồn mở đồng bộ đa thiết bị.
- **Bìa**: `hero-cover.jpg` (JPEG, 1152×1536); ảnh kèm `card-recording-cover.jpg`,
  `card-confirm-cover.jpg` (JPEG, 1152×1536).

## Chức năng

- **Giữ để nói ghi nhanh**: giữ OK nói rồi thả, âm thanh lưu vào phân vùng SPIFFS và phát dòng lên máy chủ tự lưu trữ
  của bạn; máy chủ qua ASR phiên âm, LLM function calling tạo/sắp xếp ghi vắn tắt (loại, tiêu đề, nhãn,
  tóm tắt), trang xác nhận hiển thị thẻ mới.
- **Danh sách thẻ xếp chồng**: danh sách trình bày như một chồng thẻ — thẻ trên cùng là thẻ lớn (huy hiệu loại, tiêu đề, tóm tắt, nhãn,
  ngày), các thẻ sau thu nhỏ và mờ dần; UP/DOWN lật thẻ có hiệu ứng bay ra, OK hoàn thành thẻ trên cùng.
- **Chế độ ngoại tuyến**: khi máy chủ/mạng không tới được, tải ảnh chụp cục bộ duyệt bình thường, tích chọn ghi "chờ đồng bộ" xếp hàng,
  bản ghi ngoại tuyến vào hàng dạng thẻ giữ chỗ ("Âm thanh · chưa nhận dạng", phát lại cục bộ được); sau khi nối mạng toàn bộ tự đồng bộ.
- **Cấu hình mạng**: BLUFI (ứng EspBlufi) truyền thông tin Wi-Fi (lưu NVS); máy chủ qua mDNS
  (`_xiaonuo._tcp`) tự động phát hiện trong LAN, không cần cấu hình thủ công. Nhấn giữ UP để cấu hình lại.
- **Tiết kiệm điện**: 60 giây rảnh tắt màn hình, 10 phút ngủ nhẹ (light sleep), phím bất kỳ đánh thức và cử chỉ đánh thức không kích hoạt nghiệp vụ.
- **Máy chủ**: dịch vụ Express + SQLite mã nguồn mở
  (<https://github.com/noah-1106/xiaonuo-jianlu>), lớp thích ứng LLM/ASR tương thích OpenAI,
  giao diện Web, điểm cuối MCP, Agent Skill — một nguồn dữ liệu, bốn cửa vào.

## Tương tác

Ba phím điều khiển. Thanh trên hiển thị tiêu đề và pin.

- **UP / DOWN**: lật chồng thẻ (văn bản dài phân trang).
- **OK**: hoàn thành thẻ trên cùng / xác nhận / phát lại âm chưa nhận dạng.
- **OK nhấn giữ ≥0,5s**: giữ để nói, thả để gửi.
- **OK nhấp đôi**: làm mới thủ công.
- **UP nhấn giữ**: cấu hình lại mạng (sau xác nhận xóa Wi-Fi và thông tin máy chủ đã lưu).

## Điểm kỹ thuật (giá trị tham khảo)

- **Tách cấu hình mạng và nối mạng**: theo ngân sách bộ nhớ đo thực tế của ứng dụng này, hai ngăn xếp không bao giờ cùng trực tuyến —
  khi driver Wi-Fi thường trú heap chỉ còn ~42KB, còn khởi động NimBLE cần ~58KB (ESP32-C3,
  ESP-IDF 5.5.3, đo thực tế với cấu hình ứng dụng này), nên trạng thái cấu hình dùng thuần BLE nhận thông tin lưu NVS rồi khởi động lại,
  đi đường thuần Wi-Fi. Đây là giới hạn ngân sách của ứng dụng này chứ không phải giới hạn phần cứng — cấu hình tinh gọn hơn hoặc
  model có PSRAM có thể chạy cả hai cùng lúc.
- **mDNS dưới router khắt khe**: một số router không chuyển tiếp trả lời multicast tới thiết bị, quy trình phát hiện dùng truy vấn
  mDNS viết tay ép trả lời unicast trực tiếp (RFC 6762 §8.1); máy chủ dùng responder cấp hệ thống phát quảng bá bảo đảm tương thích.
- **Watchdog miền làm việc**: tác vụ chỉ đăng ký TWDT khi làm việc, hủy đăng ký khi rảnh — rảnh không bao giờ kích nhầm,
  vào/ra light sleep tháo/gắn đồng bộ chống race condition.
- **Phông tiếng Trung của ứng dụng**: tập con CJK tích hợp chỉ 1187 chữ, không đủ cho văn bản tùy ý của ASR; dùng
  `lv_font_conv` sinh từ Noto Sans SC (OFL) phông 16px phủ GB2312 (khoảng 7 nghìn chữ)
  và ghi lệnh tái tạo cùng kho mã; emoji bị bỏ lặng lẽ ở tầng glyph.
- **Kỷ luật bộ nhớ không PSRAM**: bộ đệm DMA âm thanh cấp phát trước lúc khởi động khi heap dư dả (cấp phát muộn chính là
  gốc rễ ghi âm bị treo), HTTP dùng bộ đệm tĩnh có biên trong tác vụ riêng, heap ổn định giữ khoảng 33KB.

## Mã nguồn

- **Firmware**: <https://github.com/noah-1106/ai-passport/tree/feature/xiaonuo-jianlu>,
  điểm vào `main/jianlu_app.c` (UI `main/jianlu_ui.c`, ghi âm `main/jianlu_capture.c`,
  cấu hình mạng `main/jianlu_provision.c`)
- **Máy chủ**: <https://github.com/noah-1106/xiaonuo-jianlu> (Express + SQLite,
  giao diện Web, MCP, Agent Skill)
