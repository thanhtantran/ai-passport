<p align="right">
  <strong>Tiếng Việt</strong> · <a href="README.md">English</a>
</p>

# Tham chiếu (Reference)

Thư mục này lưu tài liệu tham chiếu **không mang tính bắt buộc** trong phát triển AI Passport: kinh nghiệm phát triển tái sử dụng được và hồ sơ ứng dụng đã lưu trữ. Khi phát triển thứ mới hãy tham khảo chúng, đừng coi là quy tắc bắt buộc. Tài liệu tham chiếu tổ chức theo tên người dùng GitHub của người đóng góp: dưới mỗi thư mục `docs/reference/<username>/` tương đối so với thư mục gốc kho mã, mục kinh nghiệm để dạng file phẳng, hồ sơ ứng dụng để dạng thư mục con.

Bản thân quy tắc kỹ thuật nằm ở [`../development/`](../development/README.vi.md); quy chuẩn cộng tác nằm ở [`../contribution/`](../contribution/README.vi.md).

## Người đóng góp

### Shinku-Chen

**Mục kinh nghiệm:**

- [Cân nhắc phương thức nén âm thanh trên ESP32-C3](shinku-chen/audio-compression-trade-offs.vi.md) — chọn codec cho ứng dụng phát giọng nói trên Flash hạn chế (IMA-ADPCM vs Opus vs MP3), kèm dung lượng đo thực tế và chi phí bộ giải mã.
- [Khép lại sau phát hành: sự kết nối của quy trình phát hành AI Passport](shinku-chen/post-release-follow-up.vi.md) — xác nhận đích phát hành, gồm phân vùng dữ liệu khi phát hành, và cổng đồng ý của các nhánh khép lại sau phát hành.
- [Làm mới màn hình và ngủ sâu trên ESP32-C3 (không PSRAM)](shinku-chen/display-refresh-and-deep-sleep.vi.md) — làm mới trực tiếp một hình chữ nhật ảnh, đánh thức ngủ sâu bằng RTC GPIO, và dấu hiệu crash khi dùng sai loại đối tượng LVGL.
- [Tắt ngoại vi trên bo mạch trước khi ngủ sâu](shinku-chen/deep-sleep-peripheral-power-off.vi.md) — xác minh thanh ghi khi tắt, thứ tự bus dùng chung, trạng thái GPIO đầu cuối, LCD deep-sleep hold, bẫy trạng thái mở của `esp_codec_dev_close()` và tải phần cứng còn lại.
- [Tiết kiệm năng lượng khi rảnh với liên kết BLE thường trực](shinku-chen/ble-active-idle-power.vi.md) — khi liên kết đang dùng chỉ giảm xung không bật light sleep hệ thống, chỉ tính lưu lượng thật là hoạt động, treo codec khi rảnh và đánh thức khi có hoạt động, cùng đối chiếu bằng bộ đếm khung do chính thiết bị báo.
- [Xoay ngang và đánh thức ngủ sâu bằng nút](shinku-chen/landscape-rotation-and-deep-sleep-key-wake.vi.md) — xoay bảng dọc thành ngang 320 × 240 bằng LVGL, vì sao mặt nạ góc bo phải theo độ phân giải logic, và chân bị ADC chiếm làm đánh thức ngủ sâu mức thấp thành công ngay lúc đi ngủ thế nào.
- [Phân tầng tiết kiệm năng lượng khi rảnh và guard đánh thức](shinku-chen/idle-power-stages-and-wake-guards.vi.md) — vì sao phím vẫn giữ trong lúc khởi động ngủ sâu bị coi là nhấn giữ, và cách guard theo thời điểm nhả sửa được; vì sao light sleep tự động kéo dài bộ đếm ngược dựa trên bộ định hẹn giờ `skip_unhandled_events`; và chi phí thật của việc tắt vô tuyến khi giao thức thử lại liên tục.
- [Ngân sách thời gian thực của AI chơi cờ trên thiết bị](shinku-chen/on-device-game-ai-wall-clock-budget.vi.md) — vì sao giới hạn số node bị lệch trên bo mạch này (khoảng 15.000 node/giây), lặp sâu dần theo ngân sách thời gian, nhường CPU tránh làm chết đói tác vụ rảnh, và biểu đạt độ khó bằng tỷ lệ sai.
- [Bộ đệm tĩnh tính theo màn hình, và kiểm chứng sản phẩm đã phát hành](shinku-chen/release-artifact-verification.vi.md) — một lỗi bộ đệm 51 KB khiến heap rảnh chỉ còn 8 KB, đọc log khởi động của ảnh hợp nhất đã phát hành, và thay thế phiên bản vừa phát hành thay vì phát hành thêm bản sau.
- [Hai máy AI Passport liên kết BLE không PSRAM](shinku-chen/two-device-ble-link.vi.md) — dùng so sánh địa chỉ làm phát hiện ngang hàng, bỏ chọn vai trò khỏi giao diện; chi phí heap đo thực tế của liên kết trên nền không PSRAM và xung đột với bộ đệm chụp màn hình tĩnh; hai bẫy NimBLE GATT chỉ lộ trên thiết bị thật (thiếu `access_cb`, `EDONE` sau khi đăng ký thành công); NVS và hiệu chuẩn vô tuyến; tầng tin cậy dạng dừng-và-chờ cho trận đấu theo lượt.
- [Tên gói tài nguyên là khế ước giữa bộ đóng gói và firmware](shinku-chen/asset-pack-name-contract.vi.md) — tên không tìm được là màn hình đen im lặng, vì sao gói giữ chỗ che giấu sự không nhất quán, kiểm thử máy chủ so sánh khai báo của bộ đóng gói với chuỗi truy vấn trong firmware, và ngân sách phân vùng.
- [Ghi ảnh hợp nhất làm gì với dữ liệu đã lưu](shinku-chen/merged-image-flashing-and-stored-data.vi.md) — ảnh hợp nhất là `0xFF` trong vùng NVS nhưng không thể xóa nó một cách đáng tin cậy; và cách chủ động giữ hoặc xóa dữ liệu.
- [Tập con phông bitmap tiếng Trung của LVGL 9](shinku-chen/lvgl-cjk-font-subsets.vi.md) — tùy biến tập ký tự tiếng Trung cho màn hình cố định: ngữ nghĩa tra cứu cmap của LVGL, đóng gói PLAIN 4bpp, vì sao `lv_font_conv` ghi bitmap lỗi dưới Node.js hiện tại, glyph trống như U+3000, và tự kiểm chứng từng pixel file C được sinh.
- [Đóng gói tiểu thuyết hình ảnh thành một khối dữ liệu ánh xạ bộ nhớ](shinku-chen/packed-visual-novel-data.vi.md) — khối dữ liệu little-endian đọc trực tiếp từ Flash, bóc lệnh engine kịch bản lúc đóng gói, cắt trước nền và sprite 1bpp mask, cùng thông tin nguồn có thể truy vết.
- [Kiểm chứng đồ thị cốt truyện của tiểu thuyết hình ảnh được chuyển giao](shinku-chen/visual-novel-story-graph-verification.vi.md) — chứng minh mọi chương mọi màn đều đến được, liệt kê tổ hợp lựa chọn chứng minh mọi kết cục đến được, và các quy tắc tương tác chồng lên đồ thị (tua nhanh dừng ở lựa chọn; bỏ qua chương dừng ở lựa chọn chưa gặp).
- [Tương tác trình đọc ba phím trên AI Passport](shinku-chen/three-key-reader-interaction.vi.md) — trình điều khiển phím gộp nhấn nhanh liên tiếp thành nhấp đôi, lặp khi giữ cần ngưỡng nhấn giữ cộng sự kiện nhả, danh sách phải kẹp ở hai đầu thay vì cuộn vòng.
- [Bẫy định dạng phông LVGL và cổng kiểm tra ký tự thiếu](shinku-chen/lvgl-font-format-and-glyph-coverage.vi.md) — crash `FORMAT0_FULL` trên LVGL 9.6, chuyển sang TINY và SPARSE_TINY cho tập con CJK tùy ý, đọc lại từng pixel phông sinh ra, và kiểm tra tĩnh độ phủ chuỗi của ứng dụng.
- [Hợp thành toàn màn hình không PSRAM](shinku-chen/lossless-sprite-compositing-without-psram.vi.md) — nền JPEG giải mã thẳng vào canvas, sprite và lớp phủ dùng RGB565 cộng mask alpha 4bpp và cắt theo hộp bao; kèm cấu thành gói tài nguyên đo thực tế và chi phí hợp thành.
- [Ngữ nghĩa đầu vào ba phím: chỉ nhấp và nhấn giữ mới tính là ý định người dùng](shinku-chen/three-key-input-event-semantics.vi.md) — vì sao công tắc nhấn giữ bị chính sự kiện nhả của nó tắt, hằng số thời gian phím, kỷ luật callback trong tác vụ bộ định hẹn giờ dùng chung, và phân biệt "hoạt động" với "chờ" trong đếm giờ rảnh.
- [Tự động chuyển tiếp không cần thao tác: bắt đầu tính giờ từ lúc hết chữ](shinku-chen/hands-off-auto-advance-modes.vi.md) — dừng cố định 700ms sau khi hết hiệu ứng máy đánh chữ, không gián đoạn qua chuyển chương, dừng tại điểm quyết định, và tính chế độ này là hoạt động để bảo đảm màn hình luôn sáng.
- [Chụp màn hình thật từ đường làm mới LVGL](shinku-chen/lvgl-flush-path-frame-capture.vi.md) — tái sử dụng canvas vùng ảnh làm bộ đệm khung, vì sao `lv_snapshot` xóa giao diện kiểu canvas, vì sao truyền cả đoạn phải giữ khóa LVGL, yêu cầu ngăn xếp của tác vụ gỡ lỗi cho một lần vẽ lại toàn màn hình, và móc ở đâu để lấy đúng thứ tự byte gốc của LVGL.
- [Trôi trường gói tài nguyên: hãy để nó thất bại thật vang](shinku-chen/asset-pack-field-drift.vi.md) — trường gán sprite mà bộ đóng gói ghi nhưng bộ phân tích không bao giờ đọc; vì sao ngưỡng đếm vẫn qua; và ba thói quen bắt được nó (khẳng định phân bố, dump cả hai phía cùng một bản ghi, và cho phía sản xuất cũng khẳng định bất biến).
- [Quy tắc "sprite đi theo người nói" tốn bao nhiêu](shinku-chen/speaker-driven-sprite-cost.vi.md) — trong 11.777 bước hội thoại có 3.444 bước vẽ sprite, toàn kịch bản hợp thành lại toàn màn hình 5.837 lần, vì sao bộ đệm nền sạch 84 KB không lọt vào bộ nhớ không PSRAM, và các núm đáng thử lần lượt.
- [Bể bộ nhớ LVGL cấp theo màn hình tệ nhất, và dùng cổng kiểm tra chứng minh độ phủ glyph CJK](shinku-chen/lvgl-pool-and-glyph-coverage.vi.md) — bể cấp theo màn hình tệ nhất chứ không phải trung bình (24 KB làm giao diện nhòe, 56 KB dùng được), tên khóa bể LVGL 9 đã đổi, và vì sao tập con CJK sinh từ dữ liệu cần một cổng đồng thời quét mã nguồn.
- [Hiện thực `FAP_SCREENSHOT_V1` trên bo mạch không có bộ đệm khung dư](shinku-chen/fap-screenshot-without-frame-buffer.vi.md) — giao thức cổng nối tiếp của publisher cộng đồng trên bo không PSRAM: tái sử dụng canvas vùng ảnh chụp hai đoạn, tiết kiệm 150 KB bộ đệm khung thêm; đường nhanh của trình điều khiển nén cả khung từ 56 giây xuống 1,7 giây; ghi ngắn mất khối 2048 byte, byte log lẫn vào payload, và driver USB-Serial-JTAG nên cài ở đâu.
- [Khoảng cách dòng tính theo độ đo phông chứ không theo cỡ chữ sinh](shinku-chen/cjk-line-pitch-from-font-metrics.vi.md) — vì sao tập con CJK 16px sinh ra báo chiều cao dòng 20px, "cỡ chữ trừ 16" copy ở đâu đó làm năm dòng chính văn tràn hộp văn bản, và khẳng định tĩnh gắn bố cục phân trang với hộp nhãn.
- [Làm sạch kịch bản chuyển giao trước khi đưa vào trình đọc](shinku-chen/ported-script-text-cleanup.vi.md) — dữ liệu được biên tập thủ công lẫn lệnh bố cục nội tuyến và ghi chú dịch giả, quy tắc trong bộ đóng gói chỉ xóa nội dung phi hội thoại mà không động chính văn, và ca hồi quy giữ dấu câu bình thường.
- [Bộ đệm giải khối dùng chung chỉ được có một chủ sở hữu](shinku-chen/shared-block-buffer-caches.vi.md) — "mỗi đường tự ghi bộ đệm" trên một bộ đệm giải khối dùng chung làm từ trang thứ hai giải ra dữ liệu của đường khác; vì sao chụp một khung không thấy nó; và kiểm chứng liên tục có thể thấy nó.
- [Chuyển giao tác phẩm có "bảng trang tuyến tính" ở dự án nguồn](shinku-chen/linear-page-table-ports.vi.md) — biên dịch cấu hình nhánh JavaScript thành bảng dữ liệu được kiểm chứng vét cạn, bảng trang và chính văn đóng gói theo khối dòng, bảng chương sắp theo số trang, cùng các kiểm tra "vòng lặp chết khối trùng" và "khả năng đến đường đi" cần chạy trước phát hành.

