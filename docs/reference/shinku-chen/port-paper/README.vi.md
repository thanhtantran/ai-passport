<p align="right"><a href="README.md">English</a> · <strong>Tiếng Việt</strong></p>

# Trình đọc Paper no Mahou Tsukai (Kami no Ue no Mahoutsukai)

Trình đọc tiểu thuyết hình ảnh ngang 320×240 cho AI Passport của 《Kami no Ue no Mahoutsukai》, thuộc loạt `v1.0.0` tháng 2026-11 (mười hai bộ cùng đợt). Kịch bản, nền, sprite và CG sự kiện đều được đóng gói vào phân vùng ứng dụng, đọc được ngoại tuyến.

## Quy mô

- 47 kịch bản cảnh / 56.634 lệnh / 44.521 câu hội thoại, 4 chỗ lựa chọn, 6 kết cục, 80 bộ 415 ảnh CG sự kiện, 341 sprite (163 khối đầy đủ + 178 bản vá biểu cảm)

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

- Đầu ra tjpgd là B, G, R; ghép trực tiếp RGB565 sẽ đổi chỗ đỏ và xanh lam, hình càng nhiều đỏ càng ngả tím; trước khi ghi canvas thực hiện thống nhất đổi thứ tự bgr→rgb565.
- Tỷ lệ phóng phủ đầy CG tính lúc chạy theo chiều cao thực tế của canvas (max(320/w, 240/h)), không viết cứng hằng số.
- Bảng 152..240 (88 px), chính văn bám mép trên bảng, số trang ở ngoài bảng.

## Phát hành

- Nhánh: `feature/port-paper-landscape` (https://github.com/Shinku-Chen/ai-passport/tree/feature/port-paper-landscape)
- Phát hành: `v1.0.0-paper` (https://github.com/Shinku-Chen/ai-passport/releases/tag/v1.0.0-paper)
- Ảnh ứng dụng 6.289.312 B / ảnh hợp nhất 6.354.848 B, chiếm phân vùng **75,56%**, còn dư **2.033.760 B**

## Nguồn gốc

- Kho chuyển giao nguồn: [xuanyide01/paper-rw5](https://github.com/xuanyide01/paper-rw5)
- Nền tảng ứng dụng: `feature/galgame-framework` của [`FoloToy/ai-passport`](https://github.com/FoloToy/ai-passport)
