<p align="right">
  <strong>Tiếng Việt</strong> · <a href="AGENTS.md">English</a>
</p>

# Quy ước kho mã cho AI Agent

Tài liệu này là điểm vào duy nhất bắt buộc đọc đối với công việc có AI hỗ trợ trong kho mã này. Đọc các tài liệu cần thiết cho nhiệm vụ hiện tại theo bảng định tuyến bên dưới; không mặc định nạp toàn bộ README.

<a id="必需-ai-技能"></a>
## Kỹ năng AI bắt buộc

Năm kỹ năng sau là yêu cầu bắt buộc cho việc phát triển có AI hỗ trợ trong kho mã này: `passport-develop`,
`passport-setup`, `passport-build`, `passport-device-test`, `passport-debug`.
Nguồn chính thức của các kỹ năng nằm trong `skills/`.

Trước khi bắt đầu phát triển, AI phải tự kiểm tra năm kỹ năng này đã được cài đặt và dùng được trong môi trường hiện tại hay chưa. Khi thiếu, AI tự chọn cách cài đặt phù hợp với công cụ và môi trường đang dùng, hoàn tất cài đặt và tự kiểm chứng khả năng sử dụng.
Không chờ người dùng đưa thêm yêu cầu cài đặt, cũng không giao việc chọn cách cài đặt hoặc chạy lệnh cài đặt cho người dùng.
Không bắt buộc dùng một script, thư mục cài đặt hay AI client cụ thể.

Việc cài đặt phải tuân thủ yêu cầu phê duyệt quyền của môi trường, giữ lại các kỹ năng và cấu hình sẵn có của người dùng. Khi quyền hạn, xung đột hoặc giới hạn nền tảng khiến không thể cài đặt, hãy nêu rõ trở ngại, chỉ yêu cầu sự phối hợp cần thiết từ người dùng và không được báo sai là đã cài đặt thành công.
Việc năm kỹ năng đều sẵn có không có nghĩa là mọi nhiệm vụ đều phải nạp hoặc gọi tất cả các kỹ năng; chỉ dùng kỹ năng phù hợp với nhiệm vụ hiện tại. Việc nạp firmware, ghi Git và phát hành vẫn phải được cấp quyền riêng.

## Nền tảng dự án và an toàn