- [Đóng gói kịch bản tiểu thuyết hình ảnh trên bo không PSRAM](shinku-chen/vn-script-pack-budget-and-failure-modes.vi.md) — nén 5,06 MB kịch bản xuống 1,45 MB, vì sao kích thước khối do "khối rảnh liền mạch lớn nhất 7,7 KB" chứ không do heap rảnh quyết định, vì sao ba lỗi không liên quan đều biểu hiện là "vào đọc là hết truyện", và tự kiểm tra lúc khởi động làm chúng lộ ra.
- [Để điện thoại làm mạng, thiết bị chỉ làm đường tiếng BLE đi lên](shinku-chen/ble-voice-uplink-and-pairing.vi.md) — giữ thiết bị là ngoại vi BLE thuần, đẩy thông tin xác thực và cấu hình Wi-Fi ra ngoài bo: khung NUS + đồng bộ lại magic, LE Secure Connections và mã ghép 6 số, Opus đi lên khoảng 3 KB/s không PSRAM, giới hạn tốc độ âm thanh, và phản hồi màn hình điều khiển bằng sự kiện nhấn kèm thời gian chờ dự phòng.
- [Đổi toolchain mới, firmware không khởi động được](shinku-chen/iram-dram-alias-and-toolchain-pitfall.vi.md) —— trên ESP32-C3 mã IRAM và dữ liệu DRAM dùng chung một vùng SRAM: sửa mã 16 byte cộng một trình biên dịch mới có thể ăn 4 KB heap (`\.dram0\.dummy` là bóng của ảnh IRAM), cùng ba con số cần so trước khi nạp.
- [Bàn phím ADC bậc thang đọc nhấn giữ thành phím khác](shinku-chen/adc-ladder-keypad-long-press-misread.vi.md) — ba phím dùng chung một chân ADC phân biệt bằng cửa sổ điện áp; khi tiếp điểm phím đang giữ chập chờn điện áp quét qua cửa sổ phím khác, báo thành một lần nhấp; khóa vị trí phím sửa lỗi này, và hộp đen phím ghi lại giá trị milivôn ADC tại thời điểm mỗi sự kiện.
- [Nhét tiểu thuyết hình ảnh vào 8 MB không PSRAM](shinku-chen/packing-a-visual-novel-into-8mb-no-psram.vi.md) — nhét gói ảnh 5,26 MB và gói kịch bản 1,43 MB khi khối rảnh liền mạch lớn nhất chỉ 7,7 KB: vì sao ROM inflate không dùng được, giới hạn khối 3 KB và chi phí tỷ lệ nén, đóng gói theo hình học gốc của thiết bị, và hai lần thất bại im lặng do giới hạn cố định.

