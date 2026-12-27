<p align="right"><a href="README.md">English</a> · <strong>Tiếng Việt</strong></p>

# Trình đọc Mahou Shojo no Majo Saiban

Trình đọc tiểu thuyết hình ảnh ngang 320×240 cho AI Passport của 《Mahou Shojo no Majo Saiban》, thuộc loạt `v1.0.0` tháng 2026-11 (mười hai bộ cùng đợt). Kịch bản, nền, sprite và CG sự kiện đều được đóng gói vào phân vùng ứng dụng, đọc được ngoại tuyến.

## Quy mô

- 458 file kịch bản nguồn / 424 cảnh / 90.243 lệnh, 559 hình (62 nền, 172 CG, 151 sprite, v.v.)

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

- Trong gói không phải dòng hội thoại mà là lệnh của engine nguồn: máy ảo C thực thi theo ngữ nghĩa engine.js / scene.js, hỗ trợ call/return, offer/choice, sát thương phiên tòa và phiên bản sổ tay.
- Tác phẩm này mang lớp đọc/UI riêng (không tái sử dụng khung gal dùng chung), trang gồm sổ tay phù thủy và trang kết cục.
- 30 ô lưu thủ công + ô tự động riêng, ghi thất bại không làm hỏng ô cũ.

## Phát hành

- Nhánh: `feature/port-manosaba-landscape` (https://github.com/Shinku-Chen/ai-passport/tree/feature/port-manosaba-landscape)
- Phát hành: `v1.0.0-manosaba` (https://github.com/Shinku-Chen/ai-passport/releases/tag/v1.0.0-manosaba)
- Ảnh ứng dụng 7.763.280 B / ảnh hợp nhất 7.959.888 B, chiếm phân vùng **94,77%**, còn dư **428.720 B**

## Nguồn gốc

- Kho chuyển giao nguồn: [xuanyide01/manosaba-rw5](https://github.com/xuanyide01/manosaba-rw5); ảnh chụp a309a361
- Nền tảng ứng dụng: `feature/galgame-framework` của [`FoloToy/ai-passport`](https://github.com/FoloToy/ai-passport)
