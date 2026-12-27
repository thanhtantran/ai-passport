<p align="right"><a href="README.md">English</a> · <strong>Tiếng Việt</strong></p>

# Trình đọc STEINS;GATE (Steins;Gate)

Trình đọc tiểu thuyết hình ảnh ngang 320×240 cho AI Passport của 《STEINS;GATE》, thuộc loạt `v1.0.0` tháng 2026-11 (mười hai bộ cùng đợt). Kịch bản, nền, sprite và CG sự kiện đều được đóng gói vào phân vùng ứng dụng, đọc được ngoại tuyến.

## Quy mô

- Toàn bộ kịch bản của upstream steins-rw5 0.3.0; trong nhánh không có số đếm chương/câu có thể kiểm chứng, nên ở đây không ghi số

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

- Chính văn dàn cố định 4 dòng, đơn vị phân trang quy đổi theo cỡ chữ, dấu câu cấm đầu dòng để dư một ô.
- Chính văn trang "Giới thiệu" dùng bộ đệm 1024 byte; 128 byte sẽ cắt cụt phần giới thiệu 9 dòng.
- Trang tiêu đề chỉ đổi màu hai nhãn, không chạy lại kết xuất cả trang, tránh mỗi lần nhấn phím đọc lại NVS gây giật.

## Phát hành

- Nhánh: `feature/port-steins-landscape` (https://github.com/Shinku-Chen/ai-passport/tree/feature/port-steins-landscape)
- Phát hành: `v1.0.0-steins` (https://github.com/Shinku-Chen/ai-passport/releases/tag/v1.0.0-steins)
- Ảnh ứng dụng 7.975.280 B / ảnh hợp nhất 8.171.888 B, chiếm phân vùng **97,35%**, còn dư **216.720 B**

## Nguồn gốc

- Kho chuyển giao nguồn: [xuanyide01/steins-rw5](https://github.com/xuanyide01/steins-rw5); ảnh chụp 28e5b52f
- Nền tảng ứng dụng: `feature/galgame-framework` của [`FoloToy/ai-passport`](https://github.com/FoloToy/ai-passport)