- [Kinh nghiệm chuyển giao trình đọc Galgame](shinku-chen/galgame-port-lessons.vi.md) —— yêu cầu trình đọc dùng chung của mười hai tiểu thuyết hình ảnh, năng lực đóng gói và vẽ theo dải, mười hai lỗi chỉ lộ trên thiết bị thật (chế độ xuống dòng nhãn LVGL 9, đầu ra BGR của tjpgd, `lv_image_set_src` đặt lại kích thước đối tượng, tổng chiều cao dải vượt màn hình làm thanh cuộn gốc, bộ đệm riêng mỗi dải, ngăn xếp và bẫy nuốt nhấp), cùng danh sách nghiệm thu trước phát hành.
- [Kinh nghiệm chuyển giao hàng loạt Galgame thế hệ mới](shinku-chen/newer-galgame-port-lessons.vi.md) — quy tắc chung của tám bản chuyển giao 2026: nguồn vòng tay cố định, ngữ nghĩa phím nhấn ngắn chuyển ngay, cách ly thử đọc, ngân sách hiển thị theo dải, tách tiến độ vĩnh viễn, giảm khung OP và đối chiếu đồ thị cốt truyện nguồn.
- [Phát trực tuyến âm thanh mạng và ngân sách bộ nhớ trên AI Passport](shinku-chen/network-audio-streaming.vi.md) — đường phát có giới hạn từ HTTP tới ES8311 trên ESP32-C3 không PSRAM: giải mã dòng, kích thước DMA I2S, đỉnh bộ nhớ JSON/TLS thực sự gây crash, và cách phán đoán loại ngân sách nào cạn trước.
- [Cấu hình SoftAP, DHCP và cổng bắt buộc trên AI Passport](shinku-chen/softap-provisioning.vi.md) — điểm phát cấu hình có DHCP, dò cổng bắt buộc và biểu mẫu HTTP có giới hạn: cần giải phóng tài nguyên nào trước khi bật Wi-Fi, cách giới hạn độ dài từng đoạn yêu cầu, và dấu hiệu lỗi nên kiểm tra trước.

