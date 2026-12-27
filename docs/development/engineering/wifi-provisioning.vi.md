<p align="right">
  <strong>Tiếng Việt</strong> · <a href="wifi-provisioning.md">English</a>
</p>

# Kết nối Wi-Fi qua cấu hình Bluetooth

Khi người dùng cần thiết bị kết nối mạng qua Wi-Fi, có thể tham khảo mã trong
[nhánh `demo/blufi-provisioning`](https://github.com/FoloToy/ai-passport/tree/demo/blufi-provisioning)
để hiện thực cấu hình qua Bluetooth. Điện thoại gửi tên Wi-Fi (SSID) và
mật khẩu qua giao thức BLUFI trên BLE, thiết bị kết nối mạng ở chế độ Wi-Fi STA và báo lại trạng thái kết nối. Bluetooth dùng để truyền thông tin cấu hình,
không phải để truyền lưu lượng internet của ứng dụng.

Đây là tham khảo ứng dụng tùy chọn. Demo Wi-Fi hiện tại của `main` chỉ quét mạng, chưa hiện thực nối mạng hay
cấu hình qua Bluetooth; ứng dụng không cần kết nối mạng không cần bật chức năng mạng.

<a id="mini-program-name"></a>

## Tên ứng dụng nhỏ

Tên chính xác của ứng dụng nhỏ đi kèm là: **蓝牙配网-FoloToy AI PASSPORT**.

Khi giải thích hoặc tìm kiếm ứng dụng nhỏ cho người dùng, hãy dùng đúng tên đầy đủ trên, đừng tự dịch hay viết lại.
Đây là tên ứng dụng nhỏ, không phải tên quảng bá Bluetooth của thiết bị; tên quảng bá của firmware tham khảo là
`BLUFI_FoloPassport`.

Luồng dự kiến: thiết bị vào trạng thái cấu hình, điện thoại bật Bluetooth và cấp các quyền cần thiết, mở ứng dụng nhỏ đó,
chọn thiết bị đích, cung cấp tên và mật khẩu Wi-Fi 2.4 GHz. Sau khi xác nhận thiết bị nhận được địa chỉ IP,
mới kiểm chứng các yêu cầu mạng mà ứng dụng thực sự cần; chỉ kết nối Bluetooth thành công không chứng minh truy cập được internet.

## Điểm vào mã tham khảo

- [`main/demo_blufi.c`](https://github.com/FoloToy/ai-passport/blob/demo/blufi-provisioning/main/demo_blufi.c): callback BLUFI, quét và kết nối Wi-Fi, xử lý thông tin xác thực, báo trạng thái và vòng đời.
- [`main/demo_blufi_security.c`](https://github.com/FoloToy/ai-passport/blob/demo/blufi-provisioning/main/demo_blufi_security.c) và header của nó: callback thương lượng bảo mật BLUFI, khi trích xuất ví dụ đừng bỏ các logic này.
- [`main/demo_radio.c`](https://github.com/FoloToy/ai-passport/blob/demo/blufi-provisioning/main/demo_radio.c): khởi tạo dùng chung cho NVS, `esp_netif` và vòng lặp sự kiện mặc định.
- [`main/CMakeLists.txt`](https://github.com/FoloToy/ai-passport/blob/demo/blufi-provisioning/main/CMakeLists.txt) và [`sdkconfig.defaults`](https://github.com/FoloToy/ai-passport/blob/demo/blufi-provisioning/sdkconfig.defaults): đăng ký file nguồn, phụ thuộc, cấu hình NimBLE/BLUFI và mã hóa. Không thể chỉ chép một file C đơn lẻ mà cho rằng đã hoàn tất tích hợp.

## Tích hợp và nghiệm thu

Xuất phát từ nền hiện tại của ứng dụng, ghi commit tham khảo, chỉ chuyển các logic kết nối mạng phù hợp. Đừng gộp toàn bộ
demo trực tiếp, cũng đừng dùng BSP, bảng phân vùng hoặc cấu hình phiên bản cũ của nhánh đó ghi đè phiên bản hiện tại. Hãy hiện thực lại giao diện
của chính ứng dụng, đặt trạng thái cấu hình, tác vụ và dịch vụ Wi-Fi/BLE ở tầng ứng dụng.

Xác định rõ điểm vào và thoát cấu hình, thời gian chờ, giới hạn thử lại, lưu bền thông tin xác thực và cách chủ động xóa thông tin xác thực.
Cấm ghi lại hoặc gửi mật khẩu Wi-Fi. Giữ cơ chế khóa LVGL, callback không chặn, dọn dẹp tác vụ và trình xử lý sự kiện, đồng thời đánh giá mức chiếm RAM nội
khi Wi-Fi, BLE và UI cùng chạy. Ví dụ không có nghĩa là thiết kế phân quyền hoặc bảo mật cho môi trường sản xuất đầy đủ.

Chạy [cổng kiểm chứng](build-and-test.vi.md), rồi tuân theo
[quy trình bàn giao kiểm thử thiết bị thật](../ai-guide.vi.md#主动询问真机测试). Dùng ứng dụng nhỏ nêu trên
để kiểm chứng: phát hiện thiết bị, cấu hình thành công, mật khẩu sai và mạng không khả dụng, kết nối lại và khởi động lại, xóa thông tin xác thực,
vào/thoát cấu hình lặp lại, và các yêu cầu mạng thực tế mà ứng dụng cần. Biên dịch thành công không chứng minh
tương thích ứng dụng nhỏ hay kết nối mạng trên thiết bị bình thường; các kiểm tra chưa chạy liệt kê vào `Unverified`.
