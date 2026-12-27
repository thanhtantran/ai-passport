<p align="right">
  <strong>Tiếng Việt</strong> · <a href="device-test-storage-images.md">English</a>
</p>

# Ảnh bộ nhớ cho kiểm thử thiết bị

Một số bài kiểm thử thiết bị cần một thiết bị đã được sử dụng vài tháng: logic mốc kích hoạt ở 480 thẻ, hành vi sau 2000 thẻ, cờ tắt tiếng được bật từ nhiều tuần trước. Bấm nút hàng nghìn lần không phải là cách dựng kiểm thử. Dùng ESP-IDF tạo toàn bộ ảnh phân vùng NVS và nạp vào địa chỉ offset của phân vùng, chỉ một lần nạp là có thể khiến thiết bị khởi động từ bất kỳ trạng thái lưu trữ nào. Kinh nghiệm đến từ một vòng kiểm thử thiết bị phát hành chạy đủ bốn vòng theo cách này — bao gồm "chỉ còn thiếu một lần rút là chạm bậc phát sáng đầu tiên", thiết bị đã tắt tiếng, và một giá trị vượt giới hạn.

## Tạo ảnh bằng trình tạo của ESP-IDF

`nvs_partition_gen.py generate <csv> <out.bin> <size>` biến một tệp CSV nhỏ thành ảnh phân vùng hoàn chỉnh. CSV bắt đầu bằng tiêu đề `key,type,encoding,value`, dòng tiếp theo khai báo namespace (type là `namespace`), mỗi dòng sau đó là một khóa cùng kiểu, mã hóa và giá trị. Mã hóa phải khớp với cách firmware thực sự đọc (số nguyên, chuỗi, blob), và tạo đúng kích thước của phân vùng đích. Đặt CSV cạnh ghi chú kiểm thử: nó chính là định nghĩa dễ đọc của "trạng thái thiết bị".

## Nạp vào offset phân vùng và hiểu rõ nó thay thế những gì

Ghi ảnh đã tạo vào địa chỉ offset của phân vùng NVS sẽ chỉ thay thế trạng thái lưu trữ, không đụng tới ứng dụng. Thao tác này có hai tính chất phải biết:

- **Nó thay thế toàn bộ namespace trong phân vùng**, bao gồm cả dữ liệu mà các ứng dụng khác trên thiết bị lưu ở đó. Khi trên thiết bị còn dữ liệu của ứng dụng khác, phải xin phép chủ thiết bị và sao lưu trước.
- **Chỉ nạp ảnh ứng dụng thì dữ liệu hiện có được giữ nguyên** — các bài kiểm thử cần xuất phát từ trạng thái thật của thiết bị dùng con đường ngược lại này. Ảnh hưởng của từng cách nạp đối với dữ liệu đã lưu (ảnh hợp nhất ghi toàn bộ từ 0x0, nạp phân đoạn, ảnh thành phần riêng lẻ nạp vào offset của nó) được ghi tại [Nạp ảnh hợp nhất tác động gì tới dữ liệu đã lưu](../shinku-chen/merged-image-flashing-and-stored-data.vi.md).

Những trạng thái nên dựng (thay vì bấm tay): cách mốc đúng một lần rút (479/480) để lần bấm đầu tiên vượt qua nó; thiết bị đã bật cờ tắt tiếng; một giá trị vượt giới hạn mà firmware tin tưởng nhưng không bao giờ tự ghi ra (chỉ số cảnh vượt giới hạn), dùng để chứng minh đường dự phòng trên phần cứng thật. Định dạng lưu trữ phải khớp hoàn toàn với firmware — mục đích là lần khởi động sau khi nạp trông như một thiết bị đã dùng vài tháng.

## Kỷ luật cổng nối tiếp trước và sau khi nạp

- **Ghi log khởi động bằng vòng lặp mở lại có thử lại.** Hard reset khiến cổng USB liệt kê lại, còn tiến trình ghi đang mở sẽ ngừng nhận dữ liệu nhưng trông vẫn bình thường — "không có log" không chứng minh "khởi động yên ắng". Mở, chờ qua cửa sổ reset; không có log thì đóng rồi mở lại cho đến khi có. Sự thật cổng liệt kê lại được ghi tại [Tiết kiệm năng lượng khi rảnh với liên kết BLE luôn bật](../shinku-chen/ble-active-idle-power.vi.md).
- **Mở cổng với DTR và RTS được kéo thấp.** Thư viện nối tiếp mặc định assert hai đường này, và trên bo mạch này, nếu cả hai ở trạng thái assert mặc định khi cổng đóng thì bo mạch sẽ bị reset — trình ghi sẽ bắt đầu từ một lần khởi động bạn không hề muốn kích hoạt. Trước khi mở, kéo thấp cả hai đường và giữ thấp.
- **Chờ cửa sổ đánh thức.** Ứng dụng vào ngủ sâu sau khoảng 60 giây rảnh và cổng USB biến mất theo. Công cụ nạp nên chờ cổng xuất hiện lại và hoàn tất ghi trong cửa sổ đánh thức (nhấn phím bất kỳ giúp bo mạch tỉnh thêm một chu kỳ rảnh), thay vì chống lại giấc ngủ sâu.

Các script phụ trợ dùng trong vòng này (dựng CSV, bọc công cụ nạp, ghi log khởi động) đều nằm ngoài kho mã; điều đọng lại được là trình tự — dựng trạng thái, nạp bộ nhớ, ghi log khởi động trong cửa sổ đánh thức — chứ không phải bản thân mã.
