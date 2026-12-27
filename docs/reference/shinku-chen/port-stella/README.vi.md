<p align="right"><a href="README.md">English</a> · <strong>Tiếng Việt</strong></p>

# Trình đọc Stella of the End (Stella of the End)

Trình đọc tiểu thuyết hình ảnh ngang 320×240 cho AI Passport của 《Stella of the End》, thuộc loạt `v1.0.0` tháng 2026-11 (mười hai bộ cùng đợt). Kịch bản của **chính truyện 21 chương + ngoại truyện 9 đoạn** (tổng 10.975 câu), nền, sprite và CG sự kiện được đóng gói vào phân vùng ứng dụng, đọc được ngoại tuyến.

> Lối vào ngoại truyện: mục "Ngoại truyện" ở trang tiêu đề, cần phá đảo chính truyện để mở khóa; bắt đầu từ `story/101`. Bộ đóng gói đã gồm đủ 30 cảnh (1–21 và 101–109).

## Quy mô

- 21 chương, 9.425 câu hội thoại, 1 kết cục (chương 21)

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

- Phân vùng chặt nhất đợt này: chỉ còn 66.992 B (99,20%), trước khi sửa bất kỳ nội dung nào phải tính ngân sách Flash trước.
- Tên người nói dùng LV_LABEL_LONG_MODE_DOTS: LV_LABEL_LONG_DOT của LVGL 9 là "nhiều dòng + dấu ba chấm", sẽ xuống dòng; CLIP + LV_SIZE_CONTENT sẽ tính chiều rộng thành 0.
- Đánh dấu danh sách chỉ tô màu nhãn dòng (chiều rộng cố định 304), không tô đồng thời cột giá trị nữa, đường dọc do khe ở giữa tạo ra biến mất.
- Bảng ép xuống 156..240 (84 px), chính văn bám mép trên, số trang dời ra ngoài bảng.

## Phân phối

- Nhánh: `feature/port-stella-landscape` (https://github.com/Shinku-Chen/ai-passport/tree/feature/port-stella-landscape)
- Phát hành: `v1.0.0-stella` (https://github.com/Shinku-Chen/ai-passport/releases/tag/v1.0.0-stella)
- Ảnh ứng dụng 8.256.080 B / ảnh hợp nhất 8.321.616 B, chiếm phân vùng **99,20%**, còn dư **66.992 B**

## Nguồn gốc

- Kho chuyển giao nguồn: [xuanyide01/stella-rw5](https://github.com/xuanyide01/stella-rw5); ảnh chụp 4fa1e7b5
- Nền tảng ứng dụng: `feature/galgame-framework` của [`FoloToy/ai-passport`](https://github.com/FoloToy/ai-passport)