**Hồ sơ ứng dụng:**

- [Móc khóa hiệu ứng âm thanh](shinku-chen/voice-keychain/README.vi.md) — móc khóa hiệu ứng âm thanh biến AI Passport thành máy nghe nhạc bỏ túi.
- [Hôm nay ăn gì](shinku-chen/eat-what/README.vi.md) — vòng xoay món ăn điều khiển bằng nút, biến AI Passport thành vòng quay nhỏ "hôm nay ăn gì".
- [Bốn quân liên tiếp](shinku-chen/connect-four/README.vi.md) — trò chơi nối bốn quân ngang 10 cột × 7 hàng, có ba mức độ máy, chế độ hai người, hiệu ứng âm tổng hợp và tự ngủ sâu khi rảnh.
- [Asunabi không chịu thua](shinku-chen/asunabi/README.vi.md) — trình đọc tiểu thuyết hình ảnh dọc, mang trọn 30 chương (nguồn là quick app cho vòng tay Xiaomi), có sáu ô lưu, chọn chương và tự đọc.
- [Saya no Uta](shinku-chen/saya-no-uta/README.vi.md) — trình đọc tiểu thuyết hình ảnh ngang: 44 chương, 4.078 đoạn hội thoại, 3 kết cục, hoàn toàn ngoại tuyến, ba phím đọc hết.
- [Trình đọc Atri](shinku-chen/atri-reader/README.vi.md) — trình đọc tiểu thuyết hình ảnh dọc đưa trọn cốt truyện "Atri -My Dear Moments-" vào AI Passport: 34 chương, 1.069 màn, 12.188 câu thoại, sprite theo người nói, ba kết cục, hoàn toàn ngoại tuyến.
- [Starry Sky Railroad và chuyến đi của Bạch](shinku-chen/starry-sky-railroad/README.vi.md) — trình đọc tiểu thuyết hình ảnh dọc đưa kịch bản chuyển giao 39 chương ngoại tuyến vào máy, sprite đi theo người nói, tự lưu mỗi lần đổi cảnh.
- [Senren＊Banka](shinku-chen/senren-banka/README.vi.md) — trình đọc tiểu thuyết hình ảnh dọc đưa trọn cốt truyện cùng nền, sprite và minh họa sự kiện vào thiết bị, hỗ trợ tự đọc, tua nhanh, bỏ qua chương và nhiều ô lưu.
- [Sanoba Witch](shinku-chen/sanoba-witch/README.vi.md) — trình đọc tiểu thuyết hình ảnh dọc 101 chương, năm tuyến năm kết cục, toàn bộ nằm trong Flash.
- [Bộ đàm AI bỏ túi](shinku-chen/intercom/README.vi.md) — bộ đàm AI treo trên điện thoại: giữ OK để nói, ứng dụng Android đi kèm đưa lời nói cho trợ lý AI của chính bạn, câu trả lời quay về màn hình thiết bị và điện thoại; bản thân thiết bị không nối mạng, chỉ có ba phím.
- [anemoi](shinku-chen/port-anemoi/README.vi.md) — trình đọc ngang phần chung của "anemoi": bao phủ 71/264 cảnh, sprite hai lớp thân và biểu cảm, 30 ô lưu thủ công cộng ô tự động.
- [STEINS;GATE](shinku-chen/port-steins/README.vi.md) — trình đọc ngang đưa trọn kịch bản, nền, sprite và CG sự kiện của "STEINS;GATE" vào máy ngoại tuyến.
- [STEINS;GATE 0](shinku-chen/port-steins0/README.vi.md) — trình đọc ngang "STEINS;GATE 0": 104 lối vào chương, 6 kết cục, blob mở khóa 34 byte có phiên bản.
- [CLANNAD](shinku-chen/port-clannad/README.vi.md) — trình đọc ngang "CLANNAD" 212 cảnh / 195 chương, sprite đi theo người nói, hộp thoại bám đáy.
- [Summer Pockets REFLECTION BLUE](shinku-chen/port-summer/README.vi.md) — trình đọc ngang "Summer Pockets REFLECTION BLUE" 422 cảnh, 81.040 câu chính văn, 14 tuyến, 136 bộ CG.
- [Phiên tòa phù thủy của thiếu nữ phép thuật](shinku-chen/port-manosaba/README.vi.md) — trình đọc ngang "Mahou Shoujo no Majo Saiban", trong gói là lệnh engine nguồn: máy ảo C thực thi 90.243 lệnh.
- [PARQUET](shinku-chen/port-parquet/README.vi.md) — trình đọc ngang "PARQUET" vẽ bằng canvas hai dải, có tự động chơi tiếp theo chương và sprite khử trùng theo nội dung.
- [Chuyện tình yêu của cậu trai xinh xắn](shinku-chen/port-nianniang/README.vi.md) — trình đọc dọc 240×320 "Otokonoko Ren'ai Monogatari": 13 cảnh, 4 kết cục, bốn dải vẽ độc lập.
- [Muốn thành đại thần ngành Galgame!!!](shinku-chen/port-galgod/README.vi.md) — trình đọc ngang "Galgame Ryouiki no Kami ni Naritai!!!" có lớp đọc riêng: sửa pivot canvas dải, sprite khử trùng theo nội dung.
- [eden*](shinku-chen/port-eden/README.vi.md) — trình đọc ngang "eden\*": thiết bị thật không có khối heap liền mạch lớn, nên phủ đầy bằng phóng một ảnh thay vì chia dải.
- [Stella of the End](shinku-chen/port-stella/README.vi.md) — trình đọc ngang "Stella of the End" 21 chương, phân vùng chặt nhất đợt này (99,20%).
- [Kẻ phép thuật trên giấy](shinku-chen/port-paper/README.vi.md) — trình đọc ngang "Kami no Ue no Mahoutsukai": sửa đổi thứ tự BGR→RGB565, tính phủ đầy CG thay vì tính lúc chạy theo chiều cao canvas.
- [Tenshi☆Souzou RE-BOOT!](shinku-chen/tsxx-reboot/README.vi.md) — trình đọc dọc: 61.436 trang kịch bản, sáu tuyến nữ chính, mười lăm kết cục, điều khiển bởi hệ thống nhánh dữ liệu của bản gốc.
- [Shinuyakata](shinku-chen/shinuyakata/README.vi.md) — trình đọc dọc im lặng: 198 trang chạy, 17.409 bản ghi văn bản, 56 bộ CG; giữ các node chưa phân tích trong nguồn, không bịa nội dung.
- [Café Stella và cánh bướm tử thần](shinku-chen/cafestella/README.vi.md) — trình đọc ngang: 923 node cốt truyện, bảy kết cục, năm ngoại truyện, giữ trọn âm thanh và video OP, hình ảnh vẽ bằng ba dải 224×42.
- [Maitetsu: Tuyến 26](shinku-chen/maitetsu/README.vi.md) — trình đọc ngang: tuyến 26 bốn chương, 35 bộ CG, thử đọc trong phòng trưng bày không cấp kết cục vĩnh viễn, và giữ trọn bản nhạc tiêu đề 283,88 giây.
- [9-nine- Kokoiro](shinku-chen/nine-kokoiro/README.vi.md) — trình đọc ngang: 17 chương, hai kết cục lần chơi thứ hai, 30 ô lưu thủ công, và tiến độ vĩnh viễn đặt trong bản ghi riêng.
- [9-nine- Sorairo](shinku-chen/nine-sorairo/README.vi.md) — trình đọc ngang: 21 chương, 22 bộ CG, OP trong phòng trưng bày phát từ gói tài nguyên cục bộ và không cần hoàn thành game.
- [9-nine- Haruiro](shinku-chen/nine-haruiro/README.vi.md) — trình đọc ngang: 15 chương, 13 lựa chọn, hai kết cục, hội thoại đối chiếu từng dòng với đồ thị cốt truyện nguồn.
- [9-nine- Yukiiro](shinku-chen/nine-yukiiro/README.vi.md) — trình đọc ngang: 23 chương, 47 node lựa chọn, hai kết cục, xem trước chương không ghi vào tiến độ vĩnh viễn.

