<p align="right"><a href="README.md">English</a> · <strong>Tiếng Việt</strong></p>

# Trình đọc PARQUET (PARQUET)

Trình đọc tiểu thuyết hình ảnh ngang 320×240 cho AI Passport của 《PARQUET》, thuộc loạt `v1.0.0` tháng 2026-11 (mười hai bộ cùng đợt). Kịch bản, nền, sprite và CG sự kiện đều được đóng gói vào phân vùng ứng dụng, đọc được ngoại tuyến.

## Quy mô

- 107 cảnh / 434 khối kịch bản / 11.205 lệnh op / 11.098 câu chính văn, 4 lựa chọn, 4 kết cục; 367 ảnh CG (37 bộ) và 979 id sprite là **số đếm tham chiếu** của bộ đóng gói (trong thư mục `images/p014`, `s015` thực tế là 400 ảnh JPEG).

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

- Mỹ thuật dùng canvas hai dải (2 × 320×120), một khung vẽ cả hai dải rồi flush một lần, khi hợp thành CG toàn màn hình không cần phóng cả ảnh nữa.
- Tự động chơi tiếp theo chương: chỉ cùng tuyến mới tự động nối chương tiếp, chương cuối hoặc khác tuyến sẽ vào trang kết cục; đổi chương ghi ngay ô tự động.
- Đường cơ sở sprite suy ngược từ chiều cao giải mã (body_dy + h luôn bằng 150), không còn khe hở lơ lửng.
- Tua nhanh là hiện tức thì cả trang (gộp dấu vân tay khung đã khử trùng, không giải mã lại khi hình không đổi).

## Phân phối

- Nhánh: `feature/port-parquet-landscape` (https://github.com/Shinku-Chen/ai-passport/tree/feature/port-parquet-landscape)
- Phát hành: `v1.0.0-parquet` (https://github.com/Shinku-Chen/ai-passport/releases/tag/v1.0.0-parquet)
- Ảnh ứng dụng 7.181.616 B / ảnh hợp nhất 7.247.152 B, chiếm phân vùng **86,29%**, còn dư **1.141.456 B**

## Nguồn gốc

- Kho chuyển giao nguồn: [xuanyide01/parquet-rw5](https://github.com/xuanyide01/parquet-rw5); ảnh chụp 8ab38afe
- Nền tảng ứng dụng: `feature/galgame-framework` của [`FoloToy/ai-passport`](https://github.com/FoloToy/ai-passport)
