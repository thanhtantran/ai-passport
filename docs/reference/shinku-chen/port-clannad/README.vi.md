<p align="right"><a href="README.md">English</a> · <strong>Tiếng Việt</strong></p>

# Trình đọc CLANNAD (CLANNAD)

Trình đọc tiểu thuyết hình ảnh ngang 320×240 cho AI Passport của 《CLANNAD》, thuộc loạt `v1.0.0` tháng 2026-11 (mười hai bộ cùng đợt). Kịch bản, nền, sprite và CG sự kiện đều được đóng gói vào phân vùng ứng dụng, đọc được ngoại tuyến.

## Quy mô

- 212 cảnh / 195 chương / 150.288 lệnh, 19 tuyến, 174 mục thư viện thưởng thức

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

- Hộp thoại bám đáy (170..240), chính văn bám mép trên bảng, số trang dời ra ngoài bảng để không che chính văn.
- Thanh chương đo chiều rộng bằng LV_SIZE_CONTENT, tên chương dài không còn bị cắt theo chiều rộng cố định.
- Đường cơ sở của sprite suy ngược từ chiều cao thực tế sau khi giải mã, và đổi biểu cảm theo người nói.
- Phân vùng chỉ còn 173.056 B, trước mọi thay đổi nội dung phải tính ngân sách Flash trước.

## Phát hành

- Nhánh: `feature/port-clannad-landscape` (https://github.com/Shinku-Chen/ai-passport/tree/feature/port-clannad-landscape)
- Phát hành: `v1.0.0-clannad` (https://github.com/Shinku-Chen/ai-passport/releases/tag/v1.0.0-clannad)
- Ảnh ứng dụng 8.150.016 B / ảnh hợp nhất 8.215.552 B, chiếm phân vùng **97,92%**, còn dư **173.056 B**

## Nguồn gốc

- Kho chuyển giao nguồn: [xuanyide01/clannad-rw5](https://github.com/xuanyide01/clannad-rw5); ảnh chụp 2c677208
- Nền tảng ứng dụng: `feature/galgame-framework` của [`FoloToy/ai-passport`](https://github.com/FoloToy/ai-passport)