### PhoenixZHC

**Mục kinh nghiệm:**

- [Kinh nghiệm phát trực tuyến âm thanh mạng và ngân sách bộ nhớ trên AI Passport](phoenixzhc/network-audio-streaming-and-memory.vi.md) — phát âm thanh HTTP có biên, quyền sở hữu ES8311/I2S, và ngân sách bộ nhớ thống nhất cho giải mã, JSON, DMA và LVGL.
- [Kinh nghiệm cấu hình SoftAP và ngân sách tài nguyên trên AI Passport](phoenixzhc/softap-provisioning-and-resource-budget.vi.md) — trạng thái DHCP, tương thích xác thực cửa sổ bật lên, biên biểu mẫu và tải lên, và quy hoạch tài nguyên trong điều kiện không PSRAM.
- [Kinh nghiệm kết nối tay cầm và bàn phím Xbox BLE trên AI Passport](phoenixzhc/ble-xbox-keyboard.vi.md) — ranh giới giao thức BLE, gộp quảng bá và phản hồi quét, ghép đôi Xbox, mã ghép bàn phím, trạng thái báo cáo media HID, và cách kiểm chứng ngắt kết nối rồi kết nối lại.

### Y2Lin

**Mục kinh nghiệm:**

- [Hiện thực giao thức chụp màn hình cổng nối tiếp FAP_SCREENSHOT_V1](y2lin/serial-screenshot-protocol.vi.md) — cài driver USB-Serial-JTAG trước, khớp lệnh theo chuỗi con, kết xuất snapshot vào bộ đệm toàn màn hình tĩnh, phát dòng payload theo bộ đệm vòng gửi, log im lặng trong cửa sổ nhị phân.
- [UI đồng hồ âm lượng: làm mượt số đọc, neo hoạt ảnh và khối màu lạ](y2lin/meter-ui-smoothing-and-layout.vi.md) — làm mượt số đọc thời gian thực bằng EMA bất đối xứng, neo hoạt ảnh linh vật vào vị trí tạo, nguyên nhân thường gặp của khối màu lạ trên màn hình, và màn hình trắng khi khởi động do cạn bể LVGL.

