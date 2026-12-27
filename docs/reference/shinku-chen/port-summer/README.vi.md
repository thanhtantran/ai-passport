<p align="right"><a href="README.md">English</a> · <strong>Tiếng Việt</strong></p>

# Trình đọc Summer Pockets REFLECTION BLUE (Summer Pockets REFLECTION BLUE)

Trình đọc tiểu thuyết hình ảnh ngang 320×240 cho AI Passport của 《Summer Pockets REFLECTION BLUE》, thuộc loạt `v1.0.0` tháng 2026-11 (mười hai bộ cùng đợt). Kịch bản, nền, sprite và CG sự kiện đều được đóng gói vào phân vùng ứng dụng, đọc được ngoại tuyến.

## Quy mô

- 422 cảnh, 81.040 câu chính văn, 188 bộ lựa chọn, 27 giai đoạn bản đồ, 14 tuyến / 252 lối vào chương, 136 bộ CG (712 ảnh sai khác), 292 sprite và biểu cảm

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

- Hộp thoại ép xuống 176..240 (cao 64 px), chính văn 3 dòng, số trang và gợi ý dời ra ngoài bảng, đổi lấy nhiều diện tích hình hơn.
- Tên người nói đo chiều rộng theo nội dung, không còn chiều rộng cố định.
- Ngưỡng giảm sáng 90 s (các tác phẩm khác 60 s), vì thời gian dừng một trang ở mấy chương đầu thiên dài.

## Phát hành

- Nhánh: `feature/port-summer-landscape` (https://github.com/Shinku-Chen/ai-passport/tree/feature/port-summer-landscape)
- Phát hành: `v1.0.0-summer` (https://github.com/Shinku-Chen/ai-passport/releases/tag/v1.0.0-summer)
- Ảnh ứng dụng 7.585.456 B / ảnh hợp nhất 7.716.528 B, chiếm phân vùng **91,86%**, còn dư **672.080 B**

## Nguồn gốc

- Kho chuyển giao nguồn: [xuanyide01/summer-rw5](https://github.com/xuanyide01/summer-rw5); ảnh chụp 28f8a41c, chuyển đổi từ dự án Xiaomi Vela
- Nền tảng ứng dụng: `feature/galgame-framework` của [`FoloToy/ai-passport`](https://github.com/FoloToy/ai-passport)
