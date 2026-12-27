<p align="right">
  <strong>Tiếng Việt</strong> · <a href="game-demo-to-device-acceptance.md">English</a>
</p>

# Quy trình chuẩn từ Game Demo đến nghiệm thu thiết bị thật

Với trò chơi chọn thử chơi trên trình duyệt trước, có thể dùng quy trình này: biên dịch C có thể chuyển giao thành WebAssembly (Wasm), dùng vỏ HTML/CSS/JavaScript (H5) để tinh chỉnh cách chơi và tương tác, rồi nghiệm thu biểu hiện trên thiết bị thật của firmware tương ứng. Đây là cách tích hợp của dự án; mẫu không cung cấp bộ dựng game Wasm hay trình mô phỏng phần cứng tổng quát.

Mỗi giai đoạn nghiệm thu phải để lại bằng chứng rồi mới chuyển sang giai đoạn tiếp theo. Có thể thực hiện sớm các thăm dò khả thi trên thiết bị thật ở phạm vi nhỏ, nhất là khi thêm trình kết xuất, đường tín hiệu âm thanh hoặc phương án bộ nhớ mới. Đưa kết quả đo trở lại thiết kế Demo; các thăm dò này không thể thay thế nghiệm thu thiết bị thật cuối cùng.

## 0. Định nghĩa khế ước nghiệm thu

Trước khi phát triển, viết một bảng tình huống ngắn trong tài liệu nhiệm vụ trò chơi: trạng thái bắt đầu/kết thúc, hướng màn hình, phím UP/DOWN/OK vật lý cùng vị trí, nhấn ngắn/nhấn giữ, đường bình thường/thất bại, chơi lại/thoát, và những manh mối người chơi bắt buộc phải hiểu. Đối chiếu ánh xạ với thiết bị thực tế, đừng mặc định trái/phải trên hình tương ứng với UP/DOWN vật lý. Với nhịp khung, biên độ dư bộ nhớ và phản hồi phím quan trọng, hãy định nghĩa trước mục tiêu đo được trên thiết bị thật, ghi rõ cảnh và thời lượng lấy mẫu. Nêu rõ cảnh nào cần tắt gợi ý gỡ lỗi khi chơi, cảnh nào được phép dùng cảnh có kiểm soát.

| Ca | Điều kiện đầu và thao tác | Kết quả mong đợi | Bằng chứng nghiệm thu |
| --- | --- | --- | --- |
| Bắt đầu và tạm dừng | Bắt đầu từ trang tiêu đề, vào trò chơi rồi tạm dừng | Mỗi lần nhấn phím chỉ kích hoạt một hành động; chuyển động dừng; thao tác tiếp theo rõ ràng | Kiểm thử đầu vào và thử chơi nhìn thấy được |
| Kết quả và chơi lại | Đến trạng thái thành công hoặc thất bại, rồi bắt đầu lại | Kết quả hiển thị cho đến khi thực hiện hành động đã quy ước; chơi lại đặt lại trạng thái mong đợi | Cảnh có kiểm soát và người chơi chơi trọn vòng |
| Gián đoạn đầu vào | Hủy cảm ứng, ẩn tab, hoặc nhả phím đang nhấn giữ | Không tự đi sai liên tục, cũng không kích hoạt thêm lần nhấn ngắn | Kiểm thử đầu vào trên trình duyệt; thời gian vật lý nghiệm thu riêng |

Hãy thay thế hoặc bổ sung các ví dụ này theo trò chơi thực tế. Lối chơi vô tận nên định nghĩa một đoạn chơi tiêu biểu cùng điều kiện đặt lại/thoát, không cần bịa ra trạng thái phá đảo.

**Điều kiện đạt:** người chơi không đọc mã nguồn cũng nói rõ được từng bước phải phán đoán gì, nhấn phím nào. Khi thao tác hoặc quy tắc phá đảo còn mơ hồ, hãy quay về thiết kế lối chơi, không đi vào hiện thực firmware.

## 1. Hiện thực Demo bằng một bộ mã C có thể chuyển giao và vỏ rà soát H5

