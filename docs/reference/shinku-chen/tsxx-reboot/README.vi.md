<p align="right">
  <a href="README.md">English</a> · <strong>Tiếng Việt</strong>
</p>

# Trình đọc Tenshi☆Souzou RE-BOOT!

Trình đọc tiểu thuyết hình ảnh dọc 240×320 trên AI Passport. Firmware nhúng sẵn bản dịch tiếng Trung đầy đủ, sáu tuyến nữ chính
và mười lăm kết cục, hoàn toàn ngoại tuyến, không phụ thuộc mạng hay file bên ngoài.

## Quy mô

- 61.436 trang kịch bản, 61.289 câu hội thoại, 1.165.911 chữ chính văn, tổng 45 điểm chương.
- 13 điểm lựa chọn, 15 điểm kết cục: 6 tuyến nữ chính (Noa / Amane / Kurumi / Kaguya / Orie /
  Fumika), 2 BAD END, 1 END, 6 lần quay trang tiêu đề.
- Gói tài nguyên 6,26 MiB; tập con phông tiếng Trung 16 px gồm 3.417 code point.

## Thao tác

| Phím | Khi đọc | Danh sách / lựa chọn |
| --- | --- | --- |
| Nhấn ngắn OK | Sang câu tiếp; nhấn khi đang gõ chữ thì hiện toàn văn trước | Xác nhận |
| Nhấn giữ OK | Mở menu | Quay lại lớp trên |
| Nhấn ngắn UP / DOWN | Sang câu tiếp | Di chuyển con trỏ |
| Nhấn giữ UP | Tua nhanh, nhả là dừng | - |
| Nhấn giữ DOWN | Bật/tắt tự động đọc | - |

Trang tiêu đề dùng UP / DOWN để chọn, OK để vào, nhấn giữ OK tắt máy. Menu cung cấp đọc tiếp, lưu, đọc lưu,
bỏ qua chương và nhảy chương.

## Ghi chú hiện thực

- Trình đọc giữ hệ trang LVGL của ATRI / Starry Sky Railroad, và bổ sung hệ nhánh dữ liệu của bản gốc: 15 kết cục,
  5 cổng flag (11 quy tắc / 54 điều kiện), 18 lệnh cấm vào và 38 lệnh cấm thoát, tất cả lấy từ
  `branch.json`; cổng trỏ tới lựa chọn không tồn tại thì build thất bại ngay.
- Canvas RGB565 150 KB không cấp bộ đệm giải mã tạm: nền, ảnh sự kiện, bản vá và sprite được giải mã thẳng
  vào canvas qua callback tjpgd; sprite blit từng dòng từ Flash bằng mask 1bpp.
- Vùng kịch bản khoảng 1,9 MiB (bảng trang, dòng mã chính văn, bảng lựa chọn, bảng nhánh) thường trú dưới dạng ánh xạ chỉ đọc khi chạy;
  đoạn ảnh dùng cửa sổ trượt `esp_partition_mmap` 256 KB, lấy ảnh là giải mã.
- Host test đi trọn bảng trang từng trang, và đi riêng hết sáu tuyến nữ chính, bao phủ điểm kết cục, cổng và bố cục phân trang.

## Phát hành

- Nhánh: `feature/tsxx-reboot`
  (<https://github.com/Shinku-Chen/ai-passport/tree/feature/tsxx-reboot>)
- Release: `v0.1.1-tsxx-reboot`
  (<https://github.com/Shinku-Chen/ai-passport/releases/tag/v0.1.1-tsxx-reboot>)
- Mục cộng đồng: <https://ai-passport.folotoy.cn/plays/re-boot-galgame>
- Firmware: `FoloToy-AI-Passport-full.bin`, **8.135.520 B** (ảnh hợp nhất)

## Nguồn gốc

- Nguồn: [`hezdaaa/tsxxreboot-miband`](https://github.com/hezdaaa/tsxxreboot-miband)
  — chuyển giao fan quick app vòng tay Xiaomi, không khai báo giấy phép; bản quyền kịch bản, sprite và nền thuộc về YuzuSoft và nhà phát hành gốc.
- Nền trình đọc: hệ trang LVGL ATRI / Starry Sky Railroad của fork này.
