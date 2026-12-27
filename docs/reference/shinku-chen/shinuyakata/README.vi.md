<p align="right">
  <a href="README.md">English</a> · <strong>Tiếng Việt</strong>
</p>

# Trình đọc Shinuyakata

Trình đọc tiểu thuyết hình ảnh dọc 240×320 trên AI Passport. Firmware nhúng sẵn cốt truyện, sprite, ảnh sai khác CG và lựa chọn,
hoàn toàn ngoại tuyến; dữ liệu nguồn không có lồng tiếng, BGM và video OP, vì vậy đây là trình đọc im lặng.

## Quy mô

- 198 trang chạy, 17.409 bản ghi văn bản.
- 11 bộ lựa chọn, 56 bộ / 311 ảnh sai khác CG.
- 3 ô lưu thủ công + tiến độ tự động; hộp thoại 80 px hiển thị ba dòng ở cả hai cỡ chữ.

## Thao tác

| Phím | Khi đọc | Danh sách / lựa chọn |
| --- | --- | --- |
| Nhấn ngắn OK / UP / DOWN | Hoàn tất hoạt ảnh gõ chữ, rồi sang trang | Di chuyển con trỏ / Xác nhận |
| Nhấn giữ OK | Mở menu | Quay lại lớp trên |
| Nhấn giữ UP | Tua nhanh vượt chương ngay; dừng khi nhả, ở lựa chọn và kết cục | - |
| Nhấn giữ DOWN | Bật/tắt tự động đọc; ở lựa chọn vẫn giữ màn hình sáng | - |

Menu cung cấp 3 ô lưu thủ công, đọc lưu, lịch sử, cỡ chữ, tốc độ văn bản và độ trong suốt hộp thoại. Mục
"Tiếp tục" trên trang tiêu đề đọc tiến độ tự động. Phòng trưng bày gồm CG đã mở khóa, hồi tưởng và lối vào chương.

## Ghi chú hiện thực

- Dữ liệu nguồn không có lồng tiếng, BGM hay video OP, nên tác phẩm này là trình đọc im lặng; các node chưa phân tích hoặc không thể đến trong
  nguồn được giữ lại, thay vì thay bằng nội dung bịa. Không độc lập bảo đảm độ đầy đủ của bản gốc thương mại.
- Nhãn người nói co giãn theo độ dài văn bản, hộp thoại giữ ba dòng ở cả hai cỡ chữ.
- Bản dựng dọc, thí nghiệm ngang và sửa lỗi bộ đệm được ghi tại
  [`docs/assets/shinuyakata.md`](https://github.com/Shinku-Chen/ai-passport/blob/feature/port-shinuyakata/docs/assets/shinuyakata.md).

## Phát hành

- Nhánh: `feature/port-shinuyakata`
  (<https://github.com/Shinku-Chen/ai-passport/tree/feature/port-shinuyakata>)
- Release: `v0.1.3-shinuyakata`
  (<https://github.com/Shinku-Chen/ai-passport/releases/tag/v0.1.3-shinuyakata>)
- Mục cộng đồng: <https://ai-passport.folotoy.cn/plays/galgame-4>
- Firmware: `FoloToy-AI-Passport-full.bin`, **8.180.560 B** (ảnh hợp nhất)

## Nguồn gốc

- Nguồn: [`xuanyide01/shinuyakata-rw5`](https://github.com/xuanyide01/shinuyakata-rw5)
- Khung: `feature/galgame-framework` của fork này.