Đặt máy trạng thái lối chơi, quy tắc đồng hồ và tick, di chuyển, va chạm và tính điểm trong mã C có thể chuyển giao, để cùng một bộ file nguồn dùng cho kiểm thử máy chủ, Wasm và firmware. Trình kết xuất nếu chuyển giao được thì chia sẻ luôn; trang dựa trên LVGL cũng có thể chỉ chia sẻ mô hình lối chơi và dữ liệu bố cục. ESP-IDF/LVGL, phím ADC, pin, truyền màn hình và quyền sở hữu tác vụ đặt ở tầng thích ứng thiết bị. Đầu vào, hiển thị, co giãn và điều khiển rà soát trên trình duyệt để ở vỏ H5, không hiện thực bộ tính điểm hay mô hình di chuyển thứ hai.

Dự án cần cung cấp một cầu nối mỏng, hỗ trợ khởi tạo/đặt lại, sự kiện đầu vào, bước tiến thời gian, đọc trạng thái, và khi áp dụng được thì đầu ra kết xuất dùng chung. C và Wasm gốc thống nhất đơn vị thời gian, hạt giống ngẫu nhiên, quyền sở hữu bộ đệm và thứ tự đầu vào. Ghi vào hướng dẫn dự án phiên bản trình biên dịch/SDK đã chọn và các lệnh build, kiểm thử, khởi chạy HTTP có thể tái tạo. Tải Wasm qua HTTP, hiển thị lỗi rõ ràng khi tải thất bại, tách biệt cảnh gỡ lỗi với luồng người chơi thông thường.

Mỗi trò chơi cung cấp một trang Demo độc lập, không thêm điều hướng xuyên trò chơi. Nêu rõ ánh xạ hành động thoát của ứng dụng trên trang web (ví dụ quay về trang tiêu đề trò chơi hiện tại); biên giới này chỉ là tiện lợi khi xem trước, không có nghĩa điều hướng firmware đã được nghiệm thu.

Phím mô phỏng phải tương ứng phím vật lý đã quy ước, và bao phủ thời gian nhấn/nhả thô trên trình duyệt cùng nhấn giữ. Chuẩn hóa sự kiện thô thành hành động BSP hỗ trợ (PRESS, CLICK, DOUBLE, LONG); sự kiện nhả trên trình duyệt không có nghĩa yêu cầu thiết bị thêm callback nhả. Lấy hướng thiết bị và kích thước pixel gốc đã chọn làm chuẩn bố cục. CSS có thể co giãn hình; xử lý mượt hoặc hoạt ảnh riêng của trang web không được che giấu game thiếu khung, cũng không được thay đổi chuyển động camera. Tài nguyên, phông chữ và văn bản giao diện nên truy vết được tới firmware ứng viên. Ghi hàm băm cho mã nguồn dùng chung và sản phẩm sinh ra, để kiểm tra dự án thất bại khi hết hạn; chỉ sinh lại manifest không bằng build lại.

**Điều kiện đạt:** tải lại trang trình duyệt từ đầu sẽ chạy bản dựng C hiện tại. Phát lại cùng hạt giống ngẫu nhiên, sự kiện đầu vào và chuỗi bước thời gian trên C gốc và Wasm, so sánh trạng thái và đầu ra kết xuất dùng chung, sai khác nằm trong dung sai đã ghi. UI trình duyệt hiện thực riêng nên ghi rõ chỉ là tham khảo trực quan: nhất quán lõi không kiểm chứng được trang LVGL tương ứng, lựa chọn phông chữ và vòng đời vẽ lại.

## 2. Nghiệm thu Demo chơi được trước

Chạy kiểm thử lối chơi, đầu vào, kết xuất và nhất quán C/Wasm. Sau đó dùng thao tác H5 nhìn thấy trên màn hình làm hai lượt nghiệm thu bổ sung:

1. **Cảnh có kiểm soát:** bao phủ từng nhánh thành công/thất bại, khi áp dụng thì gồm tạm dừng/tiếp tục, gián đoạn thao tác, quay về đầu và chơi lại. Với trạng thái khó đến tự nhiên hãy dùng tiêm cảnh, lưu điều kiện tiêm và kết quả mong đợi.
2. **Chơi không gợi ý:** không mở điều khiển tiết lộ đáp án, chơi trọn một vòng theo tuyến mong đợi. Quan sát manh mối quan trọng có phát hiện được không, phím có đoán trước được không, sau khi rẽ có nhận ra hướng không, khi chuyển có xuất hiện khung đen khó hiểu hay nhảy vị trí không, phản hồi thắng/thua có rõ không.

