[English](/docs/README.md) · **Tiếng Việt**

<h1 align="center">FoloToy AI PASSPORT</h1>

<p align="center">
  <picture>
    <source media="(prefers-color-scheme: dark)" srcset="/assets/images/logo-wordmark-dark.png">
    <img src="/assets/images/logo-wordmark.png" alt="FoloToy wordmark" width="128">
  </picture>
</p>

<p align="center">
  <strong>Đeo lên, nạp firmware, biến nó thành bất cứ thứ gì bạn muốn.</strong><br>
  Đơn giản và mở, ai cũng có thể chế tạo.
</p>

<p align="center">
  <a href="/docs/README.vi.md"><img src="https://img.shields.io/badge/Open-firmware-14b8a6?style=flat-square" alt="Firmware mở"></a>
  <a href="/docs/README.vi.md"><img src="https://img.shields.io/badge/Wearable-AI-2563eb?style=flat-square" alt="AI đeo được"></a>
  <a href="/docs/development/ai-guide.vi.md"><img src="https://img.shields.io/badge/Built-for_makers-f97316?style=flat-square" alt="Dành cho người sáng tạo"></a>
  <a href="/LICENSE"><img src="https://img.shields.io/badge/License-MIT-64748b?style=flat-square" alt="Giấy phép MIT"></a>
</p>

<p align="center">
  <a href="https://ai-passport.folotoy.cn/">Trang sản phẩm</a> ·
  <a href="#用一句需求开始开发">Bắt đầu phát triển</a> ·
  <a href="/docs/reference/README.vi.md">Dự án cộng đồng</a> ·
  <a href="#文档索引">Tài liệu phát triển</a>
</p>

---

**FoloToy AI Passport** là nền tảng AI đeo được mở, ai cũng có thể tự tay cải tạo và sáng tạo tự do.
Bắt đầu từ một ý tưởng đơn giản, tạo nên trải nghiệm của riêng bạn—dù là một người bạn đồng hành, một công cụ nhỏ, một trò chơi, hay bất kỳ ý tưởng mới nào.

<p align="center">
  <img src="/assets/images/home.jpg" alt="Thiết bị đeo FoloToy AI Passport được hiển thị từ mặt trước, mặt bên và mặt sau." width="100%">
</p>

| Mở và tự do cải tạo | Ai cũng bắt đầu được | Tạo cách chơi riêng |
| --- | --- | --- |
| Firmware mở và các ví dụ có thể tái sử dụng, để dành không gian cho sự sáng tạo của bạn. | Bắt đầu từ một ý tưởng đơn giản, làm theo hướng dẫn rõ ràng để biến nó thành hiện thực. | Tạo người bạn đồng hành, công cụ nhỏ, trò chơi, hay bất cứ thứ gì bạn nghĩ ra. |

## Tìm điểm bắt đầu của bạn

