<p align="right"><a href="README.md">English</a> · <strong>Tiếng Việt</strong></p>

# Trình đọc Galgame Master (Galgame Ryouiki no Kami ni Naritai!!!)

Trình đọc tiểu thuyết hình ảnh ngang 320×240 cho AI Passport của 《Galgame Ryouiki no Kami ni Naritai!!!》, thuộc loạt `v1.0.0` tháng 2026-11 (mười hai bộ cùng đợt). Kịch bản, nền, sprite và CG sự kiện đều được đóng gói vào phân vùng ứng dụng, đọc được ngoại tuyến.

## Quy mô

- 18 chương / 5.457 câu / 119.410 chữ, 15 bộ lựa chọn (gồm tính điểm trả lời và nhánh bad_end_flag), 4 kết cục và ngoại truyện, 55 sprite, 38 nền

## Thao tác ba phím

| Phím | Khi đọc | Danh sách / lựa chọn |
| --- | --- | --- |
| OK nhấn ngắn | Sang trang tiếp; khi trang còn đang gõ chữ thì hiện ngay toàn trang | Xác nhận |
| OK nhấn giữ | Mở menu | Quay lại cấp trên |
| UP nhấn ngắn | Sang trang tiếp | Di chuyển con trỏ lên |
| UP nhấn giữ | Tua nhanh, nhả tay là dừng | — |
| DOWN nhấn ngắn | Xem lại lịch sử | Di chuyển con trỏ xuống |
| DOWN nhấn giữ | Bật/tắt tự động đọc | — |

## Điểm chính khi hiện thực

- Mang lớp đọc/UI riêng (không tái sử dụng khung gal dùng chung).
- Đường ghép canvas dải dưới: đặt pivot(0,0) cho canvas dải, phóng theo tâm sẽ lệch 1–3 px.
- Khử trùng sprite cùng khung theo nội dung (con trỏ JPEG + độ dài) chứ không theo id, trong gói nhiều ô của cùng nhân vật trỏ tới cùng một ảnh.
- Chiều cao bảng ép xuống 88 px, chính văn bám mép trên bảng, số trang dời ra ngoài bảng.

## Phân phối

- Nhánh: `feature/port-galgod-landscape` (https://github.com/Shinku-Chen/ai-passport/tree/feature/port-galgod-landscape)
- Phát hành: `v1.0.0-galgod` (https://github.com/Shinku-Chen/ai-passport/releases/tag/v1.0.0-galgod)
- Ảnh ứng dụng 3.285.824 B / ảnh hợp nhất 3.351.360 B, chiếm phân vùng **39,48%**, còn dư **5.037.248 B**

## Nguồn gốc

- Kho chuyển giao nguồn: [hrk666666/GalGod-MiBand-10](https://github.com/hrk666666/GalGod-MiBand-10); ảnh chụp ebe085d2; mỹ thuật từ mcpotato1123/galgod-band v2.0.0
- Nền tảng ứng dụng: `feature/galgame-framework` của [`FoloToy/ai-passport`](https://github.com/FoloToy/ai-passport)
