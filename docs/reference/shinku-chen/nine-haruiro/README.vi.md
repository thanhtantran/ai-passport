<p align="right">
  <a href="README.md">English</a> · <strong>Tiếng Việt</strong>
</p>

# Trình đọc 9-nine- Haruiro

Trình đọc tiểu thuyết hình ảnh ngang 320×240 trên AI Passport, mang tuyến chính tiếng Trung không R18 của 《9-nine- Haruiro》
(Episode 3), hai kết cục, phòng trưng bày và OP, hoàn toàn ngoại tuyến.

## Quy mô

- 78 node cốt truyện / 15 chương, 10.659 khung hội thoại.
- 13 node lựa chọn / 13 lựa chọn hiển thị, 2 mốc kết cục (branch và true).
- 23 biến trạng thái (10 khóa vĩnh viễn), 2.368 ảnh chụp trực quan / 9.333 lớp, 18 bộ / 100
  ảnh sai khác CG, 2 bản BGM.
- OP: 493 khung @5fps (98,62 giây).

## Thao tác

| Phím | Khi đọc | Danh sách / lựa chọn |
| --- | --- | --- |
| Nhấn ngắn OK / UP / DOWN | Sang trang; khi đang gõ chữ thì hoàn tất trước, câu dài chia trang | Di chuyển / Xác nhận |
| Nhấn giữ OK | Mở menu | Quay lại |
| Nhấn giữ UP | Tua nhanh; dừng ở lựa chọn và kết cục | - |
| Nhấn giữ DOWN | Bật/tắt tự động đọc | - |

## Ghi chú hiện thực

- Ảnh chụp nguồn không chứa 11 cảnh R18 và toàn bộ lồng tiếng, bản chuyển giao này không dựng lại cũng không bịa các nội dung đó; chữ
  "đầy đủ" ở đây là so với ảnh chụp đó: mọi khung hội thoại, đích lựa chọn, hai kết cục và mọi tham chiếu mỹ thuật đều nằm trong gói.
- 10.659 khung đối chiếu từng dòng, quỹ đạo 10.674 bước khớp hoàn toàn với `engine.js` nguồn.
- Trình đọc giữ phân trang 16 px ba dòng / 20 px hai dòng và khế ước tương tác ba phím của khung.

## Phát hành

- Nhánh: `feature/nine-haruiro-20261125`
  (<https://github.com/Shinku-Chen/ai-passport/tree/feature/nine-haruiro-20261125>)
- Release: `v1.0.0-nine-haruiro`
  (<https://github.com/Shinku-Chen/ai-passport/releases/tag/v1.0.0-nine-haruiro>)
- Mục cộng đồng: <https://ai-passport.folotoy.cn/plays/9-nine-3>
- Firmware: `FoloToy-AI-Passport-full.bin`, **8.127.984 B** (ảnh hợp nhất)

## Nguồn gốc

- Nguồn: [`xuanyide01/9-nine-rw5`](https://github.com/xuanyide01/9-nine-rw5),
  commit cố định `6a8907a5ae576f4377abe4b74f15bd9af13efe07`.
- Khung: `feature/galgame-framework` của fork này.
