<p align="right">
  <a href="README.md">English</a> · <strong>Tiếng Việt</strong>
</p>

# Trình đọc Café Stella và cánh bướm tử thần

Trình đọc tiểu thuyết hình ảnh ngang 320×240 trên AI Passport. Firmware nhúng sẵn cốt truyện, mỹ thuật, âm thanh, video OP,
bảy kết cục chính tuyến và năm ngoại truyện, hoàn toàn ngoại tuyến.

## Quy mô

- 923 node cốt truyện, 53.727 khung hội thoại.
- 69 bộ lựa chọn / 141 lựa chọn; 7 kết cục chính tuyến (bad / normal / Kanna / Natsume / Nozomi /
  Mei / Suzune), 5 ngoại truyện, 189 lối vào chương.
- 121 bộ / 1.631 ảnh sai khác CG; 1.850 ảnh nguồn (1.729 nền + 121 nền sprite, ngoài ra
  140 atlas biểu cảm).

## Thao tác

| Phím | Khi đọc | Danh sách / lựa chọn |
| --- | --- | --- |
| Nhấn ngắn OK / UP / DOWN | Sang ngay; bỏ qua hiệu ứng gõ chữ và chờ tự động | Di chuyển con trỏ / Xác nhận |
| Nhấn giữ OK | Mở menu | Quay lại lớp trên |
| Nhấn giữ UP | Tua nhanh; nhả là dừng ngay, dừng lại ở lựa chọn và kết cục, không thay người chơi chọn | - |
| Nhấn giữ DOWN | Bật/tắt tự động phát | - |

## Ghi chú hiện thực

- Sân khấu nguồn 432×243 đóng gói theo 224×126 (đúng 16:9), khi chạy dùng ba dải RGB565 224×42
  được LVGL phóng lên 320×180; không cấp phát canvas RGB565 toàn màn hình.
- Nền dùng JPEG q10; sprite và atlas biểu cảm dùng q18 + mask alpha 2 bpp (4 mức), RGB trong suốt được lấp bằng mép đục gần nhất.
- Phông tiếng Trung là tập con 4 bpp 16 px / 20 px, phủ 3.401 code point thực xuất hiện trong gói tài nguyên và UI,
  không dùng phông fallback hệ thống.
- Giữ trọn âm thanh và video: bản nhạc tiêu đề 256,8 giây, OP là 92,995 giây âm thanh + 95,46 giây video. OP tái sử dụng
  ba dải 224×42, không thêm cấp phát cả khung.

## Phát hành

- Nhánh: `feature/cafestella-20261125`
  (<https://github.com/Shinku-Chen/ai-passport/tree/feature/cafestella-20261125>)
- Release: `v1.0.0-cafestella`
  (<https://github.com/Shinku-Chen/ai-passport/releases/tag/v1.0.0-cafestella>)
- Mục cộng đồng: <https://ai-passport.folotoy.cn/plays/community-0c95d859>
- Firmware: `FoloToy-AI-Passport-full.bin`, **8.312.208 B** (ảnh hợp nhất)

## Nguồn gốc

- Nguồn: [`xuanyide01/cafestella-rw5`](https://github.com/xuanyide01/cafestella-rw5),
  commit cố định `90ddb9e020970907b61ad4181f25c65267e6e98b`.
- Khung: `feature/galgame-framework` của fork này.
