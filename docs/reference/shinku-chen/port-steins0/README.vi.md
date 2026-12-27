<p align="right"><a href="README.md">English</a> · <strong>Tiếng Việt</strong></p>

# Trình đọc STEINS;GATE 0 (Steins;Gate 0)

Trình đọc tiểu thuyết hình ảnh ngang 320×240 cho AI Passport của 《STEINS;GATE 0》, thuộc loạt `v1.0.0` tháng 2026-11 (mười hai bộ cùng đợt). Kịch bản, nền, sprite và CG sự kiện đều được đóng gói vào phân vùng ứng dụng, đọc được ngoại tuyến.

## Quy mô

- 104 lối vào chương, 6 kết cục, 106 mục thư viện thưởng thức; trạng thái mở khóa ghi bằng blob 34 byte có phiên bản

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

- Nguồn upstream là ảnh chụp cảnh đã chuyển đổi từ dự án Vela, trình đọc thực thi từng mục theo bảng cảnh.
- Mở khóa toàn cục (chương/kết cục/thưởng thức) chỉ tăng không giảm, khi ghi thất bại thì thử lại có tiết chế.
- Nhấn giữ OK ở bất kỳ trang cấp hai nào cũng là quay lại, tránh để người chơi kẹt trong danh sách.

## Phát hành

- Nhánh: `feature/port-steins0-landscape` (https://github.com/Shinku-Chen/ai-passport/tree/feature/port-steins0-landscape)
- Phát hành: `v1.0.0-steins0` (https://github.com/Shinku-Chen/ai-passport/releases/tag/v1.0.0-steins0)
- Ảnh ứng dụng 7.946.288 B / ảnh hợp nhất 8.011.824 B, chiếm phân vùng **95,47%**, còn dư **376.784 B**

## Nguồn gốc

- Kho chuyển giao nguồn: [xuanyide01/steins0-rw5](https://github.com/xuanyide01/steins0-rw5); ảnh chụp dd19f6ce
- Nền tảng ứng dụng: `feature/galgame-framework` của [`FoloToy/ai-passport`](https://github.com/FoloToy/ai-passport)
