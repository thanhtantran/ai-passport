<p align="right">
  <strong>Tiếng Việt</strong> · <a href="merged-image-flashing-and-stored-data.md">English</a>
</p>

# Nạp ảnh hợp nhất tác động thế nào tới dữ liệu đã lưu

Mục này rút ra từ nghiệm thu thiết bị thật của **《Chủ tịch Hiệp hội Asuka không chịu thua》** (Asunabi): cùng một ảnh, cùng một bo mạch, lại cho
hai câu trả lời khác nhau cho "nạp kiểu này có xóa dữ liệu thiết bị không" — mà câu trả lời phụ thuộc vào cách nạp nào được dùng.

## Ảnh hợp nhất là 0xFF ở chỗ không có nội dung cần ghi

Sản phẩm giao đi là ảnh merged nạp trọn từ 0x0. Trong bảng phân vùng mặc định NVS ở `0x9000` (24 KiB),
`phy_init` ở `0xF000` (4 KiB). Trong ảnh 7.917.142 byte này, hai khoảng đó toàn là `0xFF` —
`merge-bin` lấp các khoảng trống giữa vùng khởi động, bảng phân vùng, ứng dụng và phân vùng dữ liệu bằng 0xFF.

Những `0xFF` này chỉ là phần lấp, không phải cam kết giữ dữ liệu. Ảnh merged ghi từ `0x0`, phủ toàn bộ dải địa chỉ
nó chứa; công cụ ghi sẽ xóa-ghi mọi sector file này chạm tới, NVS và `phy_init` đều nằm trong đó. Chính sách nạp của kho mã cũng viết như vậy:
file merged lấp luôn khoảng trống giữa các ảnh, nên nạp trọn có thể đặt lại vùng dữ liệu NVS và PHY.

## Nạp từng đoạn và nạp trọn là hai thao tác khác nhau

Cùng một ảnh, cùng một bo mạch, nạp hai lần cách nhau vài phút:

- Lần đầu nạp xong khởi động, log ứng dụng cho thấy nó **khôi phục** bản lưu từ NVS (điểm đọc tiếp là chương 10).
- Lần hai nạp xong khởi động, cùng firmware đó lại cho thấy **không có bản lưu**, dùng giá trị mặc định.

Hai lần đều không hỏng, cũng không ghi thất bại, nhưng hai kết quả không nhất quán. Sự không nhất quán đó chính là kết luận: nạp trọn không thể
được mô tả là "sẽ giữ dữ liệu đã lưu", nạp xong khởi động bình thường cũng không phải bằng chứng dữ liệu được giữ.

- **Nạp từng đoạn** (`idf.py flash`, hoặc ghi từng đoạn theo offset cấu hình trong bảng phân vùng) có thể giữ nguyên các sector vùng dữ liệu không ghi tới, với điều kiện
  bảng phân vùng tương thích, địa chỉ đích không phủ vùng dữ liệu. Trong phát triển bình thường khi cần giữ trạng thái NVS hiện có,
  dùng chính cách nạp này.
- **Nạp trọn ảnh merged** phủ toàn dải địa chỉ của file, gồm NVS và `phy_init`, có thể đặt lại hai
  vùng này. Nó hợp cho lần nạp đầu thiết bị trống hoặc cố ý làm một lần làm mới toàn bộ; đừng hứa sau khi nạp kiểu này NVS và dữ liệu người dùng đã lưu còn nguyên.

## Vậy nên làm thế nào

- **Muốn giữ dữ liệu**: trước tiên dùng cách ứng dụng hỗ trợ xuất hoặc lưu riêng dữ liệu, rồi nạp từng đoạn, xác nhận bảng phân vùng tương thích,
  đích ghi không phủ vùng dữ liệu; đừng mù quáng nạp trọn ảnh merged.
- **Muốn xóa dữ liệu**: làm rõ ràng, và nói rõ đã làm cách nào — ứng dụng tự xóa không gian tên của mình, hoặc gọi `erase_region` rõ ràng trên phân vùng đó.
  Đừng dựa vào ghi trọn thay cho xóa.
- **Báo cáo kiểm thử thiết bị thật thì ghi rõ dùng cách nạp nào, dữ liệu nào được giữ lại**, chứ không mặc định một kết quả:
  log khởi động thường sẽ cho biết, ví dụ "đã khôi phục bản lưu" hay "dùng giá trị mặc định".
- **Nghiệm thu phát hành phải nạp sản phẩm đã phát hành**, không phải build cục bộ; thói quen này đã ghi trong
  [Bộ đệm tĩnh tính theo màn hình, và kiểm chứng sản phẩm đã phát hành](release-artifact-verification.vi.md).

## Liên quan

- [Tên gói tài nguyên là khế ước giữa bộ đóng gói và firmware](asset-pack-name-contract.vi.md)
- [Tắt ngoại vi trên bo trước khi ngủ sâu](deep-sleep-peripheral-power-off.vi.md)
