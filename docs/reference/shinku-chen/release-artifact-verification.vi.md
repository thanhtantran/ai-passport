<p align="right">
  <strong>Tiếng Việt</strong> · <a href="release-artifact-verification.md">English</a>
</p>

# Bộ đệm tĩnh tính theo màn hình, và kiểm chứng sản phẩm đã phát hành

Kinh nghiệm rút ra từ lần phát hành **Bốn quân liên tiếp**: firmware bản đầu đã phát hành sau khi khởi động chỉ còn 8KB heap rảnh, buộc phải làm lại trước khi nộp lên cộng đồng.

## Một hằng số "tiện lợi" có thể ăn mất 50KB vô ích

Bản đó thêm lệnh chụp màn hình qua cổng nối tiếp (`FAP_SCREENSHOT_V1`), bộ đệm khung của nó bắt buộc phải dành trước tĩnh: sau khi LVGL, codec và bộ đệm DMA đều chạy, trong heap không lấy được khối liền mạch 150KB. Bộ đệm khi đó được khai báo "lớn hơn trong hai hướng" — 320 × 320 pixel, 204.800 byte — trong khi một khung đúng bằng số pixel của màn hình: 240 × 320 = **153.600 byte, ngang dọc như nhau**.

51KB dư ra không xuất hiện trong báo cáo kích thước flash, cũng không phải lỗi biên dịch. Trên thiết bị heap rảnh rơi từ 227KB xuống 8,3KB, khối liền mạch lớn nhất 7,7KB, mà nó vẫn khởi động vẫn chơi được, nên không có báo lỗi rõ ràng nào. Loại bộ đệm này phải suy ra từ hình học màn hình (`BSP_LCD_W * BSP_LCD_H * 2`), chứ không chọn một con số; đồng thời thêm công tắc biên dịch cho tính năng, để một bản build nào đó có thể trả lại phần RAM này.

## Nạp đúng sản phẩm bạn sắp phát hành, và đọc log khởi động

Quy trình vốn dĩ yêu cầu kiểm chứng trên phần cứng sau phát hành; phiên bản có thể thao tác là: tải ảnh hợp nhất **đã phát hành**, nạp từ offset 0, rồi đọc những con số thực sự quan trọng trong log khởi động — độ phân giải logic, tác vụ sẵn sàng, heap rảnh. Kiểm tra này bắt được vấn đề bộ đệm trên chỉ trong vài phút.

Tái hiện cục bộ cũng phải nạp cùng sản phẩm đó, chứ không phải build cục bộ: cùng một mã nguồn, byte do CI build ra khác với build cục bộ. Bản sửa chỉ kiểm chứng trên build cục bộ không chứng minh được thứ người dùng tải về là đúng.

Nếu phiên bản vừa phát hành có vấn đề và chưa ai dùng nó, thay thế trực tiếp (xóa release và tag, chuyển tag sang commit đã sửa, để build do tag kích hoạt phát hành lại) sạch hơn là phát hành thêm một phiên bản sau "chỉ sửa một lỗi chẳng ai nhìn thấy".

## Lệnh chụp màn hình đồng thời là pipeline ảnh bìa

Có lệnh này, ảnh bìa phát hành có thể trưng màn hình thật của thiết bị thay vì hình vẽ lại minh họa: chụp khung qua cổng nối tiếp → hợp thành vào vỏ thương hiệu → đặt vào cảnh. Ảnh bìa sau đó chỉ là metadata phát hành (ghi tên file và định dạng), không cần vào kho mã.
