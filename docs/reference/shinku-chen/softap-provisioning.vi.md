<p align="right">
  <strong>Tiếng Việt</strong> · <a href="softap-provisioning.md">English</a>
</p>

# Cấu hình SoftAP, DHCP và Captive Portal trên AI Passport

Ghi lại sau công việc cấu hình mạng qua web bằng SoftAP trên firmware AI Passport (Captive Portal, DHCP và chuyển mạng APSTA trên ứng dụng media renderer). Mục này ghi lại cách dựng luồng cấu hình SoftAP + DHCP + HTTP, cách để điện thoại tự động bật trang xác thực, và cách tránh tràn bộ đệm form. Nó không gắn với một ứng dụng cụ thể. Dù AI Passport cuối cùng chạy âm nhạc, giọng nói, cảm biến, MQTT hay ứng dụng khác, các trường như mật khẩu Wi-Fi, địa chỉ máy chủ, tên thiết bị, mã liên kết đều có thể dùng chung một luồng cấu hình.

## Giới hạn phần cứng của AI Passport

| Hạng mục | Cấu hình thực tế của AI Passport | Ảnh hưởng đến cấu hình |
| --- | --- | --- |
| MCU | ESP32-C3, 8 MB Flash, không có PSRAM | SoftAP, STA, HTTP, DNS, LVGL và các stack tác vụ đều chiếm RAM nội |
| Không dây | Chỉ Wi-Fi 2.4 GHz 802.11 b/g/n | Trang cấu hình phải nhắc rõ người dùng chọn mạng 2.4 GHz |
| Màn hình | 240×320 ST7789P3 | Có thể hiển thị tên điểm phát sóng, `192.168.4.1`, trạng thái kết nối và lý do thất bại, làm phương án dự phòng khi điện thoại không bật popup |
| Phím chức năng | UP, DOWN, OK dùng chung thang điện trở ADC trên GPIO0 | Có thể nhấn giữ OK để xóa cấu hình lỗi, nhưng trong callback không được trực tiếp thực hiện tác vụ mạng hoặc ghi NVS nặng |
| NVS/mạng | Wi-Fi dùng `esp_netif` của ESP-IDF và event loop mặc định | Hạ tầng mạng chỉ khởi tạo một lần; khi vào lại trang cấu hình chỉ dựng lại dịch vụ và tác vụ của chính nó |
| Giao diện log | USB Serial/JTAG, GPIO18/19 | Lỗi cấu hình nên xem log USB gốc trước, đừng chiếm ánh xạ UART0 TX mặc định trên GPIO21 |

AI Passport không có PSRAM, vì vậy không nên nhúng hình ảnh lớn, web font hay script phức tạp vào trang cấu hình. HTML càng đơn giản thì khi tác vụ HTTP, dịch vụ DNS và giao diện màn hình chạy đồng thời càng ổn định. Định nghĩa phần cứng lấy [`bsp_pins.h`](../../../components/bsp/include/bsp_pins.h) và [`sdkconfig.defaults`](../../../sdkconfig.defaults) làm chuẩn.

## 1. Trước tiên phân biệt bốn việc

Cấu hình mạng thường bị gọi chung là "bật điểm phát sóng rồi bật trang web", nhưng thực ra gồm bốn khâu độc lập:

1. **SoftAP**: ESP32 tạo một điểm phát sóng Wi-Fi để điện thoại kết nối được.
2. **DHCP**: điện thoại nhận IP, gateway và DNS từ ESP32.
3. **Trang cấu hình HTTP**: ESP32 cung cấp form tại `192.168.4.1:80`.
4. **Captive Portal**: hệ thống phát hiện mạng này cần xác thực và tự động mở trình duyệt nhỏ.

Chỉ hoàn thành ba khâu đầu thì người dùng vẫn có thể tự mở `http://192.168.4.1`, nhưng điện thoại có thể không tự bật popup. Tự bật popup thường cần:

- DNS phân giải mọi tên miền về IP của SoftAP;
- HTTP trả về trang hoặc chuyển hướng cho đường dẫn dò tìm;
- tùy chọn DHCP Option 114 báo trực tiếp cho client địa chỉ trang xác thực.

