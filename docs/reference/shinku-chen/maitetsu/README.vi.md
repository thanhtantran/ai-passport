<p align="right">
  <a href="README.md">English</a> · <strong>Tiếng Việt</strong>
</p>

# Trình đọc Maitetsu: Tuyến 26

Trình đọc tiểu thuyết hình ảnh ngang 320×240 trên AI Passport, mang bốn chương tuyến 26 của 《Maitetsu》,
35 ảnh CG và trọn bản nhạc tiêu đề 283,88 giây, hoàn toàn ngoại tuyến.

## Quy mô

- 4 chương, 1.537 đoạn, 675 cảnh.
- 6 bộ 35 ảnh CG; tuyến này là cốt truyện tuyến tính, chỉ có một kết cục.
- 19 màn hình khung GalGame: tiêu đề, hội thoại, menu, 3 ô lưu thủ công, tiến độ tự động, lịch sử, thiết lập,
  cùng phòng trưng bày CG / hồi tưởng / chương / nhạc.

## Thao tác

| Phím | Khi đọc | Danh sách / menu |
| --- | --- | --- |
| Nhấn ngắn OK / UP / DOWN | Sang trang; khi đang gõ chữ thì hoàn tất trước, câu dài chia trang | Di chuyển / Xác nhận |
| Nhấn giữ OK | Mở menu | Quay lại |
| Nhấn giữ UP | Nhảy ngay sang câu tiếp; giữ thì liên tục, nhả là dừng | - |
| Nhấn giữ DOWN | Bật/tắt tự động đọc | - |

## Ghi chú hiện thực

- Cảnh giữ bố cục nguồn: nền + sprite/bản vá biểu cảm đã hợp thành lúc đóng gói, hiển thị theo đúng 16:9 với 320×180,
  không cắt.
- Phòng trưng bày CG phân trang hiển thị đủ 35 ảnh, gồm cả ảnh thứ 33–35 vượt giới hạn 32-bit CG của khung cũ.
- Bản nhạc tiêu đề là bản gốc đầy đủ 283,88 giây, nguồn 4 kHz đơn kênh dùng IMA ADPCM 4 bit (586 KB), khi phát
  nội suy tuyến tính lên 16 kHz.
- Trưng bày chương và hồi tưởng CG đều là thử đọc, không cấp kết cục vĩnh viễn; chỉ "Bắt đầu trò chơi" đọc xong bốn chương chính thức mới
  ghi nhận phá đảo.

## Phát hành

- Nhánh: `feature/maitetsu-20261125`
  (<https://github.com/Shinku-Chen/ai-passport/tree/feature/maitetsu-20261125>)
- Release: `v1.0.0-maitetsu`
  (<https://github.com/Shinku-Chen/ai-passport/releases/tag/v1.0.0-maitetsu>)
- Mục cộng đồng: <https://ai-passport.folotoy.cn/plays/community-386921bf>
- Firmware: `FoloToy-AI-Passport-full.bin`, **7.825.488 B** (ảnh hợp nhất)

## Nguồn gốc

- Nguồn: [`xuanyide01/maitetsu-rw5`](https://github.com/xuanyide01/maitetsu-rw5),
  commit cố định `9c008406853affe973ceb80f62128696054365e7`.
- Khung: `feature/galgame-framework` của fork này.
