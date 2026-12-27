<p align="right">
  <strong>Tiếng Việt</strong> · <a href="ai-guide.md">English</a>
</p>

# Hướng dẫn phát triển cho AI Agent (AI Agent Development Guide)

> Định vị: dành cho trợ lý lập trình AI (Claude Code / Codex / Cursor / Cline, v.v.), lập trình viên con người có thể bỏ qua.
> Tài liệu này trình bày tập trung "AI làm việc trong kho mã này như thế nào". Mọi nhiệm vụ chỉ bắt buộc đọc `AGENTS.vi.md` trước; khi liên quan phát triển mã thì đọc thêm tài liệu này, và nạp các hướng dẫn phần cứng hoặc kỹ thuật liên quan theo định tuyến.

## 1. Trước khi bắt đầu phát triển: thiết lập ngữ cảnh

Trước khi bắt đầu phát triển, thiết lập ngữ cảnh theo thứ tự sau:

1. Đọc `AGENTS.vi.md`, chỉ nạp các tài liệu cần cho thay đổi hiện tại theo định tuyến nhiệm vụ; không mặc định đọc toàn bộ README hay toàn bộ hướng dẫn phần cứng.
2. Chạy `git status --short --branch`, giữ nguyên các thay đổi sẵn có của người dùng. Theo [AGENTS.vi.md](../../AGENTS.vi.md#必需-ai-技能) xác nhận năm kỹ năng bắt buộc đã sẵn có; nếu thiếu thì AI tự chọn cách cài đặt và hoàn tất, không giao việc chuẩn bị cài đặt cho người dùng.
3. Đọc `components/bsp/include/*.h` và bản cài đặt mà yêu cầu sẽ chạm tới, không đoán hành vi của bo mạch này theo cấu hình phổ biến của chip hay bo phát triển.
4. Dùng `git branch -r --list 'origin/demo/*'` tìm ví dụ gần với yêu cầu, chỉ tái sử dụng thiết kế liên quan, không mặc định gộp toàn bộ nhánh ví dụ.
5. Chia yêu cầu thành đầu vào, đầu ra, trạng thái, tác vụ đồng thời, lưu bền, ngân sách bộ nhớ và suy giảm khi lỗi, rồi mới quyết định sửa `main` hay mở rộng `components/bsp`.
6. Trong lúc lặp chạy kiểm thử nhỏ nhất liên quan, trước bàn giao chạy `./tools/validate.sh`; mọi kết luận phụ thuộc màn hình, nút bấm, âm thanh, pin hoặc thời điểm đều giữ hạng mục nghiệm thu trên thiết bị thật.

## 2. Thứ tự ưu tiên nguồn sự thật (Source-of-truth priority)

Khi có xung đột, dùng thứ tự ưu tiên sau:

```text
Thông số sản phẩm / đo thực tế
    > components/bsp/include/bsp_pins.h
    > Header và bản cài đặt công khai của BSP
    > docs/hardware-design/AI_HARDWARE_DEVELOPMENT_GUIDE.md
    > README và ứng dụng mẫu
```

Khi phiên bản bo mạch, dây nối, cực tính, thanh ghi hoặc phân bổ GPIO cần cho nhiệm vụ không được định nghĩa trong các nguồn này, hỏi thẳng người dùng, không được lấy thông số của bo ESP32-C3 khác để bù vào câu trả lời.

## 3. Ranh giới giữa ứng dụng và BSP

```text
Natural-language requirement
  └─ main/                         Pages, state machines, animation, app tasks, assets
      └─ components/bsp/include/  Stable board-level APIs
          └─ components/bsp/src/  GPIO, buses, devices, and driver details
              └─ bsp_pins.h       Single source of truth for pins and hardware parameters
```

Khi bảo trì demo kiểm thử phần cứng gốc và thêm trang kiểm thử, tạo `main/demo_<feature>.c`, cài đặt các giao diện `enter`, `exit`, `key`, rồi sửa đồng bộ:

- Khai báo trong `main/demo.h`;
- File nguồn trong `main/CMakeLists.txt`;
- Đăng ký trong `DEMOS[]` của `main/main.c`;
- Nếu có ngoại vi tùy chọn mới, thêm trạng thái khởi tạo và suy giảm khi lỗi của menu.

Cách đăng ký trên chỉ dùng cho demo kiểm thử gốc, không phải cấu trúc giao diện mà ứng dụng phái sinh bắt buộc phải áp dụng.

Chỉ những năng lực phần cứng mà nhiều ứng dụng cùng dùng mới vào `components/bsp`. API của BSP cần nêu rõ tính chặn, ngữ cảnh luồng, quyền sở hữu bộ nhớ, giá trị lỗi và thứ tự khởi tạo; chân hoặc địa chỉ I2C chỉ được thêm vào `bsp_pins.h`.

<a id="二次开发-ui-强制重新设计"></a>
### Thiết kế lại giao diện bắt buộc cho ứng dụng phái sinh

Mọi ứng dụng phái sinh đều phải xoay quanh nhu cầu của chính nó, thiết kế lại và triển khai
trang, bố cục, trình bày trực quan, luồng điều hướng và tương tác nút bấm. Đây là yêu cầu bàn giao,
không phải gợi ý giao diện mặc định.

- Không được dùng menu kiểm thử `main` gốc, các trang kiểm thử `demo_*.c` hoặc vỏ giao diện
  demo `ui_pixel` hiện có làm giao diện ứng dụng, cũng không được sao chép sang file đổi tên rồi tiếp tục dùng. Chỉ đổi chữ, đổi màu,
  ẩn lối vào kiểm thử, hay thêm trang chức năng lên vỏ kiểm thử cũ đều không được tính là hoàn thành thiết kế lại.
- Có thể tái sử dụng trình điều khiển/API của BSP, widget LVGL thông thường, logic độc lập, và các mẫu
  vòng đời/đồng thời phù hợp. Thiết kế lại giao diện không yêu cầu viết lại trình điều khiển, cũng không cấm phong cách hình ảnh thông dụng như pixel art.
- Trước khi tuyên bố hoàn thành triển khai giao diện, kiểm tra luồng khởi động và điều hướng, xác nhận
  vào đúng các trang ứng dụng đã thiết kế lại, và mô tả trong bàn giao các trang mới và tương tác nút bấm. Dù biên dịch
  thành công, dùng lại giao diện kiểm thử vẫn là chưa hoàn thành;
  hiển thị thực tế trên màn hình phải ghi nhận riêng kết quả kiểm chứng trên thiết bị thật.

Chỉ khi nhiệm vụ chính là bảo trì demo kiểm thử phần cứng gốc mới được giữ giao diện kiểm thử của nó; điều này không thuộc ứng dụng
phái sinh. Quy tắc này không yêu cầu xóa demo tham chiếu khỏi kho mã gốc.

## 4. Các quy tắc runtime bất khả xâm phạm (Runtime invariants)

- LVGL không an toàn đa luồng; ngữ cảnh ngoài LVGL thao tác đối tượng `lv_*` phải giữ `bsp_lvgl_lock()`.
- Callback nút bấm chỉ phát sự kiện gọn nhẹ; ghi âm, phát lại, lưu trữ và các thao tác chậm khác đưa vào tác vụ công việc.
- Khi trang thoát, trước tiên dừng tác vụ hay bộ định hẹn giờ có thể truy cập giao diện, rồi xóa screen và đặt con trỏ đối tượng về rỗng.
- Khi bảo trì demo gốc, trừ khi nhiệm vụ sửa rõ ràng tương tác, hãy giữ điều hướng `UP`/`DOWN` trong menu, nhấn `OK` để vào, nhấn giữ `OK` trong trang để quay lại. Ứng dụng phái sinh theo quy tắc thiết kế lại giao diện bắt buộc ở trên tự định nghĩa nút bấm và điều hướng.
- Chỉ các trang kiểm chứng phần cứng còn nằm trong demo gốc mới dùng `ui_pixel_screen_create()` / `ui_pixel_panel_create()` để giữ hình ảnh nhất quán của demo đó; không được mang vỏ kiểm thử vào ứng dụng phái sinh.
- Mặc định hiển thị thông tin pin ở góc trên bên phải giao diện người dùng (đọc `bsp_battery_soc()`), trừ khi lập trình viên chỉ định vị trí khác hoặc nói rõ là không cần. Khi giá trị đọc là `-1` (không khả dụng) thì suy giảm êm. Tránh che nội dung của chính ứng dụng; khi bảo trì demo gốc còn phải tránh trang trí đám mây (`add_cloud`, khoảng `x≈188, y≈8`).
- Ảnh mới, phông chữ, ngăn xếp mạng, bộ đệm âm thanh, buffer LVGL hoặc ngăn xếp tác vụ đều phải đánh giá RAM nội; tổng heap trống đủ không có nghĩa là có khối liền mạch đủ lớn.
- Hiển thị tiếng Trung là công việc tích hợp phông chữ, không chỉ là dịch chuỗi. Khi sửa văn bản, phông chữ, cỡ chữ, chủ đề hoặc nội dung động, phải thực hiện [danh sách kiểm tra phông chữ tiếng Trung](engineering/coding-conventions.vi.md#中文字体与缺字排查); không được che ô ký tự thiếu để giả vờ đã sửa lỗi hiển thị.
- Các máy trạng thái, giao thức, bộ đếm thời gian và tính toán bố cục có thể kiểm thử phải tách khỏi ESP-IDF/LVGL, ưu tiên thêm vào kiểm thử logic trên máy chủ.

## 5. Đặt tài nguyên (Material placement)

Khi lập trình viên gửi tài nguyên tái sử dụng qua bạn (ảnh, phông chữ, âm thanh hoặc tài nguyên kỹ thuật tương tự), mặc định lưu vào [`assets/`](../../assets/README.vi.md) ở thư mục gốc kho mã để phục vụ phát triển và tái sử dụng sau này. Đặt vào thư mục con tương ứng (`assets/images/`, `assets/fonts/`, `assets/music/`), và ghi vào [README của `assets/`](../../assets/README.vi.md) đường dẫn, quy tắc đặt tên, cách tích hợp và nguồn/giấy phép. Tài nguyên nhị phân không được để lẫn với tài liệu Markdown. Hồ sơ ứng dụng dạng văn bản thuần (metadata bìa, hướng dẫn, tóm tắt) đặt tại `docs/reference/<username>/<app-name>/` tương đối so với thư mục gốc kho mã, mục kinh nghiệm đặt tại `docs/reference/<username>/`. Các ghi nhận này không đặt vào `assets/`, và không commit ảnh bìa vào hồ sơ. Tài nguyên tái sử dụng vẫn mặc định đặt ở `assets/`, trừ khi lập trình viên chỉ định rõ vị trí khác.

## 6. Định dạng nghiệm thu và bàn giao

`./tools/validate.sh` là cổng tự động đầy đủ, nhưng không phải nghiệm thu phần cứng. Bàn giao cuối cùng của agent phải phân biệt rõ:

```text
Build: PASS / FAIL / NOT RUN
Host tests: PASS / FAIL / NOT RUN
Device tests: PASS / FAIL / NOT RUN
Unverified: các mục còn cần xác nhận trên bo mạch, thiết bị đo hoặc từ người dùng
```

Ma trận nghiệm thu trên bo theo loại thay đổi (chân, LCD, ADC, codec, I2C, DMA, v.v.) xem tại [Hướng dẫn phát triển phần cứng AI §Xây dựng và kiểm chứng](../hardware-design/AI_HARDWARE_DEVELOPMENT_GUIDE.vi.md#构建与验证), tài liệu này không lặp lại toàn bộ danh sách nghiệm thu. Kết quả trên thiết bị thật phải ghi nhận tách khỏi "biên dịch thành công".

<a id="主动询问真机测试"></a>
### Chủ động hỏi về kiểm thử trên thiết bị thật

Sau mỗi lần hoàn tất triển khai tính năng firmware hoặc sửa lỗi mà người dùng yêu cầu, và chạy kiểm chứng tương ứng,
phải chủ động hỏi người dùng có muốn nạp firmware lần này vào thiết bị để kiểm thử hay không. Yêu cầu này áp dụng cho mọi vòng
phát triển hoàn chỉnh, không chỉ cho lúc phát hành dự án; khi bàn giao không được chỉ đưa ra kết quả biên dịch hoặc đường dẫn firmware. Ví dụ:

> Yêu cầu lần này đã được triển khai đầy đủ, bạn có muốn nạp firmware đã kiểm chứng vào thiết bị để kiểm thử ngay bây giờ không?

1. Khi môi trường hiện tại có khả năng truy cập thiết bị, ở giai đoạn bàn giao chỉ đọc kiểm tra thiết bị USB/cổng nối tiếp. Không được chỉ vì
   thiết bị đã kết nối mà mở hoặc đặt lại cổng nối tiếp bất kỳ, càng không được tự động nạp firmware. Nếu có nhiều thiết bị ứng viên,
   hoặc không xác định được mục tiêu, trước tiên hỏi người dùng xác nhận thiết bị và cổng cần kiểm thử.
2. Khi chưa phát hiện thiết bị, nhắc rõ:

   > Tạm thời chưa phát hiện thiết bị. Hãy bật nguồn thiết bị trước, rồi dùng cáp hỗ trợ truyền dữ liệu (không phải
   > cáp chỉ sạc) cắm vào cổng USB của máy tính. Kết nối xong hãy báo tôi, tôi sẽ kiểm tra lại.

   Kiểm tra lại sau khi người dùng kết nối. Nếu môi trường hiện tại không truy cập được thiết bị USB trên máy tính của người dùng, hãy nêu rõ
   giới hạn truy cập, không được nói là thiết bị chưa kết nối; thay vào đó hướng dẫn người dùng tự kiểm tra, nạp trên máy của họ và phản hồi
   kết quả kiểm thử.
3. Trước khi ghi, xác nhận thiết bị mục tiêu, firmware cụ thể đã được kiểm chứng lần này và
   [ảnh hưởng nạp/dữ liệu](engineering/firmware-layout.vi.md#烧录与已存数据),
   đồng thời nhận được đồng ý rõ ràng cho lần nạp này. Thiết bị đã kết nối, hay trước đây đã đồng ý nạp phiên bản khác, đều không tạo thành
   sự cho phép lần này. Không được lấy việc sao lưu firmware gốc của thiết bị làm điều kiện tiên quyết, cũng không mặc định được phép xóa toàn bộ
   chip.
4. Sau khi được đồng ý nạp, kiểm tra khởi động và chức năng người dùng yêu cầu theo danh sách nghiệm thu phần cứng tương ứng, khi cần nhờ người dùng
   quan sát thiết bị thật và phản hồi. Chỉ nạp thành công không thể báo cáo `Device tests: PASS`. Khi người dùng từ chối hoặc hoãn
   kiểm thử, không có thiết bị khả dụng hoặc không truy cập được thiết bị, báo cáo `Device tests: NOT RUN`, và liệt kê các mục cần kiểm chứng trong
   `Unverified`.

Các nhiệm vụ chỉ sửa tài liệu và không thay đổi firmware phải nêu rõ kiểm thử thiết bị thật không áp dụng, không được nạp
firmware không liên quan để chiều theo quy trình. Lời mời kiểm thử thiết bị thật không có nghĩa là được phép commit, push hoặc bất kỳ
[thao tác khép lại dự án](release/project-completion.vi.md) tùy chọn nào.

## 7. Tài liệu liên quan

- Lệnh build và kiểm chứng: [build-and-test.vi.md](engineering/build-and-test.vi.md)
- Quy ước mã: [coding-conventions.vi.md](engineering/coding-conventions.vi.md)
- Hướng dẫn phần cứng và ma trận nghiệm thu: [Hướng dẫn phát triển phần cứng AI](../hardware-design/AI_HARDWARE_DEVELOPMENT_GUIDE.vi.md)
- Chỉ mục toàn bộ tài liệu: [docs/README.vi.md](../README.vi.md)