Kiểm tra giao diện đầu và kết quả, độ đọc được của chữ, đồng bộ HUD với cảnh, tính liên tục của hoạt ảnh, và hành vi sau khi mất focus và hủy đầu vào, ở độ phân giải gốc theo hướng thiết bị đã chọn và cửa sổ desktop/điện thoại phổ biến. Dựa trên kết quả sửa C, tài nguyên hoặc vỏ H5, và lặp lại các kiểm tra bị ảnh hưởng cho đến khi người chơi/người rà soát chỉ định chấp nhận tương tác, ghi lại người rà soát, phiên bản ứng viên và ngày. Chỉ qua tiêm cảnh không thể thay thế chơi bình thường; một ảnh chụp cũng không chứng minh hoạt ảnh dễ chịu.

**Điều kiện đạt:** toàn bộ luồng và ca biên trong bảng tình huống đều có bằng chứng PASS, kết quả nhất quán C/Wasm là bản hiện tại, và ghi nhận kết luận người chơi thấy cảm giác Demo có thể vào thiết bị thật. Vấn đề chưa giải quyết phải liệt kê rõ, không được lặng lẽ mang vào cửa ải thiết bị thật.

## 3. Build an toàn và cài bản ứng viên trên thiết bị thật

Theo [Hướng dẫn phát triển AI](../ai-guide.vi.md), tích hợp lõi C đã nghiệm thu vào UI riêng của ứng dụng thông qua vòng đời `main/` và giao diện BSP. Chạy [kiểm chứng đầy đủ của kho mã](build-and-test.vi.md) trong môi trường ESP-IDF yêu cầu. Theo hướng dẫn đó kiểm chứng offset ảnh thực tế, kích thước ứng dụng và bố cục phân vùng của bản ứng viên, không biến lựa chọn phân vùng của một trò chơi thành yêu cầu chung của mẫu. Ghi số commit, mã nguồn có thay đổi chưa commit hay không, manifest Wasm, hàm băm firmware và hàm băm tài nguyên dùng chung. Theo hướng dẫn build giữ sản phẩm build và gỡ lỗi khớp.

Trước khi cài phải nhận quyền nạp, và nhận diện bo mạch và cổng nối tiếp thực tế. Theo hướng dẫn build chọn cách cài tương thích bố cục hiện tại và nhu cầu giữ dữ liệu. Đọc lại firmware gốc không phải điều kiện tiên quyết. Phát hiện thiết bị không có nghĩa được phép nạp hay xóa toàn bộ chip; giữ dữ liệu người dùng cần, và tuân theo yêu cầu vùng bảo vệ riêng của dự án. Truyền thành công và khởi động bình thường chỉ chứng minh cài đặt thành công, không có nghĩa nghiệm thu lối chơi.

**Điều kiện đạt:** bản ứng viên đã kiểm chứng vào được màn hình khởi đầu mong đợi, bố cục cài đặt thực tế khớp phương án đã phê duyệt, và nhận diện được bản thực tế đang cài là phiên bản nào.

## 4. Nghiệm thu trên thiết bị vật lý

Lặp lại cùng bảng tình huống bằng phím vật lý. Hoàn thành ít nhất một lần chơi bình thường hoặc đoạn chơi vô tận đã quy ước, rồi kiểm tra có kiểm soát các nhánh hiếm. Đối chiếu văn bản khởi đầu và glyph, nhấn ngắn/nhấn giữ, chuyển động, kết quả/chơi lại, thoát rồi vào lại, và cảnh đặc thù của trò chơi đó. Khi hiển thị pin, kiểm tra riêng số đọc khả dụng, giữ chỗ khi không khả dụng, cập nhật số đọc đến muộn; không yêu cầu bịa phần trăm ở khung đầu. Kiểm tra vẽ lại thực tế, dọn dẹp tác vụ, và biểu hiện âm thanh khi dùng âm thanh. So sánh màn hình và cảm giác thực tế với chuẩn H5 đã nghiệm thu, ghi lại sai khác.