### sunny0826

**Hồ sơ ứng dụng:**

- [Bách khoa toàn thư Pokémon ngoại tuyến](sunny0826/offline-pokedex/README.vi.md) — bách khoa toàn thư hoàn toàn ngoại tuyến nhúng toàn bộ 1.025 loài Pokémon, sprite và tiếng kêu vào firmware.

### starsms007

**Mục kinh nghiệm:**

- [Ngân sách bể bộ nhớ LVGL trên ESP32-C3 (không PSRAM)](starsms007/lvgl-pool-budget-without-psram.vi.md) — in `lv_mem_monitor()` ngay từ lúc khởi động, xét phần dư theo `maxused` chứ không theo `free`, lấy mẫu đủ lâu mới phân biệt được đỉnh và rò rỉ, và nhận diện cạn bể là "đông cứng khi một khung vẽ dở" chứ không phải crash.

**Hồ sơ ứng dụng:**

- [Đi xa](starsms007/faraway/README.vi.md) — nhật ký du lịch của một chú mèo cam: tiễn nó đi từ 15 giây đến 12 giờ, sưu tầm 24 tấm bưu thiếp và 24 kỷ vật, mở khóa bốn trò chơi nhỏ, xem bảy lớp thời tiết bay qua.
### Noah-1106

**Hồ sơ ứng dụng:**

