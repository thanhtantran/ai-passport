<p align="right">
  <a href="README.md">English</a> · <strong>Tiếng Việt</strong>
</p>

# Trình đọc 9-nine- Yukiiro

Trình đọc tiểu thuyết hình ảnh ngang 320×240 trên AI Passport, mang trọn cốt truyện, toàn bộ bản ghi nhánh và kết cục, phòng trưng bày và OP của 《9-nine- Yukiiro》
(Episode 4), hoàn toàn ngoại tuyến.

## Quy mô

- 212 node cốt truyện, 12.665 khung văn bản, 23 chương.
- 47 node lựa chọn / 70 bản ghi (dưới cổng nguồn 63 bản ghi đến được, 7 bản ghi về cấu trúc không thể đến).
- 2 bản ghi kết cục (`loop1` hoàn thành giữa chừng, `true` kết cuối), 19 bộ / 108 ảnh sai khác CG,
  78 biến runtime.
- 668.498 byte văn bản UTF-8, chia thành 84 khối zlib.

## Thao tác

| Phím | Khi đọc | Danh sách / lựa chọn |
| --- | --- | --- |
| Nhấn ngắn OK / UP / DOWN | Sang trang đầy đủ tiếp theo hoặc câu tiếp; có hiệu lực ngay cả khi đang gõ chữ và tự động phát | Di chuyển / Xác nhận |
| Nhấn giữ OK | Mở menu | Quay lại |
| Nhấn giữ UP | Nhảy sang câu đầy đủ tiếp; mỗi nhịp tối đa một câu, nhả là dừng | - |
| Nhấn giữ DOWN | Bật/tắt tự động phát | - |

## Ghi chú hiện thực

- Các khối mỹ thuật và cốt truyện lấy từ ảnh đã xử lý của dự án vòng tay upstream; kịch bản PC gốc chưa commit không dựng lại. Lồng tiếng PC và
  tài liệu người lớn không gồm trong đó (nguồn vòng tay vốn không người lớn, không có lồng tiếng).
- Xem trước chương và phát trong phòng trưng bày không ghi tiến độ tự động hay tiến độ vĩnh viễn; nhả phím giữ không kích hoạt thêm một lần nhấn ngắn.
- Sân khấu 320×180 giữ bố cục 16:9 nguồn, phía dưới là hộp thoại, và giữ khế ước phân trang ba phím của khung.

## Phát hành

- Nhánh: `feature/nine-yukiiro-20261125`
  (<https://github.com/Shinku-Chen/ai-passport/tree/feature/nine-yukiiro-20261125>)
- Release: `v1.0.0-nine-yukiiro`
  (<https://github.com/Shinku-Chen/ai-passport/releases/tag/v1.0.0-nine-yukiiro>)
- Mục cộng đồng: <https://ai-passport.folotoy.cn/plays/9-nine-4>
- Firmware: `FoloToy-AI-Passport-full.bin`, **8.258.768 B** (ảnh hợp nhất)

## Nguồn gốc

- Nguồn: [`xuanyide01/9-nine-rw5`](https://github.com/xuanyide01/9-nine-rw5),
  commit cố định `6a8907a5ae576f4377abe4b74f15bd9af13efe07`.
- Khung: `feature/galgame-framework` của fork này.
