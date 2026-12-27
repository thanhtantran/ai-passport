<p align="right">
  <strong>Tiếng Việt</strong> · <a href="firmware-layout.md">English</a>
</p>

# Bố cục firmware

Kho mã này là ví dụ nền tối giản dành cho firmware người dùng tự định nghĩa, nhắm tới
ESP32-C3 có 8 MB Flash. Bố cục mặc định không dành trước phân vùng danh tính sản phẩm, OTA hoặc dữ liệu chưa dùng.

## Bố cục mặc định

Bảng phân vùng mặc định chỉ gồm:

| Phân vùng | Loại/subtype | Offset | Kích thước | Mục đích |
| --- | --- | ---: | ---: | --- |
| `nvs` | data/NVS | `0x9000` | `0x6000` | Kho khóa-giá trị của ESP-IDF và ứng dụng |
| `phy_init` | data/PHY | `0xF000` | `0x1000` | Dữ liệu khởi tạo PHY |
| `factory` | app/factory | `0x10000` | `0x7F0000` | Ảnh ứng dụng duy nhất, chiếm toàn bộ Flash còn lại |

Bố cục mặc định không có slot OTA; nó chỉ là điểm xuất phát, không giới hạn firmware người dùng.

## Bố cục tùy chỉnh

Người dùng có thể sửa `partitions.csv` theo nhu cầu ứng dụng, điều chỉnh kích thước và offset phân vùng, cũng như thêm hoặc
xóa phân vùng. Bảng tùy chỉnh có thể chứa slot OTA, phân vùng hệ thống file/tài nguyên hoặc dữ liệu riêng khác của ứng dụng.
Bố cục phải nằm trong biên thiết bị 8 MB, không chồng lấn, và offset nạp ảnh ứng dụng phải là điểm bắt đầu của một phân vùng app
có đủ dung lượng. Khi dự án phái sinh thay đổi bố cục, nên cập nhật đồng bộ tài liệu và hướng dẫn nạp của dự án đó.

## Kiểm chứng bắt buộc

Chạy:

```bash
./tools/validate.sh --firmware
```

Script sẽ build trong thư mục cách ly và sinh ảnh hợp nhất, đọc offset ảnh thực tế từ `flash_args`,
kiểm chứng MD5 bảng phân vùng, biên phân vùng, tính duy nhất của nhãn và không chồng lấn, đồng thời xác nhận offset ứng dụng tương ứng với một
phân vùng app đủ dung lượng. Cổng kiểm tra không bắt buộc danh sách phân vùng mặc định. CI chạy cùng cổng kiểm tra đó.

Mọi ảnh được liệt kê trong `flash_args` (gồm cả tài nguyên tùy chỉnh và dữ liệu OTA) đều phải tồn tại, không rỗng,
và khớp từng byte với vị trí tại offset đã cấu hình trong file hợp nhất. Phạm vi ảnh không được vượt quá 8 MB, cũng không được chồng lấn nhau.
Ảnh bổ sung phải nằm trọn trong một phân vùng thực sự đã cấu hình, được phép bắt đầu từ offset bên trong phân vùng đó.
Chỉ khai báo phân vùng tài nguyên không yêu cầu cài sẵn ảnh, nhưng một khi đã liệt kê ảnh trong `flash_args` thì phải kiểm chứng nó.

Chỉ tải lên `build/FoloToy-AI-Passport-full.bin`. Ảnh ứng dụng đơn lẻ có tên gần giống
`build/FoloToy-AI-Passport.bin` không chứa bootloader và bảng phân vùng.

<a id="烧录与已存数据"></a>
## Nạp và dữ liệu đã lưu

> **Trước khi tải (nạp) firmware mới xuống thiết bị, không cần sao lưu firmware sẵn có trong thiết bị.** Quy trình này không yêu cầu
> đọc firmware gốc ra trước, cũng không lấy việc lưu toàn bộ ảnh Flash làm điều kiện tiên quyết. Firmware mới sẽ ghi đè firmware gốc;
> quy trình này không giữ bản sao có thể tự động quay lui, cũng không cam kết khôi phục được firmware gốc.

Bản thân firmware và dữ liệu người dùng là khác nhau. Nếu cần giữ thiết lập NVS sẵn có, bản ghi ứng dụng hoặc file, nên
xuất hoặc lưu riêng trước khi nạp bằng cách mà ứng dụng gốc hỗ trợ. Không cần sao lưu firmware gốc không có nghĩa dữ liệu người dùng
chắc chắn được giữ, cũng không có nghĩa được mặc định xóa toàn bộ chip.

Ảnh hợp nhất đã kiểm chứng được ghi từ `0x0`. File hợp nhất sẽ lấp đầy các khoảng trống giữa các ảnh, nên
khi nạp có thể đặt lại vùng NVS và PHY data. Khi khởi tạo thiết bị trắng hoặc có ý định nạp lại toàn bộ hãy dùng ảnh hợp nhất;
trong phát triển thường ngày nếu muốn giữ trạng thái NVS sẵn có, nên dùng `idf.py flash` theo từng phần, đồng thời yêu cầu bố cục phân vùng
tương thích và mục tiêu nạp không ghi đè các vùng dữ liệu này. `idf.py erase-flash` sẽ xóa toàn bộ dữ liệu người dùng,
không nên dùng làm bước chuẩn bị thường lệ; chỉ thực hiện khi thực sự cần xóa toàn bộ chip và đã lưu dữ liệu cần giữ.