- [Xiaonuo Jianlu (danh sách AI bằng giọng nói)](noah-1106/xiaonuo-jianlu/README.vi.md) — hệ thống ghi chú vắn tắt: giữ để nói, máy chủ tự lưu trữ do bạn tự quản dùng AI sắp xếp; UI danh sách thẻ xếp chồng, ghi và phát lại được khi mất mạng, cấu hình lần đầu không cần thiết lập bằng BLUFI + mDNS, watchdog miền làm việc.

### Raymond-Fan

**Hồ sơ ứng dụng:**

- [Pinyin hay sai](raymond-fan/pinyin-quiz/README.vi.md) — 48 bài luyện pinyin chỉ gom các điểm dễ sai, các đáp án gây nhiễu mô phỏng cách viết sai thật, sổ bài sai phải trả lời đúng mới chuyển ra từng lần một.

### Jiaqingrun

**Mục kinh nghiệm:**

- [Giữ thế giới liên tục tiến hóa sống sót trên máy cầm tay ba phím](jiaqingrun/persistent-world-simulation-on-a-handheld.vi.md) —— suy ra tăng trưởng từ thời gian nhảy, sức chứa mềm tăng theo công nghệ, và bốn tầng chống hiệu ứng tuyết lăn ngăn bầy côn trùng định kỳ đặt lại thế giới.
- [Lớp phủ thời gian thực, vẽ lại và âm thanh trên máy cầm tay không FPU](jiaqingrun/live-overlays-and-audio-on-a-handheld.vi.md) —— vì sao hoạt ảnh độ trong suốt toàn màn hình làm bo mạch sập, âm thanh dạng sóng mềm 16 kHz, cổng kiểm tra ký tự thiếu, và bố cục trên cùng chứa nổi số hàng trăm triệu.
- [Trang bản đồ toàn màn hình xoay trên máy cầm tay 240 × 320](jiaqingrun/rotated-full-screen-map-page.vi.md) —— dùng chuyển vị chỉ số thay vì xoay pixel, bẫy thứ tự đặt lại kích thước và căn chỉnh khi đổi nguồn trên LVGL 9, và vì sao lớp phủ hoạt ảnh trên ảnh toàn màn hình là đông cứng chứ không phải crash.
- [Thực thể có thể chưa tồn tại, làm sao tạo hàng cho chúng](jiaqingrun/grid-rows-for-optional-entities.vi.md) —— khi con lai chưa xuất hiện mà vào trang loài là khởi động lại, guard "chỉ tạo một lần" sửa đồng thời vẽ, ẩn và chọn, và vì sao "không tồn tại" không bằng "ẩn".

**Hồ sơ ứng dụng:**

- [Bụi của thế giới · Mô phỏng Chúa Trời](jiaqingrun/dust-of-worlds/README.vi.md) —— mô phỏng thế giới góc nhìn Chúa Trời: sáu tộc và bốn nhánh con lai tự tiến hóa, năm trang giao diện, ba người cai trị cố định, cầu nguyện và kỳ quan, người chơi chỉ giáng tai họa, ban phước và hồi đáp.

### arthas276

**Mục kinh nghiệm:**

- [Ngắt dòng CJK và ngân sách pixel nhãn của LVGL](arthas276/lvgl-cjk-text-layout-and-label-budgets.vi.md) —— LVGL ngắt dòng giữa bất kỳ hai glyph nào, không có quy tắc cấm đầu dòng; ngân sách pixel của nhãn phải suy từ láng giềng cùng dòng; cổng độ phủ glyph hợp nhất toàn bộ phông không chặn được "ký tự thiếu trong phông sai", cần quy tắc ASCII theo từng file.
- [Ảnh lưu trữ cho kiểm thử thiết bị](arthas276/device-test-storage-images.vi.md) —— dùng ESP-IDF sinh ảnh toàn phân vùng NVS và nạp vào offset phân vùng, để kiểm thử thiết bị bắt đầu từ trạng thái hậu kỳ (còn một bước tới mốc, đã tắt tiếng, giá trị vượt biên), cùng kỷ luật thao tác cổng nối tiếp xung quanh nó.
- [Sinh phông tập con CJK ngoại tuyến](arthas276/offline-cjk-subset-font-generation.vi.md) —— khi không có bun, sinh lại phông tập con LVGL đã commit: npx đi qua bộ đệm npm, gọi thẳng `npx-cli.js` bằng node, đầu ra dùng đường dẫn tương đối, và tự kiểm chứng bằng kiểm tra độ phủ thực sự.
- [Kết nối trang web: hai kênh Web Bluetooth và Web Serial](arthas276/web-companion-link-ble-serial.vi.md) —— trên máy Windows 11 đo thực tế trang web không khởi tạo được ghép đôi Bluetooth (phải ghép trước trong cài đặt hệ thống; lần thử thất bại có thể làm kẹt dịch vụ ghép đôi), cửa sổ cử chỉ người dùng 5 giây trước `requestDevice()`/`requestPort()`, NimBLE cũng báo hoàn tất ghép đôi khi khôi phục mã hóa, DTR/RTS của cổng nối tiếp đặt lại bo mạch khi đóng cổng, trang đi kèm được lưu trữ trên GitHub Pages, và nạp ảnh hợp nhất có thể xóa dữ liệu người dùng.