Phiên bản tối thiểu dùng được chỉ cần SoftAP, DHCP mặc định và form HTTP, người dùng tự mở `http://192.168.4.1`. Phiên bản đầy đủ bổ sung chuyển hướng DNS, đường dẫn dò tìm của hệ thống và DHCP Option 114 để tăng xác suất tự bật popup. Dù có tự bật popup hay không, đều nên giữ địa chỉ thủ công làm phương án dự phòng.

## 2. Luồng tổng thể khuyến nghị

```text
Khởi động tác vụ cấu hình
  ↓
Khởi tạo NVS, esp_netif, event loop mặc định
  ↓
Tạo netif AP và netif STA
  ↓
Wi-Fi dùng chế độ APSTA
  ↓
Khởi động SoftAP (mặc định 192.168.4.1)
  ├─ DHCP cấp địa chỉ cho điện thoại
  ├─ DNS trỏ tên miền về 192.168.4.1
  └─ HTTP cung cấp trang cấu hình và chuyển hướng dò tìm
  ↓
Người dùng gửi cấu hình Wi-Fi và nghiệp vụ
  ↓
Callback HTTP chỉ kiểm tra, sao chép và thông báo cho tác vụ nền
  ↓
Tác vụ nền kết nối Wi-Fi đích, chờ STA_GOT_IP
  ↓
Xác thực dịch vụ đích hoặc giao diện nghiệp vụ
  ↓
Sau khi xác thực thành công ghi cấu hình đầy đủ và vào ứng dụng chính
```

Kết nối mạng, xác thực nghiệp vụ và kiểm tra đều không được đặt trong callback HTTP hay callback phím, nếu không sẽ làm tắc dịch vụ HTTP và LVGL.

## 3. Cách viết SoftAP và DHCP

### 3.1 Dùng netif AP mặc định là đã có sẵn DHCP Server

Cấu hình AP mặc định của ESP-IDF 5.5 mang cờ `ESP_NETIF_DHCP_SERVER`. Câu lệnh dưới đây tạo giao diện mạng SoftAP mặc định và dùng địa chỉ mặc định `192.168.4.1`:

```c
esp_netif_t *ap_netif = esp_netif_create_default_wifi_ap();
esp_netif_t *sta_netif = esp_netif_create_default_wifi_sta();
```

Sau đó khởi tạo và khởi động Wi-Fi:

```c
wifi_init_config_t cfg = WIFI_INIT_CONFIG_DEFAULT();
ESP_ERROR_CHECK(esp_wifi_init(&cfg));

wifi_config_t ap = {0};
strlcpy((char *)ap.ap.ssid, "AI-Passport-1234", sizeof(ap.ap.ssid));
ap.ap.ssid_len = strlen((char *)ap.ap.ssid);
ap.ap.channel = 1;
ap.ap.max_connection = 2;
ap.ap.authmode = WIFI_AUTH_OPEN;

ESP_ERROR_CHECK(esp_wifi_set_storage(WIFI_STORAGE_RAM));
ESP_ERROR_CHECK(esp_wifi_set_mode(WIFI_MODE_APSTA));
ESP_ERROR_CHECK(esp_wifi_set_config(WIFI_IF_AP, &ap));
ESP_ERROR_CHECK(esp_wifi_start());
```

Nếu không cần tùy chỉnh pool địa chỉ thì không cần tự khởi động thêm một DHCP Server nữa. Khi AI Passport vào lại trang cấu hình mà tạo lại netif AP mặc định hoặc khởi động lại DHCP, kết quả thường gặp là rò rỉ handle, xung đột trạng thái hoặc crash khi vào lại.

### 3.2 Khi cần đổi địa chỉ AP, dừng DHCP trước rồi mới đổi

```c
esp_netif_ip_info_t ip = {0};
IP4_ADDR(&ip.ip,      192, 168, 4, 1);
IP4_ADDR(&ip.gw,      192, 168, 4, 1);
IP4_ADDR(&ip.netmask, 255, 255, 255, 0);

ESP_ERROR_CHECK(esp_netif_dhcps_stop(ap_netif));
ESP_ERROR_CHECK(esp_netif_set_ip_info(ap_netif, &ip));
ESP_ERROR_CHECK(esp_netif_dhcps_start(ap_netif));
```

