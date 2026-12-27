<p align="right"><a href="README.md">English</a> · <strong>Tiếng Việt</strong></p>

# Trình đọc eden* (eden*)

Trình đọc tiểu thuyết hình ảnh ngang 320×240 cho AI Passport của 《eden*》, thuộc loạt `v1.0.0` tháng 2026-11 (mười hai bộ cùng đợt). Kịch bản, nền, sprite và CG sự kiện đều được đóng gói vào phân vùng ứng dụng, đọc được ngoại tuyến.

## Quy mô

- 21 chương, 8.860 câu hội thoại, 295 bộ CG; bộ đóng gói đếm nội bộ 2.178 hình (1.594 ảnh sai khác bản vá), nhưng cây nguồn hiện tại chỉ có 855 ảnh JPEG, gallery tham chiếu 2.341 lần (khử trùng còn 2.076 id) — con số đó theo cách đếm của bộ đóng gói, không phải số file. Thư viện chữ tiếng Trung 2.681 glyph.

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

- Đo trên thiết bị thật khối heap liền mạch lớn nhất chỉ có 8.704 B, nên **không chia dải**: tái sử dụng một canvas tĩnh 264×168, dùng một lv_image 320×240 phóng to (scale 366, cover 1,43×) phủ đầy.
- Đối tượng ảnh phải đặt đáy (move_to_index 0), nếu không setParent sẽ che chữ, biểu hiện là "một mảng đen lớn".
- Mọi cấp phát heap mới lớn hơn 8 KB đều không khả dụng; cả đường chia dải lẫn phóng toàn ảnh đều đã đo thực tế và loại bỏ.

## Phân phối

- Nhánh: `feature/port-eden-landscape` (https://github.com/Shinku-Chen/ai-passport/tree/feature/port-eden-landscape)
- Phát hành: `v1.0.0-eden` (https://github.com/Shinku-Chen/ai-passport/releases/tag/v1.0.0-eden)
- Ảnh ứng dụng 7.785.072 B / ảnh hợp nhất 7.850.608 B, chiếm phân vùng **93,54%**, còn dư **538.000 B**

## Nguồn gốc

- Kho chuyển giao nguồn: [xuanyide01/eden-rw5](https://github.com/xuanyide01/eden-rw5)
- Nền tảng ứng dụng: `feature/galgame-framework` của [`FoloToy/ai-passport`](https://github.com/FoloToy/ai-passport)