**Hồ sơ ứng dụng:**

- [Thẻ mật khẩu bỏ túi](arthas276/pocket-password-card/README.vi.md) —— thẻ mật khẩu suy ra ngoại tuyến: hạt giống 128-bit sinh lưới cố định 8 × 10 ký tự, trang = hàng + cột + độ dài + chế độ, mật khẩu mặc định che 8 giây rồi hiện; giá trị PIN không xuất hiện trên thẻ; kiểm tra CRC-8 hạt giống cộng nhập trên máy cho phép chuyển máy không cần máy tính; v1.3 thêm kết nối máy tính (Web Serial và Web Bluetooth), thẻ ví in được (tiêu đề, lưới và chân kiểm tra tùy chọn — không có danh sách trang, không có hạt giống) và bảng màu xanh Night Flight.
- [CHEER Tinh Linh Khen Ngợi](arthas276/cheer/README.vi.md) —— bạn nhỏ thẻ khen toàn ngoại tuyến: 224 thẻ viết tay chia chín cảnh, rút túi khen không hoàn lại, bộ chọn cảnh 11 dòng, yêu thích sưu tầm, đèn lồng sáu giai đoạn thắp sáng cộng bảy bậc ánh sáng, công tắc tắt tiếng, số thẻ/cảnh/yêu thích/tắt tiếng đều lưu vào NVS.

### jakegu10086

**Hồ sơ ứng dụng:**

- [Vượt ải vật lý](jakegu10086/physics-quiz/README.vi.md) — 60 câu hỏi vật lý ngoại tuyến, mỗi vòng bốc ngẫu nhiên 10 câu, nộp bài chấm ngay và cho lời giải một câu, cuối cùng tổng kết điểm vòng này theo tỷ lệ đúng.

### lewangdev

**Mục kinh nghiệm:**

- [Cách trò chơi và hoạt ảnh bỏ qua LVGL, ghi thẳng vào bộ đệm khung RGB565](lewangdev/direct-rgb565-games.vi.md) —— đưa màn hình theo dải, chờ DMA truyền xong rồi dùng lại hàng tương ứng, đo thời gian khung theo từng cảnh.
- [Dùng con quay hồi chuyển và gia tốc kế trong trò chơi](lewangdev/motion-input-games.vi.md) —— hiệu chuẩn tay cầm, cho máy bay xoay theo tay, giữ ổn định đổi làn khi chạy vượt chướng ngại, và nhận diện một lần lắc.

## Thêm mục kinh nghiệm

Một lần phát hành có thể đúc kết **một hoặc nhiều** kinh nghiệm tái sử dụng được, mỗi mục thêm như một mục độc lập, lấy phiên bản phát hành (tag hoặc commit) làm ngữ cảnh. Tuân theo quy tắc ngôn ngữ kho mã: đường dẫn mặc định `.md` dùng tiếng Anh, `.vi.md` đi kèm dùng tiếng Việt, căn chỉnh trong cùng một thay đổi.

Mục là một file `.md` đơn (và `.vi.md`) đặt dưới `docs/reference/<username>/`, đặt tên theo tóm tắt nội dung mục (chữ thường nối bằng gạch nối, ví dụ `audio-compression-trade-offs.md`), mô tả chủ đề chứ không mô tả dấu thời gian. Mỗi kinh nghiệm trước khi gửi được phân luồng: kinh nghiệm phổ quát, upstream cũng được lợi gửi lên upstream `FoloToy/ai-passport` dưới dạng PR; tùy biến thuần fork giữ ở fork theo [`docs/fork-guide.md`](../fork-guide.vi.md).

## Lưu trữ ứng dụng

Sau khi ứng dụng phát hành, lưu trữ tại `docs/reference/<username>/<app-name>/` tương đối so với thư mục gốc kho mã, kèm một bản mô tả chức năng song ngữ do AI tạo (`README.md` / `.vi.md`), tùy chọn kèm hướng dẫn sử dụng. Hồ sơ là **văn bản thuần** — ảnh bìa chỉ ghi tên file và định dạng, không lưu firmware `.bin`. Skill `plays-archive` điều khiển việc lưu trữ và quy ước của nó. Trong cùng một thay đổi, hãy đăng ký ứng dụng trong chỉ mục này và bản tiếng Anh của nó.

## Liên quan

- Tổng quan kho mã và nhánh demo: [`../README.md`](../README.vi.md)
