<p align="right">
  <strong>Tiếng Việt</strong> · <a href="PULL_REQUEST_TEMPLATE.md">English</a>
</p>

> GitHub mặc định dùng mẫu PR tiếng Anh. File này chỉ là bản tham khảo điền bằng tiếng Việt; tiêu đề và thân PR gửi đi vẫn phải dùng tiếng Anh.

## Tóm tắt

<!-- PR này giải quyết vấn đề gì? Hành vi người dùng thấy được thay đổi ra sao? -->

## Phạm vi và tương thích

- Bo mạch/phiên bản bị ảnh hưởng:
- Hệ thống con bị ảnh hưởng:
- Ảnh hưởng dây nối hoặc ánh xạ chân: không
- Ảnh hưởng Flash, phân vùng hoặc dữ liệu lưu bền: không
- Ảnh hưởng tương thích ngược: không
- Ảnh hưởng quy trình phát hành: không

## Kiểm chứng

| Kiểm tra | Kết quả | Bằng chứng hoặc ghi chú |
| --- | --- | --- |
| Build | PASS / FAIL / NOT RUN | |
| Host tests | PASS / FAIL / NOT RUN | |
| Device tests | PASS / FAIL / NOT RUN | |
| Unverified | — | Liệt kê các kiểm tra còn cần bo mạch, thiết bị đo hoặc người dùng hoàn tất |

Các lệnh đã chạy:

```text
./tools/validate.sh
```

## Bằng chứng trên thiết bị thật

<!-- Khi áp dụng, ghi phiên bản bo mạch, hành vi quan sát được, log, kết quả đo và ảnh/chụp màn hình. Cấm chứa thông tin xác thực hoặc bí mật QR thiết bị. -->

## Danh sách kiểm tra

- [ ] Đã xem xét toàn bộ diff, loại trừ file không liên quan hoặc file sinh ra.
- [ ] Đã chạy các lệnh kiểm chứng liên quan, hoặc nêu lý do chưa chạy.
- [ ] Đã báo cáo riêng build, host tests và device tests.
- [ ] Đã cập nhật tài liệu có thẩm quyền tương ứng khi sự thật phần cứng hoặc hành vi lâu dài thay đổi.
- [ ] Đã tuân theo quyền sở hữu changelog: PR thường không sửa changelog; PR chuẩn bị phát hành cập nhật đồng thời cả file tiếng Anh và tiếng Việt.
- [ ] Đã xóa thông tin xác thực, liên kết thiết bị riêng tư, dữ liệu cá nhân và log chưa làm sạch.
