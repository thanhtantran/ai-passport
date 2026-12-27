<p align="right">
  <a href="README.md">English</a> · <strong>Tiếng Việt</strong>
</p>

# Hình ảnh thương hiệu AI Passport

Thư mục này lưu các hình ảnh tham chiếu chính thức về sản phẩm và thương hiệu của AI Passport. Khi dùng công cụ AI tạo ảnh để tạo hình ảnh tiếp thị hoặc ảnh render trưng bày, hãy lấy các hình ảnh này làm cơ sở thị giác.

## Tổng quan

AI Passport là thiết bị đeo được (trên thiết bị và trong cộng đồng có tên **Folotoy**). Các ảnh tham chiếu bao gồm mặt trước và mặt sau của sản phẩm, cùng ba ảnh render mặt trước với vỏ màu thương hiệu. Mỗi ảnh đều giữ các đặc điểm quan trọng như đường nét sản phẩm, vị trí cổng và nút bấm, màu vỏ. **Nội dung hiển thị trên màn hình không phải yêu cầu bắt buộc** — AI Passport là thiết bị đeo lập trình được, nội dung màn hình có thể được thay thế toàn bộ tùy theo trò chơi hoặc firmware; khi tạo ảnh render, hãy giữ phần cứng bên ngoài (vỏ, nút bấm, cổng, lỗ móc dây) nhất quán, còn nội dung trên màn hình có thể xử lý linh hoạt.

## Danh sách hình ảnh

### Hình ảnh tham chiếu sản phẩm

| Tệp | Góc nhìn | Mô tả |
| --- | --- | --- |
| [`ai-passport-front.png`](ai-passport-front.png) | Mặt trước | Vỏ trong suốt; nội dung trên màn hình chỉ mang tính minh họa và có thể bị thay thế. Khi tạo ảnh render tương ứng, hãy giữ nhất quán vỏ, nút bấm, cổng và lỗ móc dây. |
| [`ai-passport-back.webp`](ai-passport-back.webp) | Mặt sau | Có thể thấy PCB bên trong vỏ trong suốt; logo `FOLOTOY`, `AI PASS WEARABLE DEVICE`, các đèn báo nguồn/STA/BATT/USB/NFC, nhãn `NFC`, tiêu đề `AI PASSport` cùng `Wear it. Flash it. Make it anything.` và mã QR. |
| [`ai-passport-views.jpg`](ai-passport-views.jpg) | Nhiều góc nhìn | Sơ đồ sản phẩm sáu góc nhìn (trên, dưới, trước, sau và hai bên), màn hình để trống; phù hợp làm tham chiếu toàn bộ máy/ảnh tách lớp để tạo ảnh render thiết bị hoàn chỉnh. |

### Ảnh render vỏ màu thương hiệu (mặt trước)

| Tệp | Màu | Huy hiệu model | Mô tả |
| --- | --- | --- | --- |
| [`ai-passport-front-eva-01.png`](ai-passport-front-eva-01.png) | Tím | `01` | Phối màu Unit-01 (EVA); huy hiệu `TEST TYPE`. |
| [`ai-passport-front-eva-00.png`](ai-passport-front-eva-00.png) | Cam | `00` | Phối màu Unit-00 (EVA); huy hiệu `PROTOTYPE MODEL`. |
| [`ai-passport-front-eva-02.png`](ai-passport-front-eva-02.png) | Đỏ | `02` | Phối màu Unit-02 (EVA); huy hiệu `PRODUCTION MODEL`. |

Cả ba ảnh render màu đều là PNG 1024 × 1536, có bố cục vỏ giống hệt ảnh mặt trước tiêu chuẩn (`ai-passport-front.png`). Nội dung trên màn hình chỉ mang tính minh họa và có thể bị thay thế; bản thân hình ảnh màn hình không phải yêu cầu bắt buộc khi tạo ảnh render.

## Kích thước hình ảnh

| Tệp | Định dạng | Kích thước | Dung lượng |
| --- | --- | --- | --- |
| `ai-passport-front.png` | PNG | 605 × 931 | 460 KB |
| `ai-passport-back.webp` | WebP | — | 118 KB |
| `ai-passport-views.jpg` | JPEG | 3849 × 2448 | 324 KB |
| `ai-passport-front-eva-01.png` | PNG | 1024 × 1536 | 2.0 MB |
| `ai-passport-front-eva-00.png` | PNG | 1024 × 1536 | 2.0 MB |
| `ai-passport-front-eva-02.png` | PNG | 1024 × 1536 | 2.0 MB |

## Cách tạo ảnh render mới

Khi tạo ảnh tiếp thị hoặc ảnh trưng bày dựa trên các ảnh tham chiếu này, hãy giữ nhất quán những điểm sau:

