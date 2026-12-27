<p align="right"><a href="README.md">English</a> · <strong>Tiếng Việt</strong></p>

# Trình đọc NianNiang Love Story

Trình đọc tiểu thuyết hình ảnh dọc 240×320 cho AI Passport của 《NianNiang Love Story》, thuộc loạt `v1.0.0` tháng 2026-11 (mười hai bộ cùng đợt). Kịch bản, nền, sprite và CG sự kiện đều được đóng gói vào phân vùng ứng dụng, đọc được ngoại tuyến.

## Quy mô

- 13 cảnh, 1.248 câu hội thoại, 2 chỗ lựa chọn, 4 kết cục, 16 nền, 15 ảnh CG sự kiện, 30 sprite biểu cảm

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

- Tác phẩm này là màn hình dọc 240×320 (tên nhánh vẫn mang -landscape, là tên gọi lịch sử).
- Hình chia thành 4 bộ đệm độc lập 240×80, mỗi dải có bộ mô tả LVGL riêng, cả khung chỉ làm mới một lần; dùng chung bộ đệm sẽ làm cả ba dải hiển thị nội dung ghi cuối cùng.
- Xem CG trong phòng trưng bày dùng contain (thấy cả ảnh), khi đọc vẫn dùng cover + căn trên.
- Mép dưới sprite bám đáy màn hình (320 − h), không bị hộp thoại cắt nửa dưới.

## Phân phối

- Nhánh: `feature/port-nianniang-landscape` (https://github.com/Shinku-Chen/ai-passport/tree/feature/port-nianniang-landscape)
- Phát hành: `v1.0.0-nianniang` (https://github.com/Shinku-Chen/ai-passport/releases/tag/v1.0.0-nianniang)
- Ảnh ứng dụng 1.748.528 B / ảnh hợp nhất 1.814.064 B, chiếm phân vùng **21,01%**, còn dư **6.574.544 B**

## Nguồn gốc

- Kho chuyển giao nguồn: [hrk666666/NianNiang-MiBand-10](https://github.com/hrk666666/NianNiang-MiBand-10); nguồn của nó là hrk666666/Senren-Banka-MiBand-10
- Nền tảng ứng dụng: `feature/galgame-framework` của [`FoloToy/ai-passport`](https://github.com/FoloToy/ai-passport)
