<p align="right">
  <strong>Tiếng Việt</strong> · <a href="asset-pack-name-contract.md">English</a>
</p>

# Tên tài sản đóng gói là hợp đồng giữa bộ đóng gói và firmware

Mục này rút ra từ bản phát hành **《Asunabi》** (Chim bay không chịu thua). Ứng dụng đó đọc
phần hình ảnh và kịch bản chương từ một phân vùng flash chỉ đọc, thay vì biên dịch vào
image ứng dụng; phân vùng được tạo lúc biên dịch từ một cây nguồn nằm ngoài firmware.

## Tra tên không thấy là màn hình đen, không phải báo lỗi

Trình đọc dùng các chuỗi ký tự literal để tra cứu vài tên trong gói tài sản, ví dụ ảnh nền tiêu đề `bg/index_bg.png`. Bộ đóng gói lại lưu chính bitmap đó dưới tên `index_bg.png` (bỏ mất tiền tố thư mục khi thu thập ảnh), nên tra cứu không thấy. Không có gì thất bại: bản build toàn xanh, bitmap đúng là có trong gói (77,824 byte, có thể thấy bằng trình kiểm tra gói), bằng chứng duy nhất là một dòng cảnh báo trong log khởi động. Màn hình rơi về đường dự phòng, tức màu đen, kết quả là bản phát hành này khởi động ra màn hình tiêu đề nền đen, còn hình ảnh đó nằm ngay trong cùng image cách vài trăm KB mà không được dùng.

Hãy coi mọi tên mà firmware tra cứu là một hợp đồng với bộ đóng gói, và làm cho lỗi thật to: tra không thấy tên tối thiểu phải là lỗi lúc biên dịch hoặc lúc chạy test, chứ không phải một đường dự phòng im lặng vẫn "khởi động được".

## Gói placeholder che giấu sự không khớp này

Khi thư mục hình ảnh bị thiếu, bộ đóng gói tạo ra một gói placeholder để bản clone không có tài sản của bên thứ ba vẫn cấu hình, build và khởi động được. Đường đi đó có tên đúng — tên của nó là các mục tô màu đặc viết tay. Vì vậy sự không khớp về tên chỉ lộ ra khi tài sản thật trở thành bản build mặc định, mà cấu hình đó chính là loại cấu hình mà bản phát hành giao đi.

Nếu cùng một pipeline có hai nguồn cho cùng một đầu ra (tài sản thật và gói placeholder), hãy đối chiếu từng nguồn với firmware, chứ không chỉ đối chiếu chúng với nhau.

## Một chỗ khai báo, một test

Cách sửa là để danh sách ảnh UI của bộ đóng gói lưu trực tiếp **tên pack** (đồng thời cũng là đường dẫn tương đối dưới cây nguồn), như vậy tên chỉ được định nghĩa ở một chỗ, rồi assert nó với các chuỗi tra cứu literal của firmware:

- Duyệt các lệnh gọi tra cứu trong mã nguồn firmware (ví dụ `gal_assets_find(..., "name")`), thu thập các chuỗi literal bên trong.
- Đối chiếu với khai báo của bộ đóng gói: tên firmware tra cứu nhưng bộ đóng gói không bao giờ đóng gói, và ảnh UI được đóng gói nhưng không ai tra cứu, cả hai đều tính là thất bại.
- Làm cho test này không phụ thuộc vào thư viện đồ họa: import bộ đóng gói như một module (thư viện đồ họa của nó được import lười), đọc trực tiếp khai báo, nhờ đó nó chạy chung trong bộ test host với phần logic còn lại.
- Nối nó vào script kiểm tra của kho lưu trữ — đây mới là mấu chốt để CI chứ không phải test trên thiết bị thật phát hiện hồi quy.

## Ước lượng phân vùng theo tài sản nguồn

3.0 MiB hình ảnh nguồn (89 tệp PNG) cộng 30 kịch bản chương JSON, sau khi đóng gói là 3.55 MiB: khoảng 3.19 MiB dữ liệu ảnh, phần còn lại là kịch bản và các pool văn bản của chúng. Phân vùng là 4 MiB, bộ đóng gói nhận một giới hạn tối đa và **làm build thất bại** khi không chứa đủ, thay vì tạo ra image bị cắt cụt, nhờ vậy hai con số này không thể âm thầm lệch nhau. Hình ảnh được thu nhỏ theo kích thước màn hình lúc đóng gói, chứ không lưu theo độ phân giải nguồn; sprite nhân vật được cắt về vùng thực sự có thể xuất hiện trên màn hình trước khi lấy hộp bao alpha.

## Tài sản đã vào kho thì CI cần thư viện đồ họa

Sau khi hình ảnh được đưa vào kho, mỗi lần build đều đóng gói tài sản thật, mà đóng gói cần có thư viện đồ họa (ở đây là Pillow) trong trình thông dịch mà bản build IDF dùng. Workflow cài đặt nó thì bản phát hành kích hoạt bằng tag mới đáng tin; thiếu bước này, cùng bản build đó sẽ đỏ ở bước đóng gói — ít nhất đó là một lỗi thật to, đúng ngược lại với vấn đề ở đầu bài này.

## Liên quan

- [Nạp image gộp ảnh hưởng gì đến dữ liệu đã lưu](merged-image-flashing-and-stored-data.vi.md)
- [Bộ đệm tĩnh tính theo màn hình, và xác minh sản phẩm phát hành](release-artifact-verification.vi.md)