- Nền tảng đích: ESP32-C3, 8 MB Flash, không có PSRAM, ESP-IDF 5.5.3.
- Bảng phân vùng mặc định của kho mã giữ ở mức tối giản: chỉ gồm NVS, PHY data và một factory app duy nhất chiếm phần còn lại của 8 MB Flash. Firmware người dùng có thể chủ động điều chỉnh bố cục theo nhu cầu; sau khi sửa phải kiểm chứng kết quả và không được biến các phân vùng dành riêng cho sản phẩm thành ràng buộc bắt buộc của mẫu.
- Giữ nguyên các thay đổi sẵn có của người dùng. Trước tiên chạy `git status --short --branch`; không được ghi đè hoặc dọn dẹp các file không liên quan.
- Việc tải (nạp) firmware mới không cần sao lưu firmware đang có trên thiết bị, và không được lấy việc đọc Flash để sao lưu làm điều kiện tiên quyết. Điều này không bảo đảm giữ được dữ liệu người dùng, cũng không cấp quyền xóa toàn bộ chip; hãy theo [hướng dẫn nạp và dữ liệu](docs/development/engineering/firmware-layout.vi.md#烧录与已存数据).
- Thứ tự ưu tiên của thông tin phần cứng: thông số sản phẩm và kết quả đo thực tế → `components/bsp/include/bsp_pins.h` → header và bản cài đặt BSP → hướng dẫn phần cứng → README/demo. Khi chi tiết phần cứng cần cho nhiệm vụ không được định nghĩa trong các nguồn này, hỏi thẳng người dùng, không được đoán.
- Logic cấp bo mạch có thể tái sử dụng đặt trong `components/bsp`; trang, máy trạng thái, hoạt ảnh và tác vụ ứng dụng đặt trong `main`.
- Ứng dụng phái sinh bắt buộc phải thiết kế lại và triển khai giao diện riêng, không được dùng lại menu kiểm thử demo hiện tại, các trang hoặc vỏ giao diện; chỉ đổi tên, đổi màu hoặc thêm chức năng vào giao diện cũ không được tính là thiết kế lại. API của BSP và logic phi giao diện vẫn được tái sử dụng. Chi tiết xem [quy tắc bắt buộc thiết kế lại giao diện cho ứng dụng phái sinh](docs/development/ai-guide.vi.md#二次开发-ui-强制重新设计).
- LVGL không an toàn đa luồng. Khi truy cập đối tượng LVGL ngoài tác vụ LVGL phải giữ `bsp_lvgl_lock()`.
- Trước khi thêm văn bản tiếng Trung vào giao diện, phải tuân theo [danh sách kiểm tra phông chữ](docs/development/engineering/coding-conventions.vi.md#中文字体与缺字排查). Phông Montserrat mặc định không có glyph tiếng Trung; UTF-8 đúng và biên dịch thành công đều không chứng minh hiển thị được tiếng Trung. Phải kiểm tra độ phủ glyph, phông chữ thực tế của widget và hoàn tất nghiệm thu hiển thị trên thiết bị.
- Callback nút bấm không được chặn. Các thao tác chậm như âm thanh, lưu trữ, mạng phải đưa vào tác vụ công việc.
- Trước khi demo xóa screen, phải dừng mọi tác vụ, bộ định hẹn giờ, callback và trình xử lý sự kiện có thể truy cập giao diện của nó.
- Các máy trạng thái, giao thức, bộ đếm thời gian và tính toán bố cục có thể kiểm thử phải tách khỏi ESP-IDF/LVGL và được host test bao phủ.
- Không được commit thông tin xác thực, bí mật QR của thiết bị, khóa riêng, dữ liệu cá nhân hoặc log chưa làm sạch.
- Ngoài các README gốc, mọi tài liệu Markdown được duy trì đều phải viết tiếng Anh ở đường dẫn mặc định `.md`, tiếng Việt ở file ghép cặp `.vi.md`, hai bản phải nhất quán và giữ liên kết chuyển ngôn ngữ qua lại; quy tắc này cũng áp dụng cho `AGENTS.md` và các Markdown khác ở thư mục gốc. README gốc không bị giới hạn ngôn ngữ: `README.md` có thể dùng bất kỳ ngôn ngữ nào, số lượng bản `README.<tag>.md` tùy ý có thể cùng tồn tại; khi có nhiều bản ngôn ngữ, mọi liên kết ngôn ngữ phải trỏ tới file có thật và liên kết hai chiều.
- Phạm vi nội dung của README gốc theo mô hình nhánh: README của `main` giới thiệu các ứng dụng được lưu trữ trên các nhánh khác; nếu phát triển trực tiếp trên `main` thì giới thiệu chức năng của chính `main`. README gốc của nhánh khác chỉ giới thiệu ứng dụng của nhánh đó, không được liệt kê hay giới thiệu ứng dụng của nhánh khác.

## Nạp ngữ cảnh theo nhiệm vụ

| Nhiệm vụ | Đọc trước khi sửa |
| --- | --- |
| Mọi thay đổi mã | `docs/development/ai-guide.vi.md`, header liên quan và phần cài đặt lân cận |
| Luồng làm việc ứng dụng hoặc cấu hình kỹ năng cốt lõi | `skills/README.vi.md`; xác nhận năm kỹ năng bắt buộc đã sẵn có, rồi dùng kỹ năng khớp nhiệm vụ |
| Khởi tạo môi trường hoặc thiếu toolchain | `docs/development/engineering/environment-setup.vi.md` |
| BSP, chân, bus, màn hình, âm thanh, pin | `docs/hardware-design/AI_HARDWARE_DEVELOPMENT_GUIDE.vi.md`, `components/bsp/include/bsp_pins.h` |
| Demo hoặc menu | `main/demo.h`, `main/main.c`, bản cài đặt `main/demo_*.c` gần nhất |
| Giao diện hoặc phông chữ tiếng Trung | `docs/development/engineering/lvgl-chinese-fonts.vi.md`, tài nguyên phông chữ của ứng dụng, cấu hình và kiểu widget |
| Kết nối Wi-Fi hoặc cấu hình Bluetooth | `docs/development/engineering/wifi-provisioning.vi.md`, bản cài đặt `demo/blufi-provisioning` được dẫn chiếu |
| Build, kiểm thử, phụ thuộc, phân vùng | `docs/development/engineering/build-and-test.vi.md`, `docs/development/engineering/firmware-layout.vi.md`, `sdkconfig.defaults`, `partitions.csv` |
| CI hoặc phát hành | File tương ứng trong `docs/development/ci/CI-*.vi.md` và `.github/workflows/` |
| Hoàn tất dự án | `docs/development/release/project-completion.vi.md` (sau đó vào kỹ năng `issue-suggestions` hoặc `experience-pr`) |
| Tài liệu | `docs/contribution/doc-conventions.vi.md`, `docs/README.vi.md` |
| Commit hoặc PR | `docs/contribution/commit-and-pr.vi.md` |

Tổng quan sản phẩm và chỉ mục tài liệu xem tại `docs/README.vi.md`. Luồng phát triển AI chi tiết (thiết lập ngữ cảnh, thứ tự ưu tiên nguồn sự thật, ranh giới ứng dụng/BSP, quy tắc runtime, đặt tài nguyên, định dạng bàn giao) xem tại `docs/development/ai-guide.vi.md`. Quy trình riêng cho fork xem tại `docs/fork-guide.vi.md`, phát triển upstream thông thường không cần đọc.

## Kiểm chứng bắt buộc và định dạng bàn giao

Trong lúc lặp, chạy kiểm tra nhỏ nhất có liên quan; trước khi bàn giao chạy đủ cổng kiểm tra:

```bash
./tools/validate.sh --static    # Kiểm tra kho mã + host tests
./tools/validate.sh --firmware  # Build ESP-IDF + kiểm chứng ảnh hợp nhất
./tools/validate.sh             # Cổng kiểm tra đầy đủ
```

Cổng kiểm tra đầy đủ yêu cầu môi trường ESP-IDF 5.5.3 đã được kích hoạt. Không được mô tả biên dịch thành công là kiểm chứng phần cứng thành công. Bàn giao cuối cùng phải báo cáo riêng:

```text
Build: PASS / FAIL / NOT RUN
Host tests: PASS / FAIL / NOT RUN
Device tests: PASS / FAIL / NOT RUN
Unverified: các mục còn cần xác nhận trên bo mạch, thiết bị đo hoặc từ người dùng
```

Sau mỗi lần hoàn tất triển khai yêu cầu firmware của người dùng, phải chủ động hỏi xem có muốn nạp firmware vào thiết bị để kiểm thử hay không, không được chỉ chờ tới lúc phát hành mới hỏi. Khi chưa phát hiện thiết bị, nhắc người dùng bật nguồn thiết bị rồi dùng cáp hỗ trợ truyền dữ liệu cắm vào cổng USB của máy tính. Làm theo [quy trình bàn giao kiểm thử thiết bị thật](docs/development/ai-guide.vi.md#主动询问真机测试); trước khi nạp phải được người dùng đồng ý; phát hiện thiết bị không có nghĩa là đã được phép nạp.

Chỉ tạo commit và push khi người dùng yêu cầu hoặc luồng công việc hiện tại yêu cầu rõ ràng. Các PR tính năng, ứng dụng và tài liệu thông thường không được sửa `docs/CHANGELOG.md` hoặc `docs/CHANGELOG.vi.md`; hành vi người dùng thấy được, khả năng tương thích và ảnh hưởng quy trình phát hành thay vào đó ghi vào thân PR và tài liệu có thẩm quyền tương ứng. Trong giai đoạn chuẩn bị phát hành, người phụ trách phát hành tổng hợp các thay đổi người dùng thấy được đã hợp nhất vào cả hai file changelog trước khi tạo tag.

Quy ước cộng đồng xem tại `.github/CONTRIBUTING.vi.md`, `.github/CODE_OF_CONDUCT.vi.md`, `.github/SECURITY.vi.md` và `.github/SUPPORT.vi.md`.
