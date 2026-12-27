<p align="right">
  <a href="README.md">English</a> · <strong>Tiếng Việt</strong>
</p>

# Trình đọc 9-nine- Kokoiro

Trình đọc tiểu thuyết hình ảnh ngang 320×240 trên AI Passport, mang trọn cốt truyện của 《9-nine- Kokoiro》
(Episode 1), các biểu cảm sai khác, CG, hình chủ lực tiêu đề và hai bản BGM, hoàn toàn ngoại tuyến.

## Quy mô

- 17 chương, 74 node cốt truyện, 8.049 khung hội thoại.
- 5 bộ lựa chọn / 9 lựa chọn; 2 kết cục (loop end lần chơi thứ nhất, true end lần thứ hai).
- 15 biến trạng thái (gồm 5 khóa vĩnh viễn); 22 bộ / 73 ảnh sai khác CG, 17 mốc chương đã đọc.

## Thao tác

| Phím | Khi đọc | Danh sách / lựa chọn |
| --- | --- | --- |
| Nhấn ngắn OK / UP / DOWN | Sang ngay; câu dài đi theo đơn vị phân trang | Di chuyển / Xác nhận |
| Nhấn giữ OK | Mở menu | Quay lại |
| Nhấn giữ UP | Mỗi nhịp 50 ms sang một câu; dừng ở lựa chọn, kết cục và OP | - |
| Nhấn giữ DOWN | Bật/tắt tự động đọc | - |

## Ghi chú hiện thực

- 30 ô lưu thủ công lưu node, chỉ số khung, trang văn bản và biến vòng chơi hiện tại, bản ghi thưa, kiểm tra CRC32,
  và gắn với danh tính gói tài nguyên.
- Tiến độ vĩnh viễn (`loop_my`, `loop1`, `true`, `clear_true`, `titleBg`) lưu trong bản ghi NVS
  riêng; đọc lưu, quay lui hoặc xem trước chương không rollback kết cục đã hoàn thành.
- Sân khấu 320×180 giải mã nội bộ theo 256×144, rồi hiển thị phóng 1,25×, phía dưới là hộp thoại 60 px.
- Phòng trưng bày phát OP từ gói tài nguyên cục bộ: nguồn 599 khung / 6 fps, firmware phát 300 khung / 3 fps, và dùng
  âm thanh gốc.

## Phát hành

- Nhánh: `feature/nine-kokoiro-20261125`
  (<https://github.com/Shinku-Chen/ai-passport/tree/feature/nine-kokoiro-20261125>)
- Release: `v1.0.0-nine-kokoiro`
  (<https://github.com/Shinku-Chen/ai-passport/releases/tag/v1.0.0-nine-kokoiro>)
- Mục cộng đồng: <https://ai-passport.folotoy.cn/plays/9-nine>
- Firmware: `FoloToy-AI-Passport-full.bin`, **5.405.040 B** (ảnh hợp nhất)

## Nguồn gốc

- Nguồn: [`xuanyide01/9-nine-rw5`](https://github.com/xuanyide01/9-nine-rw5),
  commit cố định `6a8907a5ae576f4377abe4b74f15bd9af13efe07`.
- Khung: `feature/galgame-framework` của fork này.