- **Phần cứng bên ngoài**: giữ vỏ bo góc, lỗ móc dây trên đỉnh, nút bên hông và cổng giống như ảnh tham chiếu.
- **Dùng ảnh tham chiếu làm nền thiết bị**: ảnh tham chiếu chính là nền của toàn bộ ảnh render — hãy giữ nguyên vỏ, lỗ móc dây trên đỉnh, nút bên hông, cổng và chữ logo. Vùng màn hình trong ảnh tham chiếu chỉ là **placeholder**, giữ lại nó không có ý nghĩa.
- **Vẽ lại vùng màn hình theo yêu cầu của người dùng**: thao tác cốt lõi là vẽ lại vùng màn hình của ảnh tham chiếu thành nội dung người dùng yêu cầu (ví dụ giao diện thực tế của một trò chơi), đồng thời giữ kích thước, tỷ lệ, góc bo và vị trí màn hình bên trong vỏ trùng khớp hoàn toàn với ảnh tham chiếu. Hãy đặt màn hình placeholder này vào khung đã khớp sẵn, đừng định hình lại, di chuyển hay thay thế chính khung màn hình.
- **Logo và chữ nhãn**: giữ nguyên `Folotoy` / `FOLOTOY`, tên model và khẩu hiệu trên vỏ.
- **Phối màu**: dựa trên ảnh vỏ tham chiếu, chỉ thay đổi màu vỏ/màu nhấn để tạo biến thể mới (như phiên bản trắng, xanh lá hoặc đen).
- **Tỷ lệ**: góc nhìn chính diện render theo tỷ lệ dọc 2:3 cho kết quả đẹp nhất.

Trừ khi chính ảnh tham chiếu cho phép tái sử dụng, hãy dùng các tệp này làm cơ sở thị giác nội bộ thay vì sao chép nguyên vẹn vào các tài sản công bố công khai.

## Lưu ý kỹ thuật

Khi tạo một ảnh render phải khớp với ảnh tham chiếu, nguyên nhân thất bại phổ biến nhất là mô hình "tưởng tượng lại" thiết bị — vì nó hoàn toàn không được nhìn thấy ảnh tham chiếu. Dù bạn dùng công cụ tạo ảnh nào, hãy ghi nhớ những điểm sau:

- **Bắt buộc truyền ảnh tham chiếu một cách tường minh.** Tạo ảnh thiết bị là **vẽ lại dựa trên ảnh tham chiếu**, không phải tạo ảnh từ mô tả văn bản từ đầu: phải truyền một ảnh tham chiếu trong `docs/brand` (thường là `ai-passport-front.png` hoặc một ảnh render vỏ màu) làm đầu vào cho lệnh gọi tạo ảnh, giữ phần cứng bên ngoài của nó, chỉ vẽ lại vùng màn hình theo nội dung người dùng yêu cầu. Chỉ dựa vào mô tả văn bản sẽ khiến mô hình bịa ra một thiết bị "trông giống" thay vì tái tạo đúng thiết bị này.
- **Đường dẫn tệp cục bộ không thể dùng làm đầu vào hình ảnh.** Phần lớn dịch vụ tạo ảnh sẽ từ chối đường dẫn hệ thống tệp trần. Hãy dùng hình thức mà dịch vụ hỗ trợ: URL tham chiếu được lưu trữ, data URL, hoặc cách tải lên/đính kèm mà tài liệu công cụ mô tả.
- **Data URL quá dài khi truyền tay rất dễ hỏng.** Một data URL base64 cỡ vài KB rất dễ bị hỏng khi sao chép thủ công giữa các lệnh gọi công cụ; hãy ưu tiên dùng tham chiếu lưu trữ ngắn, hoặc để công cụ tự phân giải hình ảnh.
- **Sau khi tạo phải đối chiếu tính nhất quán của phần cứng.** Đối chiếu với ảnh tham chiếu các chi tiết đường nét vỏ, lỗ móc dây, nút bên hông, cổng và huy hiệu model. Nếu có sai lệch hãy tạo lại, đừng dùng luôn.

## Cách sử dụng

- Khi dùng công cụ AI tạo ảnh, hãy tham chiếu các tệp trong thư mục này; tệp nguồn nằm tại `docs/brand/`.
- Ảnh do AI tạo mặc định không phải tài sản thương hiệu. Trừ khi người dùng yêu cầu rõ ràng tạo ảnh thương hiệu, những ảnh này thuộc tài sản của dự án và nên lưu vào `assets/images/`, không phải thư mục này.
- Chỉ khi người dùng yêu cầu rõ ràng tạo ảnh thương hiệu mới đăng ký ảnh render đó vào thư mục này: thêm một hàng vào các bảng phía trên và liên kết tệp đã tạo vào thư mục này.
- Giữ thông tin sản phẩm (nhãn, tên model, đặc tính phần cứng) chính xác; đừng bịa ra phần cứng không có trong ảnh tham chiếu. Chữ trạng thái trên màn hình chỉ mang tính minh họa, không phải yêu cầu bắt buộc.