Đo các sự thật riêng của thiết bị ở cảnh tiêu biểu: nhịp khung gửi đi và nhịp hoàn khung màn hình khi có được, thời gian kết xuất và hiển thị, heap rảnh/thấp nhất và khối liên mạch lớn nhất, phản hồi phím, crash, watchdog, lỗi cấp phát, rách hình hoặc khung đen. Theo kế hoạch thăm dò trò chơi hãy làm nóng và lấy mẫu đủ lâu, chỉ so sánh cùng cảnh, dùng mục tiêu định trước ở mục 0. Bộ đếm hiệu năng trang web, ảnh chụp cổng nối tiếp và kiểm thử C tự động đều không thể chứng minh độ mượt của màn hình vật lý hay an toàn bộ nhớ khi chơi lâu.

**Điều kiện đạt:** phím vật lý và toàn bộ luồng đạt, phép đo trên thiết bị thật đạt mục tiêu, không còn sai khác chưa giải quyết làm trò chơi khó hiểu hoặc khó chịu. Nếu sửa chữa làm thay đổi C dùng chung hoặc tài nguyên, phải build lại Wasm và firmware, kiểm thử lại cảnh Demo bị ảnh hưởng, rồi kiểm thử lại thiết bị thật; không được chỉ dựa vào kết quả trang web để đóng mục thất bại trên thiết bị thật.

## Lưu hồ sơ bàn giao

Mỗi bản ứng viên giữ một bản ghi ngắn:

| Trường | Bằng chứng bắt buộc |
| --- | --- |
| Danh tính phiên bản | Số commit, hàm băm manifest/mã nguồn Wasm, hàm băm firmware và tài nguyên, phiên bản bo mạch, cách cài đặt |
| Demo | Bảng tình huống, kết quả cảnh có kiểm soát, bản ghi chơi không gợi ý, bằng chứng hình/hoạt ảnh, nhất quán C/Wasm gốc |
| Build | Kết quả kiểm tra tĩnh/máy chủ, firmware và bố cục đã cấu hình |
| Thiết bị thật | Bằng chứng phiên bản đã cài, chơi trọn vòng và ca biên bằng phím vật lý, lấy mẫu hiệu năng/bộ nhớ, log hoặc ảnh đã làm sạch |
| Kết luận | Build, Host tests, Demo, Device tests đánh dấu riêng `PASS`, `FAIL` hoặc `NOT RUN`; người phụ trách, ngày, các mục `Unverified` |

Thiếu bằng chứng thì đánh dấu `NOT RUN`. Đừng commit thông tin danh tính thiết bị hoặc dữ liệu cổng nối tiếp chưa làm sạch vào kho mã. Khi cửa ải bắt buộc là `FAIL` hoặc `NOT RUN`, không đánh dấu là có thể phát hành.

## Danh sách kiểm tra lệnh và bàn giao

Mỗi trò chơi cần tự cung cấp lệnh build Wasm, kiểm tra sản phẩm hết hạn, kiểm thử nhất quán và xem trước HTTP, và chạy chúng trước khi nghiệm thu trên trình duyệt. Khi bản ứng viên đã sẵn sàng, dùng kiểm tra kho mã sẵn có tại thư mục gốc dự án:

```bash
./tools/validate.sh --static
# Kích hoạt môi trường ESP-IDF yêu cầu trước khi chạy kiểm tra đầy đủ.
./tools/validate.sh
```

Trước khi giao cho người kiểm thử thiết bị thật, hãy cung cấp địa chỉ/lệnh khởi chạy Demo, bảng tình huống và kết luận nghiệm thu Demo, định danh chính xác firmware đã kiểm chứng, phương án cài đặt/giữ dữ liệu, kế hoạch đo trên thiết bị thật. Kiểm tra bo mạch áp dụng được xem tại [hướng dẫn phần cứng](../../hardware-design/AI_HARDWARE_DEVELOPMENT_GUIDE.vi.md). Ghi nhận riêng kết quả Demo trên web, build firmware và nghiệm thu thiết bị thật.
