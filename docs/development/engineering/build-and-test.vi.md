<p align="right">
  <strong>Tiếng Việt</strong> · <a href="build-and-test.md">English</a>
</p>

# Xây dựng và kiểm chứng (Build & Test)

Sử dụng ESP-IDF 5.5.3. Khi dùng máy mới hoặc thiếu toolchain, trước tiên hoàn tất cài đặt theo
[hướng dẫn môi trường](environment-setup.vi.md).

> **Trước khi tải (nạp) firmware mới xuống thiết bị, không cần sao lưu firmware sẵn có trong thiết bị.** Không yêu cầu
> đọc firmware gốc ra trước, cũng không lấy việc sao lưu firmware gốc làm điều kiện tiên quyết khi nạp. Việc nạp sẽ ghi đè firmware gốc và không tự động khôi phục
> firmware gốc. Điều này không có nghĩa dữ liệu người dùng sẽ được giữ lại: nếu cần giữ các thiết lập hoặc bản ghi sẵn có, nên
> xuất hoặc lưu riêng trước. Chi tiết xem [nạp và dữ liệu đã lưu](firmware-layout.vi.md#烧录与已存数据).

> Khi biên dịch firmware ưu tiên chạy `./tools/validate.sh --firmware`. Khi khởi tạo thiết bị trắng hoặc có ý định nạp lại toàn bộ,
> ghi `build/FoloToy-AI-Passport-full.bin` đã kiểm chứng từ `0x0`;
> ảnh hợp nhất có thể đặt lại NVS, khi cần giữ trạng thái NVS sẵn có hãy dùng `idf.py flash` theo từng phần.
> `idf.py build` và
> `idf.py flash` chỉ là lệnh phát triển tăng dần, không phải cách bàn giao mặc định.

```bash
source <ESP-IDF-v5.5.3-duong-dan>/export.sh
idf.py --version             # Phải in ra ESP-IDF v5.5.3
./tools/validate.sh --firmware # Ưu tiên: biên dịch và kiểm chứng firmware hợp nhất 0x0
idf.py set-target esp32c3     # Cấu hình chip đích (chạy sau fresh checkout/đổi target)
idf.py build                  # Tùy chọn: biên dịch app tăng dần
idf.py flash monitor          # Tùy chọn: nạp app tăng dần
idf.py fullclean              # Chỉ xóa trạng thái sinh ra đã cũ (đừng dùng để dọn thay đổi mã người dùng)
```

`idf.py fullclean` không thể giúp `sdkconfig` sẵn có đồng bộ đầy đủ với defaults đã thay đổi. Khi cần tạo lại
target hoặc đã theo dõi defaults, hãy giữ các thiết lập cục bộ có chủ đích, rồi chạy
`idf.py set-target esp32c3`.

### Tăng tốc biên dịch lặp lại

ccache có thể tái sử dụng kết quả biên dịch đã có khi mã nguồn cần biên dịch lại. ESP-IDF 5.5.3 mặc định không bật
ccache. Sau khi kích hoạt ESP-IDF, trước tiên xác nhận ccache khả dụng, rồi bật cho một lần build (các lệnh dưới đây
cũng áp dụng cho shell Linux/macOS và terminal ESP-IDF gốc trên Windows):

```text
ccache --version
idf.py --ccache build
```

Cũng có thể bật trong shell Linux/macOS hiện tại và tiến trình con để script kiểm chứng cùng sử dụng:

```bash
export IDF_CCACHE_ENABLE=1
idf.py build
```

Đây là tùy chọn của `idf.py`, không phải cấu hình `sdkconfig` hay `menuconfig`. Khi cần bật lặp lại trong dự án hoặc CI,
hãy truyền rõ `--ccache`, hoặc đặt
`IDF_CCACHE_ENABLE=1` trong môi trường build đó; đừng tự ý sửa file khởi động shell. Xem
[định nghĩa tùy chọn ESP-IDF 5.5.3](https://github.com/espressif/esp-idf/blob/v5.5.3/tools/idf_py_actions/core_ext.py).

Trước tiên kiểm tra cấu hình bộ đệm hiện tại, đừng giả định đường dẫn cố định:

```text
ccache --show-config
ccache --show-stats
```

`cache_dir` thực tế phụ thuộc phiên bản ccache, nền tảng, cấu hình và `CCACHE_DIR`, không phải lúc nào cũng là
`~/.ccache`. Hãy đặt nó ngoài `build/` và thư mục kiểm chứng tạm, để khi dọn các thư mục này vẫn giữ được
bộ đệm. Xóa bộ đệm không phải bước build thường ngày. Chỉ khi thực sự cần xóa bộ đệm hiện tại mới dùng
`ccache --clear` (giữ lại file cấu hình) thay vì xóa cả thư mục; thao tác này cũng xóa kết quả biên dịch
của các dự án khác dùng chung bộ đệm. Xem [sổ tay ccache](https://ccache.dev/manual/latest.html).

Phần mềm diệt vi rút hoặc bảo mật điểm cuối trên Windows quét thời gian thực có thể làm build chậm, nhưng nên chẩn đoán nút cổ chai trước.
Microsoft Defender có thể dùng
[trình phân tích hiệu năng](https://learn.microsoft.com/en-us/defender-endpoint/performance-analyzer-reference),
kết quả phân tích không có nghĩa là gợi ý tự động thêm ngoại lệ. Ngoại lệ làm giảm khả năng bảo vệ và là biện pháp tùy chọn:
phải được người dùng hoặc quản trị viên phê duyệt theo chính sách bảo mật áp dụng, rồi giới hạn ngoại lệ ở phạm vi nhỏ nhất của vấn đề đã xác nhận.
Đừng mặc định loại trừ cả thư mục cài ESP-IDF, thư mục toolchain hay toàn bộ dự án, cũng đừng tắt bảo vệ thời gian thực.

Kho mã commit `dependencies.lock` để cố định kết quả phân giải ESP-IDF Managed Components. Sau khi sửa `idf_component.yml` phải dùng ESP-IDF 5.5.3 tạo lại file khóa, review thay đổi phiên bản và commit cùng manifest; build thông thường không nên sinh ra khác biệt file khóa chưa commit.

Cổng firmware dùng thư mục build tạm hoàn toàn mới và sinh `sdkconfig` cách ly từ `sdkconfig.defaults` của kho mã. Nó không đọc hay ghi đè `sdkconfig` ở thư mục gốc của lập trình viên. Trước khi dọn build tạm, hãy lưu trữ firmware đã kiểm chứng và sản phẩm gỡ lỗi khớp, rồi chép ảnh hợp nhất đã kiểm chứng vào `build/FoloToy-AI-Passport-full.bin`. Cổng kiểm tra đồng thời kiểm chứng [bố cục firmware đã cấu hình hiện tại](firmware-layout.vi.md): đọc offset ảnh từ `flash_args`, kiểm tra MD5, biên và không chồng lấn của bảng phân vùng, đồng thời xác nhận ứng dụng bắt đầu từ đầu phân vùng app đã cấu hình và không vượt quá phân vùng. Cho phép bố cục phân vùng tùy chỉnh của người dùng.

### Lưu giữ sản phẩm gỡ lỗi crash khớp

Mỗi lần cổng firmware thành công đều để lại cục bộ bản lưu trữ
`build/firmware/<full-bin-sha256>/`. `manifest.json` ghi SHA-256 của ảnh đầy đủ và ELF, các trường
phiên bản dự án/ứng dụng/IDF, offset, cùng kích thước và hàm băm của mọi file được giữ. Bản lưu trữ gồm:

- Ảnh hợp nhất đã kiểm chứng cùng ELF ứng dụng, MAP và ảnh ứng dụng.
- `bootloader/bootloader.bin`, `partition_table/partition-table.bin` và `flash_args`.

Có thể kiểm chứng lại mà không cần build lại, không cần ghi vào bản lưu trữ:

```text
python3 tools/archive_firmware.py verify <archive-directory>
```

Với thư mục build đã có, `python3 tools/archive_firmware.py create <build-directory>`
sẽ chạy cùng bước kiểm chứng lưu trữ, nhưng không chạy host tests, cũng không chứng minh dùng mã nguồn/cấu hình hiện tại;
không thể thay thế cổng kiểm tra. Công cụ lưu trữ không yêu cầu kích hoạt ESP-IDF.

Công cụ kiểm tra SHA-256 của ELF có khớp với danh tính nhúng trong ảnh ứng dụng, và kiểm tra các ảnh từng phần được giữ
có khớp với ảnh hợp nhất. Khi phân tích crash của firmware tương ứng hãy dùng ELF đó, không lấy ELF biên dịch lại sau đó
thay thế, nhất là khi phiên bản có `-dirty`. MAP không có danh tính nhúng, được bảo vệ bằng cách lưu cùng lần build
và hàm băm trong danh mục; khi firmware/ELF khớp từng byte với các file được giữ khác, việc lưu trữ lặp sẽ tái sử dụng
bản lưu trữ đã kiểm chứng đầu tiên và MAP, vì đường dẫn build tạm có thể làm thay đổi nội dung MAP. Không ghi đè bản lưu trữ xung đột.

Ảnh phân vùng tùy chỉnh thêm không được lưu thành file riêng, nhưng nội dung của nó vẫn có thể nằm trong ảnh hợp nhất;
đây **không phải** gói nạp từng phần đầy đủ, cũng không bảo đảm đã làm sạch. Các ảnh khớp bổ sung mà việc nạp từng phần
riêng của người dùng cần, nên được kiểm tra nội dung rồi lưu riêng. Coi `flash_args` là dữ liệu, không thực thi như script shell.

Kiểm chứng thất bại vẫn có thể để lại `build/FoloToy-AI-Passport-full.bin` cũ và bản lưu trữ lịch sử,
không được coi chúng là sản phẩm mới của lần build thất bại này. Khi bàn giao hãy đưa đường dẫn lưu trữ thành công thực tế và hàm băm
ảnh đầy đủ; hàm băm khớp không có nghĩa phần cứng đã qua nghiệm thu, cũng không chứng minh người phát hành đáng tin.

`build/` vẫn bị Git bỏ qua. Firmware và file gỡ lỗi có thể chứa thông tin xác thực nhúng hoặc dữ liệu riêng tư khác,
không được tự động commit hay tải lên. Quy trình CI/phát hành hiện có vẫn chỉ tải lên sản phẩm đã cấu hình, không tải các
gói gỡ lỗi này; khi runner bị xóa, bản lưu trữ cục bộ cũng mất. Trước khi mở rộng phạm vi lưu giữ/tải lên phải xem xét rõ
nội dung và quyền truy cập. Lệnh build/lưu trữ không nạp firmware vào thiết bị.

Nền hiện tại có một kiểm thử logic thuần chạy độc lập:

```bash
cc -std=c11 -Wall -Wextra -Werror -Imain \
  tests/test_ui_pixel_math.c main/ui_pixel_math.c \
  -o /tmp/test_ui_pixel_math
/tmp/test_ui_pixel_math
```

Cổng tĩnh còn biên dịch BSP và bản cài đặt demo thật cùng các stub nền tảng gọn nhẹ; kiểm thử tiêm lỗi bao gồm bàn giao và thử lại dừng tác vụ, lỗi ghi âm, hoàn tác khởi động Wi-Fi/BLE, phân bổ nút bấm và lỗi ADC, khóa và thử lại khởi tạo LVGL, mở/ngủ/thức phục hồi codec. Chỉ cần trình biên dịch C trên máy chủ và Python, không phụ thuộc ESP-IDF hay Managed Components đã tải xuống. Các kiểm thử này không chứng minh thời gian thực, hành vi điện hoặc tương thích thiết bị; cổng firmware sẽ biên dịch với phụ thuộc đã khóa.

Kiểm thử máy chủ của demo nền (`ui_pixel_math`, điều hướng demo, kiểm thử tiêm lỗi runtime demo, và hợp đồng dây nối ngủ sâu và đánh thức bằng nút) chỉ chạy khi `main/demo.h` tồn tại. Nhánh ứng dụng phái sinh thay thế demo có thể xóa `main/demo.h` cùng các file nguồn `demo_*`, `ui_pixel*`; khi đó cổng tĩnh sẽ in `Baseline demo tests: SKIPPED`, và phải báo cáo là chưa chạy. Hãy xóa demo theo trọn gói: chỉ cần `main/demo.h` còn, mọi kiểm thử demo đều bắt buộc phải đạt. Khi `main/key_guard.h` tồn tại, kiểm thử hành vi của nó luôn chạy, và kiểm thử BSP luôn chạy.

Cửa ngõ kiểm chứng thống nhất:

```bash
./tools/validate.sh --static    # tính nhất quán kho mã, độ phủ glyph, workflow, liên kết tài liệu, thông tin nhạy cảm, host tests
./tools/validate.sh --firmware  # build ESP-IDF, merge-bin, kiểm tra offset và bố cục hiện tại
./tools/validate.sh             # kiểm chứng đầy đủ
```

Trên Windows PowerShell có thể dùng cửa ngõ tương đương, mode và ý nghĩa biến `ACTIONLINT` / `ACTIONLINT_BIN` / `CC`
giống hệt:

```powershell
.\tools\validate.ps1 --static    # tính nhất quán kho mã, độ phủ glyph, workflow, liên kết tài liệu, thông tin nhạy cảm, host tests
.\tools\validate.ps1 --firmware  # build ESP-IDF, merge-bin, kiểm tra offset và bố cục hiện tại
.\tools\validate.ps1             # kiểm chứng đầy đủ; hãy chạy trong terminal đã kích hoạt ESP-IDF 5.5.3
```

Kiểm chứng đầy đủ yêu cầu kích hoạt ESP-IDF 5.5.3 trước. CI và cục bộ dùng cùng một script; nếu CI và cục bộ hành xử khác nhau, hãy sửa script hoặc môi trường trước, không duy trì hai bộ lệnh.

Thay đổi liên quan ngoại vi vật lý bắt buộc phải chạy danh sách nghiệm thu trong hướng dẫn phần cứng trên thiết bị thật, và ghi nhận riêng "biên dịch thành công" với "kiểm chứng phần cứng thành công".

Cộng đồng chỉ được tải lên `build/FoloToy-AI-Passport-full.bin` đã kiểm chứng, không được tải ảnh ứng dụng đơn lẻ
`build/FoloToy-AI-Passport.bin`, vì file sau không chứa bố cục firmware đầy đủ và đã kiểm chứng.
