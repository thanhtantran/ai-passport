<p align="right"><a href="README.md">English</a> · <strong>Tiếng Việt</strong></p>

# Trình đọc anemoi (anemoi)

Trình đọc tiểu thuyết hình ảnh ngang 320×240 cho AI Passport của 《anemoi》, thuộc loạt `v1.0.0` tháng 2026-11 (mười hai bộ cùng đợt). Kịch bản, nền, sprite và CG sự kiện đều được đóng gói vào phân vùng ứng dụng, đọc được ngoại tuyến.

## Quy mô

- 71/264 cảnh (phần chung 23 chương + thư ủy thác/nhiệm vụ), chính văn 764.847 / 3.088.939 byte; 30 ô lưu thủ công + ô tự động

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

- Nền và CG sự kiện là quy cách gốc 320×180, phủ đầy theo tỷ lệ trên bảng 320×240.
- Sprite hợp thành từ hai lớp "thân + biểu cảm gốc", biểu cảm không lưu lại cả ảnh.
- Bảng ủy thác và danh sách chương là trang riêng của tác phẩm này, không dùng menu của trình đọc dùng chung.
- Bản này chỉ bao phủ phần chung và nội dung ủy thác, đi đến phần chính của tuyến sẽ hiện trang biên tập phân tập thay vì lặng lẽ nhảy chương.

## Phân phối

- Nhánh: `feature/port-anemoi-landscape` (https://github.com/Shinku-Chen/ai-passport/tree/feature/port-anemoi-landscape)
- Phát hành: `v1.0.0-anemoi` (https://github.com/Shinku-Chen/ai-passport/releases/tag/v1.0.0-anemoi)
- Ảnh ứng dụng 8.240.848 B / ảnh hợp nhất 8.306.384 B, chiếm phân vùng **99,01%**, còn dư **82.224 B**

## Nguồn gốc

- Kho chuyển giao nguồn: [xuanyide01/anemoi-rw5](https://github.com/xuanyide01/anemoi-rw5); ảnh chụp 3e27714c
- Nền tảng ứng dụng: `feature/galgame-framework` của [`FoloToy/ai-passport`](https://github.com/FoloToy/ai-passport)