IP, gateway, đích chuyển hướng DNS, địa chỉ chuyển hướng HTTP và DHCP Option 114 phải dùng cùng một địa chỉ AP. Đổi một chỗ mà bỏ sót chỗ khác sẽ xuất hiện tình trạng "điện thoại nhận được địa chỉ nhưng không mở được trang" hoặc "popup mở ra rồi lặp chuyển hướng".

### 3.3 Cách xác nhận DHCP hoạt động bình thường

Cổng serial tối thiểu ghi lại:

- SoftAP khởi động thành công và IP thực tế.
- `WIFI_EVENT_AP_STACONNECTED`: điện thoại đã kết nối điểm phát sóng.
- Log cấp phát DHCP: điện thoại nhận được địa chỉ giống `192.168.4.2`.
- Đường dẫn gốc HTTP có nhận được yêu cầu hay không.

Nếu điện thoại hiển thị "đang lấy IP" rồi ngắt kết nối, hãy kiểm tra DHCP và netif AP trước, đừng nghi ngờ trang HTML trước. Ở giai đoạn này trang còn chưa có cơ hội tham gia.

## 4. Cách viết kết nối STA và DHCP Client

Netif STA mặc định có sẵn DHCP Client. Sau khi đặt Wi-Fi nhà, gọi `esp_wifi_connect()`, lấy `IP_EVENT_STA_GOT_IP` làm tiêu chuẩn thực sự kết nối mạng thành công:

```c
static volatile bool sta_got_ip;

static void ip_event_handler(void *arg,
                             esp_event_base_t base,
                             int32_t id,
                             void *data)
{
    if (id == IP_EVENT_STA_GOT_IP) {
        sta_got_ip = true;
    }
}
```

Đừng coi `WIFI_EVENT_STA_CONNECTED` là hoàn tất. Nó chỉ cho biết đã liên kết với router, chưa chứng minh đã nhận được IP, gateway và DNS.

Chờ phải có timeout, ví dụ 20 giây; khi timeout hiển thị lý do rõ ràng và cho phép người dùng gửi lại. Đừng kết nối lại trong vòng lặp vô hạn làm trang cấu hình và tác vụ chính đều mất phản hồi.

### Một lỗi địa chỉ mạng rất dễ mắc

Khi thử nghiệm trên điểm phát sóng của thiết bị, máy tính hoặc điện thoại cung cấp dịch vụ cục bộ có thể là `192.168.4.2`, còn thiết bị là `192.168.4.1`. Nhưng sau khi thiết bị chuyển sang Wi-Fi nhà, `192.168.4.2` thường không còn là máy chủ ban đầu nữa.

Nếu thiết bị sau này cần truy cập dịch vụ LAN, địa chỉ cấu hình phải dùng địa chỉ của máy chủ trong LAN nhà, ví dụ:

```text
http://192.168.5.18:18080
```

Firmware nên từ chối trong cấu hình chính thức địa chỉ dịch vụ trỏ vào đoạn mạng SoftAP tạm thời của chính nó, và nhắc người dùng điền địa chỉ LAN hoặc tên miền vẫn truy cập được sau khi chuyển mạng. Kiểm tra này tránh được vấn đề "dùng được ở giai đoạn trang cấu hình, nhưng chuyển mạng xong thì mãi mãi kết nối thất bại".

## 5. Cách tự động bật trang xác thực

