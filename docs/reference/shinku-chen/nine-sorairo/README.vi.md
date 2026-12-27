<p align="right">
  <a href="README.md">English</a> · <strong>Tiếng Việt</strong>
</p>

# Trình đọc 9-nine- Sorairo

Trình đọc tiểu thuyết hình ảnh ngang 320×240 trên AI Passport, mang cốt truyện, mỹ thuật, âm nhạc và OP đầy đủ của 《9-nine- Sorairo》
(Episode 2), hoàn toàn ngoại tuyến, và cung cấp lối vào OP độc lập trong phòng trưng bày.

## Quy mô

- 56 node cốt truyện, 10.385 khung văn bản, 21 chương.
- 4 bộ lựa chọn / 7 lựa chọn, 2 bản ghi kết cục.
- 1.102 ảnh, 22 bộ / 72 ảnh sai khác CG; OP 623 khung @5fps (124,66 giây).
- Âm thanh là IMA ADPCM đơn kênh 12 kHz, gồm bản nhạc tiêu đề và nhạc OP.

## Thao tác

| Phím | Khi đọc | Danh sách / lựa chọn |
| --- | --- | --- |
| Nhấn ngắn OK / UP / DOWN | Sang trang; khi đang gõ chữ thì hoàn tất trước, câu dài chia trang | Di chuyển / Xác nhận |
| Nhấn giữ OK | Mở menu | Quay lại |
| Nhấn giữ UP | Tua nhanh; dừng ở lựa chọn và kết cục | - |
| Nhấn giữ DOWN | Bật/tắt tự động đọc | - |

Phòng trưng bày gồm CG, hồi tưởng cốt truyện, chương, nhạc và **trưng bày OP**. Xem OP không cần phá đảo; kết thúc tự nhiên, nhấn ngắn hay nhấn giữ đều quay về cùng một dòng. Duyệt phòng trưng bày giữ im lặng, quay về trang tiêu đề sẽ khôi phục nhạc tiêu đề.

## Ghi chú hiện thực

- OP phát 623 khung @5fps (124,66 giây) từ gói tài nguyên cục bộ, không cấp phát bộ đệm giải mã cả khung.
- Menu trong game cung cấp 3 ô lưu thủ công, đọc lưu, lịch sử, thiết lập cỡ chữ và phân trang.
- Trình đọc giữ khế ước trang / phím / lưu bền của khung, chỉ thay nội dung và lớp đọc của tác phẩm này.

## Phát hành

- Nhánh: `feature/nine-sorairo-20261125`
  (<https://github.com/Shinku-Chen/ai-passport/tree/feature/nine-sorairo-20261125>)
- Release: `v1.0.0-nine-sorairo`
  (<https://github.com/Shinku-Chen/ai-passport/releases/tag/v1.0.0-nine-sorairo>)
- Mục cộng đồng: <https://ai-passport.folotoy.cn/plays/9-nine-2>
- Firmware: `FoloToy-AI-Passport-full.bin`, **7.266.952 B** (ảnh hợp nhất)

## Nguồn gốc

- Nguồn: [`xuanyide01/9-nine-rw5`](https://github.com/xuanyide01/9-nine-rw5),
  commit cố định `6a8907a5ae576f4377abe4b74f15bd9af13efe07`.
- Khung: `feature/galgame-framework` của fork này.