| Tôi muốn… | Bắt đầu từ đây |
| --- | --- |
| Sử dụng thiết bị, trải nghiệm cách chơi chính thức | [Bắt đầu nhanh](https://ai-passport.folotoy.cn/guides/getting-started/) · [Cách chơi chính thức](https://ai-passport.folotoy.cn/plays/) |
| Để AI phát triển ứng dụng tùy chỉnh | [Quy định cho Agent](/AGENTS.vi.md) · [Hướng dẫn phát triển với AI](/docs/development/ai-guide.vi.md) · [Kỹ năng bắt buộc](/skills/README.vi.md) |
| Chuẩn bị môi trường, biên dịch firmware | [Chuẩn bị môi trường](/docs/development/engineering/environment-setup.vi.md) · [Biên dịch và kiểm thử](/docs/development/engineering/build-and-test.vi.md) |
| Tìm hiểu phần cứng, tham gia đóng góp | [Hướng dẫn phần cứng](/docs/hardware-design/AI_HARDWARE_DEVELOPMENT_GUIDE.vi.md) · [Hướng dẫn đóng góp](/.github/CONTRIBUTING.vi.md) |

> [!IMPORTANT]
> `main` là **baseline kiểm thử phần cứng** tối giản có thể chạy được, không phải ứng dụng hoàn chỉnh.
> Ứng dụng phái sinh bắt buộc phải thiết kế lại UI, không được dùng lại menu kiểm thử và màn hình demo hiện tại;
> API của BSP và logic không liên quan giao diện vẫn có thể tái sử dụng.

## Bắt đầu phát triển từ một câu yêu cầu

1. Mở kho mã trong công cụ lập trình AI của bạn và để nó đọc [`AGENTS.md`](/AGENTS.md) trước.
2. Để AI tự kiểm tra, cài đặt [năm kỹ năng bắt buộc](/skills/README.vi.md), và lấy các quyền cần thiết theo yêu cầu của môi trường hiện tại.
3. Mô tả ứng dụng bạn muốn làm, tạo nhánh `feature/*` mới từ `main` rồi bắt đầu phát triển.

Sao chép đoạn gợi ý này và thay bằng ý tưởng của bạn:

```text
Hãy phát triển cho FoloToy AI Passport một ứng dụng điểm danh thói quen ngoại tuyến.
Dùng ba nút vật lý và màn hình 240×320, lưu bản ghi trong bộ nhớ không mất khi tắt nguồn.
Bắt đầu từ `main`, tạo nhánh `feature/*` và phát triển trên nhánh đó.
Tuân thủ AGENTS.md và docs/hardware-design/AI_HARDWARE_DEVELOPMENT_GUIDE.md.
Trước hết hãy tìm các nhánh demo liên quan và hồ sơ ứng dụng trong docs/reference/.
Đặt logic phần cứng trong components/bsp, logic ứng dụng trong main.
Hoàn thành bản triển khai chạy được và kiểm thử; báo cáo riêng kết quả biên dịch, các hạng mục chưa chạy trên thiết bị thật và phương pháp nghiệm thu từng mục.
Bắt buộc phải thiết kế lại UI ứng dụng, không được dùng menu kiểm thử và màn hình demo hiện tại.
```

Trước khi bắt đầu, hãy xem các ứng dụng và kinh nghiệm phát triển đã có trong [`docs/reference/`](/docs/reference/README.vi.md),
rồi kết hợp với các nhánh demo liên quan để xác định những gì có thể tham khảo và tái sử dụng.

<details>
<summary><strong>Mô tả yêu cầu rõ ràng hơn</strong> — màn hình, nút bấm, dữ liệu và nghiệm thu</summary>

Yêu cầu càng cụ thể, AI càng dễ triển khai đúng ngay từ đầu. Nên nói rõ:

- Luồng người dùng: mỗi màn hình hiển thị gì, ba nút bấm nhấn ngắn, nhấn đôi, nhấn giữ lần lượt làm gì;
- Trạng thái và dữ liệu: có tính giờ, lưu khi mất điện, kết nối mạng, ghi âm hay giao tiếp với máy tính không;
- Mục tiêu trải nghiệm: phông chữ, màu sắc, hoạt ảnh, âm thanh, thời gian phản hồi và trạng thái lỗi;
- Ràng buộc: điều hướng và thiết kế nút của ứng dụng, các phụ thuộc được phép và phạm vi sử dụng Flash／dữ liệu; menu kiểm thử baseline không được dùng làm phương án UI ứng dụng;
- Tiêu chí nghiệm thu: hành vi nào phải kiểm thử tự động, hành vi nào phải quan sát trên phần cứng thật.

Nếu yêu cầu chưa nêu đủ chi tiết, AI có thể dùng các giá trị mặc định thận trọng trong phạm vi không thay đổi định hướng sản phẩm, nhưng phải liệt kê các giả định đó khi bàn giao. Các quyết định liên quan đến đi dây mới, an toàn nguồn điện, phiên bản phần cứng hoặc định dạng dữ liệu không thể khôi phục phải được xác nhận trước.

</details>

> [!NOTE]
> Biên dịch thành công không đồng nghĩa với kiểm chứng phần cứng thành công. Sau khi hoàn thành cần nghiệm thu trên thiết bị thật, việc nạp firmware cần được người dùng đồng ý.
> Firmware bàn giao phải là tệp `full.bin` hợp nhất đã được xác minh, có thể nạp từ `0x0`.
> Không cần sao lưu firmware gốc của thiết bị, nhưng việc nạp hợp nhất có thể đặt lại dữ liệu đã lưu, xem [hướng dẫn nạp](</docs/development/engineering/firmware-layout.vi.md#烧录与已存数据>).

## Nhánh demo là ví dụ thiết kế, không phải chồng chất tính năng

Mỗi nhánh `demo/*` đều phát triển từ baseline thành một ứng dụng độc lập. Giá trị của chúng là trình bày cách giải quyết những vấn đề cụ thể; ứng dụng mới thường nên tách nhánh từ `main`, tham khảo theo nhu cầu, chứ không nên hợp nhất nhiều demo nguyên khối.

Menu trên `main` và các trang `demo_*.c` chỉ là giao diện kiểm thử năng lực phần cứng, không phải UI ứng dụng. Mọi ứng dụng phái sinh đều phải thiết kế lại và triển khai trang cũng như luồng tương tác, không được dùng menu kiểm thử, trang hoặc vỏ giao diện hiện tại; đổi tên, đổi màu không được tính là đạt yêu cầu. API của BSP, các widget LVGL thông thường, mô hình vòng đời và logic độc lập vẫn có thể tái sử dụng. Xem chi tiết tại [quy tắc bắt buộc thiết kế lại UI](/docs/development/ai-guide.vi.md#二次开发-ui-强制重新设计); việc bảo trì chính demo kiểm thử phần cứng baseline là một loại nhiệm vụ khác.

| Nhánh | Ứng dụng trình bày | Mô hình đáng tái sử dụng |
| --- | --- | --- |
| `demo/stopwatch` | Đồng hồ bấm giờ | Ứng dụng tính giờ tối giản, tách logic thuần khỏi LVGL, kiểm thử logic trên máy chủ |
| `demo/cat-themed-pomodoro-timer` | Đồng hồ Pomodoro nuôi mèo | Đồng hồ đơn điệu, tạm dừng/tiếp tục, lưu trữ NVS, PRD và mô hình trạng thái khá đầy đủ |
| `demo/rock-paper-scissors` | Oẳn tù tì | Tài nguyên ảnh RGB565, script sinh tài nguyên, cân nhắc tài nguyên Flash |
| `demo/tetris-game` | Tetris ba nút | Vòng lặp trò chơi thời gian thực, đầu vào `PRESS` độ trễ thấp, làm mới cục bộ, mô hình trò chơi thuần, âm thanh và tương tác micro |
| `demo/claude-buddy-port` | Người bạn đồng hành AI cho máy tính | Thay menu demo bằng ứng dụng hoàn chỉnh, BLE mã hóa, phân tích giao thức, quy giản trạng thái, giao tiếp tác vụ và kiểm thử máy chủ khá đầy đủ |

<details>
<summary><strong>Xem demo và tạo nhánh ứng dụng</strong></summary>

Xem demo mà không chuyển vùng làm việc hiện tại:

```bash
git branch -r --list 'origin/demo/*'
git diff main...origin/demo/tetris-game -- main components tests
git show origin/demo/tetris-game:main/demo_tetris.c
```

Bắt đầu ứng dụng mới. Kho mã này lưu nhiều dự án độc lập trên cùng một baseline: sau khi bắt đầu từ `main`, hãy tạo nhánh `feature/*` và phát triển trên nhánh đó, **không** phát triển trực tiếp trên `main`. Nhánh cuối cùng của mỗi dự án đều là `feature/*` (như `feature/my-passport-app`), để `main` luôn là baseline thượng nguồn sạch sẽ và các dự án không đan xen lẫn nhau.

```bash
git switch main
git switch -c feature/my-passport-app
```

Các nhánh demo có thể thay đổi cùng một menu, cấu hình hoặc trình điều khiển theo những cách khác nhau. Nên hiểu rõ khác biệt trước, rồi mới trích xuất mô hình trạng thái, đường ống tài nguyên hoặc mô hình đồng thời; không thể chỉ vì mã từng xuất hiện trong nhánh demo mà coi đó là bảo đảm BSP của `main` hiện tại.

</details>

## Hợp đồng năng lực phần cứng

**ESP32-C3 · 8 MB Flash · không có PSRAM · màn hình 240 × 320 · ba nút vật lý**

Phân vùng mặc định chỉ gồm **NVS, dữ liệu PHY và một ứng dụng factory duy nhất chiếm phần Flash còn lại**.
Firmware người dùng có thể điều chỉnh thành bố cục 8 MB hợp lệ khác tùy nhu cầu, xem [bố cục firmware](development/engineering/firmware-layout.vi.md).

<details>
<summary><strong>Mở bảng năng lực đầy đủ</strong> — giao diện, giới hạn và chi tiết triển khai</summary>

Bảng dưới đây mô tả năng lực ứng dụng mà `main` hiện tại đã cung cấp, chứ không phải toàn bộ năng lực có thể có trong datasheet chip.

| Năng lực | Triển khai đã xác nhận | Giao diện ứng dụng | Giới hạn bắt buộc tuân thủ |
| --- | --- | --- | --- |
| Hiển thị | ST7789P3, 240 × 320, dọc RGB565, SPI2 40 MHz; đèn nền LEDC | `bsp_display_*`, `bsp_lvgl_*` | ESP32-C3 không có PSRAM; hiện tại dùng một bộ đệm DMA nhỏ; BSP không công khai giao diện LCD MISO, cảm ứng hay TE |
| Đầu vào | Ba nút `UP` / `DOWN` / `OK`, dùng chung mạch phân áp điện trở trên GPIO0 | `bsp_button_init()`, `bsp_button_read_mv()` | Callback chạy trong tác vụ của thành phần nút, không được chặn; không được tạo thêm unit ADC1 thứ hai |
| Âm thanh | ES8311, PCM song công trên I2S0, hỗ trợ phát, ghi âm micro và tạm dừng/khôi phục phần mềm | `bsp_audio_*` | Đọc/ghi PCM là lời gọi chặn, nên đặt trong tác vụ công việc; phải dừng I/O PCM trước khi codec ngủ; chuyển định dạng phải giữ quy trình close/open trong BSP |
| Chuyển động | Gia tốc kế và con quay hồi chuyển QMI8658A trên bản Motion | [`bsp_motion_*`](../components/bsp/include/bsp_motion.h) | Do một tác vụ công việc khởi tạo theo nhu cầu; xác nhận có mẫu mới liên tục trước khi bật điều khiển chuyển động. Bản tiêu chuẩn không có chip này. |
| Pin | Đọc SOC và điện áp của CW2017 | `bsp_battery_*` | Là năng lực có thể bỏ qua; độ chính xác phụ thuộc vào cell và profile, không thể tương đương với kết quả đã hiệu chuẩn |
| Wi-Fi | Demo quét STA 2.4 GHz theo nhu cầu | `main/demo_wifi.c` | Chỉ quét; không kết nối, không lưu thông tin xác thực, không kiểm chứng ăng-ten/hiệu năng vô tuyến |
| Bluetooth LE | Quảng bá NimBLE không kết nối được với tên `FoloPassport`, theo nhu cầu | `main/demo_ble.c` | ESP32-C3 không hỗ trợ Bluetooth Classic; phạm vi vô tuyến, đồng tồn tại và mức tiêu thụ công suất cần đo thực tế |
| Tiết kiệm điện | Ngủ nông hai giây và ngủ sâu năm giây, đều đánh thức bằng bộ định thời RTC | `main/demo_low_power.c` | Cả hai chế độ đều buộc tạm dừng ES8311 và đọc lại để kiểm tra; ngủ nông khôi phục âm thanh, còn ngủ sâu trước tiên tạm dừng CW2017, giải phóng chân I2S/I2C dùng chung, ngủ và giữ chân LCD, khi đánh thức thì khởi động lại ứng dụng; demo hiện tại chỉ cung cấp đánh thức bằng bộ định thời RTC |
| Bus dùng chung | ES8311, CW2017 và QMI8658A tùy chọn dùng chung I2C0 | `bsp_i2c_*` | Tất cả thiết bị đều tái sử dụng bus do BSP sở hữu; không được tạo thêm bus cùng cổng để quét hay cho thiết bị mới |
| Nhật ký và nạp firmware | USB Serial/JTAG gốc của ESP32-C3 | ESP-IDF console | GPIO18/19 dành riêng cho USB; UART0 mặc định TX GPIO21 xung đột với đèn nền |

Mọi chân, địa chỉ, tham số panel và ngưỡng điện áp nút chỉ được định nghĩa trong [`components/bsp/include/bsp_pins.h`](/components/bsp/include/bsp_pins.h). Mã ứng dụng không được sao chép các hằng số này. Xem [Hướng dẫn phát triển phần cứng AI](/docs/hardware-design/AI_HARDWARE_DEVELOPMENT_GUIDE.vi.md) để biết bảng chân đầy đủ, khởi tạo panel, ngưỡng ADC, quy tắc địa chỉ I2C, xung nhịp âm thanh và thông tin bộ nhớ.

Ứng dụng cũng có thể sử dụng bộ định thời, tác vụ FreeRTOS và Flash/NVS nội bộ do ESP-IDF cung cấp; nhánh Pomodoro có ví dụ về NVS. Wi-Fi và Bluetooth LE vẫn là dịch vụ ứng dụng của ESP-IDF chứ không phải API của BSP: trang menu của chúng chỉ khởi tạo stack tương ứng khi mở và giải phóng khi thoát. `demo/claude-buddy-port` vẫn là tài liệu tham khảo đầy đủ hơn về kiến trúc ứng dụng BLE, không thể thay thế việc đo thực tế ăng-ten, hiệu năng vô tuyến, mức tiêu thụ công suất và hành vi đồng tồn tại của bo mạch hiện tại.

### Những hạng mục không thuộc hợp đồng năng lực hiện tại

Năng lực firmware công khai chỉ giới hạn ở các giao diện trong bảng trên, không được chỉ dựa vào năng lực chip ESP32-C3 để suy ra các giao diện khác trên bo mạch. Giao diện phần cứng mới phải có định nghĩa BSP rõ ràng và tiêu chí nghiệm thu trên thiết bị thật.

</details>

## Cấu trúc dự án

Hỗ trợ bo mạch đặt trong `components/bsp`; trang ứng dụng, trạng thái và tác vụ đặt trong `main`.
Khi phát triển firmware tùy chỉnh hãy tiếp tục giữ ranh giới này.

<details>
<summary><strong>Mở mô tả thư mục kho mã</strong></summary>

```text
components/bsp/include/  API công khai của BSP và sự thật phần cứng trong bsp_pins.h
components/bsp/src/      Triển khai hiển thị, nút bấm, âm thanh, pin, I2C dùng chung
main/                    Menu tối giản, UI LVGL và các trang demo phần cứng độc lập
tests/                   Mã kiểm thử logic nhẹ chạy được không cần phần cứng
tools/                   Script kiểm chứng và xác minh firmware dùng chung cho cục bộ và CI
docs/                    Tài liệu dự án, ghi chép thay đổi, quy chuẩn kỹ thuật/cộng tác và tham khảo thiết kế
.github/                 Tài liệu cộng đồng GitHub, mẫu PR, Issue Form và quy trình CI
sdkconfig.defaults       Cấu hình mặc định ESP32-C3, USB console, Flash, LVGL
partitions.csv           Phân vùng mặc định tối giản: NVS, dữ liệu PHY và một ứng dụng factory
dependencies.lock        Kết quả phân giải ESP-IDF Managed Component có thể tái lập
AGENTS.md / AGENTS.vi.md  Điểm vào bắt buộc cho AI agent (tiếng Anh / tiếng Việt)
LICENSE                  Giấy phép của kho mã
```

</details>

## Danh mục tài liệu

Tài liệu kỹ thuật và cộng tác định nghĩa quy tắc phát triển; demo và hồ sơ cung cấp tư liệu tham khảo. Chỉ cần chọn điểm vào phù hợp với nhiệm vụ hiện tại.

| Điểm vào | Bạn có thể tìm thấy |
| --- | --- |
| [Hướng dẫn phát triển](/docs/development/README.vi.md) | Quy trình AI, quy chuẩn kỹ thuật, CI và quy trình phát hành |
| [Kỹ năng AI](/skills/README.vi.md) | Phát triển, chuẩn bị môi trường, biên dịch, kiểm thử trên thiết bị thật và chẩn đoán sự cố |
| [Tài liệu phần cứng](/docs/hardware-design/README.vi.md) | Sự thật về bo mạch, ranh giới giao diện, danh sách kiểm tra nghiệm thu và xử lý sự cố |
| [Phông chữ tiếng Trung](/docs/development/engineering/lvgl-chinese-fonts.vi.md) | Độ phủ glyph, chọn phông chữ cho widget và xử lý chữ trắng/trống |
| [Cấu hình Wi-Fi](/docs/development/engineering/wifi-provisioning.vi.md) | Tham khảo triển khai cấu hình qua Bluetooth và tiểu trình đồng hành |
| [Dự án cộng đồng và kinh nghiệm](/docs/reference/README.vi.md) | Hồ sơ ứng dụng và kiến thức có thể tái sử dụng trong `docs/reference/<username>/` |
| [Tham gia đóng góp](/docs/contribution/README.vi.md) | Quy ước về tài liệu, commit và Pull Request |
| [Tài nguyên thương hiệu](/docs/brand/README.vi.md) | Tham khảo hình ảnh sản phẩm và [ngôn ngữ thương hiệu](/docs/brand/brand-and-product.vi.md) |
| [Hướng dẫn Fork](/docs/fork-guide.vi.md) · [Lịch sử cập nhật](/docs/CHANGELOG.vi.md) | Quy trình hạ nguồn và lịch sử phiên bản |

---

[Đóng góp](/.github/CONTRIBUTING.vi.md) · [Nhận trợ giúp](/.github/SUPPORT.vi.md) · [Quy tắc ứng xử](/.github/CODE_OF_CONDUCT.vi.md) · [Bảo mật](/.github/SECURITY.vi.md) · [Giấy phép MIT](/LICENSE)

Trợ lý AI hãy bắt đầu từ [`AGENTS.md`](/AGENTS.md), rồi đọc tài liệu liên quan theo định tuyến nhiệm vụ.