Ví dụ captive portal chính thức của Espressif dùng hai phương pháp có thể bật đồng thời: dẫn lưu DNS/HTTP và DHCP Option 114. Tham khảo: [Ví dụ Captive Portal của ESP-IDF](https://github.com/espressif/esp-idf/tree/master/examples/protocols/http_server/captive_portal) và [Tài liệu HTTP Server của ESP-IDF](https://docs.espressif.com/projects/esp-idf/en/v5.5/esp32c3/api-reference/protocols/esp_http_server.html).

### 5.1 DNS: mọi tên miền đều trả về IP của SoftAP

Khởi động một dịch vụ DNS trên cổng UDP 53, mọi truy vấn A đều trả về địa chỉ AP:

```c
dns_server_config_t dns =
    DNS_SERVER_CONFIG_SINGLE("*", "WIFI_AP_DEF");
dns_server_handle_t dns_handle = start_dns_server(&dns);
if (dns_handle == NULL) {
    ESP_LOGE(TAG, "DNS server start failed");
    return ESP_FAIL;
}
```

`dns_server` không phải là một API hệ thống có thể mặc định là tồn tại. Khi port nên tham khảo trực tiếp và mang vào thành phần DNS server cùng cấu hình CMake từ ví dụ captive portal chính thức của ESP-IDF.

Dịch vụ DNS phải dừng khi thoát cấu hình, nếu không khi vào lại trang cấu hình có thể xảy ra cổng 53 bị chiếm, rò rỉ tác vụ hoặc handle netif cũ vẫn bị truy cập.

### 5.2 HTTP: bắt đường dẫn dò tìm của hệ thống và đường dẫn không xác định

Các dò tìm thường gặp gồm:

- Android: `/generate_204`
- Apple: `/hotspot-detect.html`
- Windows: `/connecttest.txt`, `/ncsi.txt`

Đừng chỉ đăng ký `/` và `/save`. Có thể đăng ký handler cho đường dẫn dò tìm, và trả về chuyển hướng cho các HTTP 404 khác:

```c
static esp_err_t redirect_to_portal(httpd_req_t *req)
{
    httpd_resp_set_status(req, "303 See Other");
    httpd_resp_set_hdr(req, "Location", "http://192.168.4.1/");
    // Các client như iOS cần nội dung phản hồi; chuyển hướng rỗng có thể không bật trang xác thực.
    return httpd_resp_send(req,
                           "Redirect to the captive portal",
                           HTTPD_RESP_USE_STRLEN);
}

static esp_err_t not_found_handler(httpd_req_t *req, httpd_err_code_t err)
{
    return redirect_to_portal(req);
}
```

Hành vi dò tìm xác thực thay đổi theo phiên bản hệ thống, đừng chỉ nhắm vào một Host cố định. Chiến lược ổn định nhất là: trong thời gian cấu hình, ngoài tài nguyên tĩnh, trang gốc và giao diện lưu, mọi yêu cầu HTTP thông thường khác đều dẫn chung về trang gốc.

HTTPS không thể chuyển hướng trong suốt theo cách này vì tên miền chứng chỉ không khớp. Đừng chặn cổng 443 trên ESP32 để giả mạo trang web đích; Captive Portal chỉ phụ trách dẫn hướng dò tìm HTTP thông thường và gợi ý DHCP.

### 5.3 DHCP Option 114: khai báo trực tiếp trang xác thực

ESP-IDF 5.5 có thể cung cấp URL trang xác thực trong DHCP Offer. Phải dừng DHCP Server trước khi sửa tùy chọn, đặt xong rồi mới khởi động lại:

```c
static char captive_uri[] = "http://192.168.4.1/";

ESP_ERROR_CHECK(esp_netif_dhcps_stop(ap_netif));
ESP_ERROR_CHECK(esp_netif_dhcps_option(
    ap_netif,
    ESP_NETIF_OP_SET,
    ESP_NETIF_CAPTIVEPORTAL_URI,
    captive_uri,
    strlen(captive_uri)));
ESP_ERROR_CHECK(esp_netif_dhcps_start(ap_netif));
```

Khả năng tương ứng cần được bật theo ví dụ chính thức của ESP-IDF là `CONFIG_ESP_ENABLE_DHCP_CAPTIVEPORTAL`. Bộ nhớ lưu trữ của URI phải luôn hợp lệ trong suốt vòng đời DHCP Server, vì vậy hãy dùng bộ đệm tĩnh hoặc bộ nhớ toàn cục tồn tại lâu dài, đừng truyền mảng tạm trên stack của hàm.

Option 114, dẫn lưu DNS và dò tìm HTTP có thể bật cùng nhau. Các điện thoại khác nhau hỗ trợ khác nhau, ba cái phối hợp sẽ đáng tin cậy hơn chỉ đặt cược vào một cơ chế.

## 6. Cách viết form cấu hình để tránh tràn bộ đệm

### 6.1 Đặt giới hạn cứng cho tổng độ dài yêu cầu trước

Trang cấu hình nhỏ có thể đặt giới hạn form là 1024 byte trước, rồi điều chỉnh theo các trường thực tế đo được:

```c
#define PROV_FORM_MAX 1024

if (req->content_len <= 0 || req->content_len >= PROV_FORM_MAX) {
    httpd_resp_send_err(req, HTTPD_400_BAD_REQUEST, "form too large");
    return ESP_FAIL;
}
```

Biên giới cần chừa chỗ cho ký tự kết thúc `\0`, nên dùng `>= PROV_FORM_MAX` để từ chối.

### 6.2 `httpd_req_recv()` không đảm bảo nhận xong trong một lần

Phải đọc trong vòng lặp:

```c
char body[PROV_FORM_MAX] = {0};
int received = 0;

while (received < req->content_len) {
    int n = httpd_req_recv(req,
                           body + received,
                           req->content_len - received);
    if (n == HTTPD_SOCK_ERR_TIMEOUT) {
        continue;  // Chỉ cho phép thử lại số lần hữu hạn và ghi lại timeout
    }
    if (n <= 0) {
        httpd_resp_send_err(req, HTTPD_500_INTERNAL_SERVER_ERROR,
                            "request read failed");
        return ESP_FAIL;
    }
    received += n;
}
body[received] = '\0';
```

Đừng dùng `recv(req, body, sizeof(body))` rồi phân tích trực tiếp, cũng đừng tin rằng trình duyệt nhất định gửi trọn form trong một lần.

### 6.3 Cả ba tầng độ dài đều phải giới hạn

`maxlength` của HTML chỉ cải thiện trải nghiệm người dùng, không thể làm ranh giới an toàn. Phải đồng thời giới hạn:

| Trường | Giới hạn giao thức | Gợi ý bộ đệm C |
| --- | --- | --- |
| SSID | tối đa 32 byte | `char ssid[33]` |
| Mật khẩu Wi-Fi | tối đa 64 byte | `char password[65]` |
| Địa chỉ dịch vụ | ví dụ tối đa 127 byte | `char service_url[128]` |
| Mã liên kết hoặc token | ví dụ tối đa 95 byte | `char pairing_token[96]` |

Còn cần chú ý mã hóa URL: một byte có thể được viết thành `%XX`, độ dài mã hóa của HTTP body sẽ dài hơn sau khi giải mã. Hàm giải mã phải biết dung lượng đích và trả về thất bại khi đầu ra không vừa, không được âm thầm cắt bớt rồi tiếp tục đăng ký.

Giao diện khuyến nghị:

```c
bool url_decode_checked(char *dst,
                        size_t dst_len,
                        const char *src,
                        size_t src_len);
```

Sau khi phân tích xong kiểm tra lại: trường bắt buộc có tồn tại không, giao thức địa chỉ dịch vụ có hợp lệ không, địa chỉ có bị điền nhầm thành đoạn mạng SoftAP tạm thời không, chuỗi có kết thúc đầy đủ không.

### 6.4 Đừng đặt cấu trúc lớn trên stack tác vụ nhỏ

Nếu body 1024 byte, cấu trúc form, biến tạm phân tích HTTP và bộ đệm định dạng log đều đặt trên stack tác vụ xử lý thì rất dễ tạo đỉnh. Có thể:

- Giữ trang web ngắn gọn, không nhúng hình ảnh hoặc font lớn.
- Body lớn dùng cấp phát heap có giới hạn và kiểm tra thất bại; xử lý xong giải phóng ngay.
- Giảm số socket mở đồng thời; cấu hình thường chỉ cần một hai kết nối.
- Callback HTTP kiểm tra và sao chép xong lập tức trả về, kết nối tốn thời gian giao cho worker task.

"Tăng stack HTTP Server" chỉ giải quyết thiếu stack, không giải quyết thiếu bộ nhớ heap, socket, DMA hay LVGL. Trước tiên xác nhận tràn xảy ra ở loại bộ nhớ nào.

## 7. Thời điểm đúng để lưu và đăng ký cấu hình

Khuyến nghị phân biệt "cấu hình chờ xác thực" và "cấu hình chính thức":

1. Sau khi người dùng gửi, lưu vào cấu trúc tạm trước.
2. STA kết nối thành công và nhận được IP.
3. Truy cập kiểm tra sức khỏe, liên kết thiết bị hoặc giao diện xác thực nghiệp vụ khác.
4. Sau khi xác thực thành công đặt `configured = true`, ghi NVS một lần.
5. Lần khởi động sau chỉ vào ứng dụng chính khi tất cả trường bắt buộc và trạng thái `configured` đều hợp lệ.

Nếu để phục hồi sau mất điện mà ghi NVS sớm, logic khởi động cũng phải từ chối cấu hình dở dang có `configured = false`. Đừng vì NVS có SSID mà phán đoán nhầm cấu hình đã xong.

Nếu nghiệp vụ cần danh tính thiết bị, nên sinh ngẫu nhiên ở lần khởi động đầu tiên của mỗi thiết bị, trong firmware công khai đừng nhúng sẵn khóa dùng chung cho mọi thiết bị. Mã liên kết một lần chỉ dùng cho liên kết lần đầu, không nên dùng lâu dài làm khóa xác thực thiết bị.

## 8. Các bẫy thường gặp khi AI Passport dùng chế độ APSTA

- AP và STA dùng chung một bộ thu phát Wi-Fi. Sau khi STA kết nối router, kênh SoftAP có thể thay đổi theo kênh STA, điện thoại bị ngắt tạm thời không nhất thiết là DHCP hỏng.
- Điện thoại thường tự chuyển về mạng di động hoặc Wi-Fi khác vì "điểm phát sóng không có internet". Trang cấu hình phải nhắc rõ người dùng giữ kết nối.
- Tường lửa máy tính có thể chặn cổng dịch vụ cục bộ. Thiết bị nhận được IP STA không có nghĩa là truy cập được dịch vụ đích.
- Dịch vụ máy tính chỉ lắng nghe `127.0.0.1` thì thiết bị không truy cập được, phải lắng nghe giao diện LAN.
- AI Passport chỉ hỗ trợ Wi-Fi 2.4 GHz; mạng hai băng cùng tên, mạng xác thực doanh nghiệp và SSID ẩn cần xác thực riêng.
- BLE, Wi-Fi, LVGL và âm thanh của AI Passport đều tiêu tốn RAM nội; nếu giai đoạn cấu hình không cần BLE và âm thanh thì nên dừng hoặc hoãn khởi tạo.
- Trong sự kiện ngắt Wi-Fi chỉ cập nhật trạng thái và lên lịch thử lại, đừng trực tiếp hủy netif hoặc thao tác chặn trong callback sự kiện.
- Khi thoát trang cấu hình, theo thứ tự ngược lại dừng DNS, HTTP, Wi-Fi, hủy đăng ký handler sự kiện, rồi hủy netif AP/STA; mỗi handle chỉ giải phóng một lần.

## 9. Bảng định vị sự cố thường gặp

| Hiện tượng | Nguyên nhân khả năng cao hơn | Trọng tâm kiểm tra |
| --- | --- | --- |
| Điện thoại không kết nối được điểm phát sóng | AP chưa khởi động, tham số xác thực sai, thiếu bộ nhớ | Giá trị trả về khởi động Wi-Fi, sự kiện AP, heap còn lại |
| Mãi "đang lấy IP" | Trạng thái DHCP Server/netif bất thường | Có dùng netif AP mặc định không, có stop/start lặp lại không |
| Đã nhận `192.168.4.x` nhưng không mở được trang | HTTP chưa khởi động, sai cổng, địa chỉ không khớp | Truy cập `http://192.168.4.1`, log HTTP |
| Mở thủ công được nhưng không tự bật popup | Không có dẫn lưu DNS, route dò tìm hoặc Option 114 | UDP 53, chuyển hướng 404, DHCP Offer |
| Một số điện thoại bật, một số không | Chiến lược dò tìm hệ thống khác nhau hoặc cache | DNS, Option 114, URL dò tìm từng hệ thống |
| Gửi xong lập tức 400 | Body vượt giới hạn, thiếu trường, giải mã URL thất bại | `content_len`, độ dài mã hóa trường, log |
| Khởi động lại khi gửi | Stack tác vụ yêu cầu hoặc đỉnh heap quá cao | Vị trí đặt body, stack HTTP, socket đồng thời |
| Cấu hình thành công nhưng ứng dụng chính không kết nối được dịch vụ | Địa chỉ dịch vụ bị viết thành `192.168.4.2` dưới điểm phát sóng tạm | Đổi thành IP LAN hoặc tên miền truy cập được sau khi chuyển mạng |
| STA đã kết nối nhưng yêu cầu thất bại | Chưa nhận IP/DNS, tường lửa chặn | Chờ `IP_EVENT_STA_GOT_IP`, khả năng truy cập cổng |
| Vào trang cấu hình lần thứ hai bị crash | DNS/HTTP/task/netif chưa giải phóng đầy đủ | Thứ tự thoát, gán rỗng handle, đăng ký sự kiện lặp |

## 10. Ma trận kiểm thử trên thiết bị thật đề xuất

Tối thiểu bao gồm:

1. Android, iPhone, Windows mỗi loại kết nối một lần, ghi lại có tự bật popup hay không.
2. Tự truy cập `192.168.4.1`, đảm bảo khi tự bật popup thất bại vẫn có lối vào dự phòng.
3. Mật khẩu đúng, mật khẩu sai, mật khẩu rỗng, SSID 32 byte, mật khẩu 64 byte.
4. Form quá dài, thiếu trường, mã `%` không hợp lệ và gửi nhanh nhiều lần.
5. Dịch vụ không truy cập được, mã liên kết sai, tường lửa chặn và dịch vụ khởi động lại.
6. Mất điện khi đang cấu hình, xác nhận không coi cấu hình dở dang là cấu hình thành công.
7. Vào và thoát trang cấu hình liên tiếp 20 lần, kiểm tra số tác vụ, socket, netif và heap còn lại không giảm liên tục.
8. Sau khi APSTA chuyển kênh, trang cấu hình và luồng đăng ký có còn hoàn thành được không.

## 11. Kết luận có thể tái sử dụng trực tiếp

- AI Passport là thiết bị ESP32-C3 không có PSRAM, trang cấu hình phải giữ nhẹ và tính chung SoftAP, DNS, HTTP, LVGL và stack tác vụ.
- Dùng màn hình 240×320 hiển thị liên tục tên điểm phát sóng và `192.168.4.1`, đừng đặt cược toàn bộ lối vào vào popup tự động của điện thoại.
- UP, DOWN, OK là phím thang điện trở ADC trên GPIO0; tác vụ như xóa cấu hình có thể kích hoạt bằng nhấn giữ, nhưng công việc tốn thời gian phải giao cho tác vụ nền.
- Netif SoftAP mặc định đã có DHCP Server; khi không có nhu cầu địa chỉ đặc biệt thì đừng dựng thêm một bộ nữa.
- Kết nối router phải chờ `IP_EVENT_STA_GOT_IP`, không thể chỉ chờ Wi-Fi connected.
- DHCP phụ trách chia địa chỉ, không phụ trách tự bật popup; tự bật popup cần dẫn lưu DNS/HTTP, tốt nhất thêm Option 114.
- Tự bật popup không phải lúc nào cũng đáng tin cậy, luôn giữ lối vào thủ công `http://192.168.4.1` trên màn hình thiết bị.
- Form phải đồng thời giới hạn HTTP body, trường mã hóa và bộ đệm đích sau giải mã, tràn phải báo lỗi rõ ràng.
- Callback HTTP chỉ làm thao tác ngắn, kết nối mạng và xác thực nghiệp vụ đặt ở tác vụ nền.
- Địa chỉ dịch vụ LAN phải vẫn truy cập được sau khi thiết bị chuyển sang Wi-Fi đích, không thể dùng lại địa chỉ client dưới điểm phát sóng tạm thời.
- Mọi dịch vụ mạng đều phải có quy trình khởi động và dừng đối xứng, mới vào lại cấu hình an toàn được.

## Phân luồng

Đây là kinh nghiệm phần cứng và thiết kế phổ dụng, upstream cũng hưởng lợi, vì vậy được gửi lại upstream `FoloToy/ai-passport` dưới dạng PR tài liệu.
