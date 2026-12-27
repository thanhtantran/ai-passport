<p align="right">
  <a href="hands-off-auto-advance-modes.md">English</a> · <strong>Tiếng Việt</strong>
</p>

# Tự động tiến không cần người: đếm từ lúc chữ hiện xong, và tính nó là hoạt động

Tổng kết sau khi phát hành **trình đọc ATRI**: chế độ bật bằng nhấn giữ phím lên sẽ tự đọc tiếp mà không cần bất kỳ thao tác nào sau đó.

## Đếm từ lúc máy đánh chữ kết thúc, không phải từ đầu dòng

Bản đầu lật trang ngay thời điểm chữ "hiện xong", chỉ giữ mức sàn 250ms để chống tốc độ chữ "tức thì" lật liên tục. Trên thiết bị thật trông như
một mớ hỗn độn: đợi mắt đọc xong hai dòng, dòng này đã trôi qua rồi.

Bản phát hành cuối là **đợi cố định 700ms sau khi máy đánh chữ kết thúc** rồi mới lật. Hai chi tiết làm nó đứng vững:

- Khi máy đánh chữ còn chạy, **ghim đồng đếm ngược ở đầy** thay vì để nó trôi — như vậy "câu này đọc xong dừng bao lâu"
  không phụ thuộc vào thời gian câu đó xuất hiện.
- Khoảng dừng và thiết lập tốc độ chữ **độc lập nhau**: tốc độ quyết định một câu xuất hiện thế nào, khoảng dừng quyết định nó dừng bao lâu cho người đọc.

## Điều kiện dừng và tính liên tục

- Gặp lựa chọn và kết cục thì dừng — chỗ đó cần người chơi quyết định.
- Chuyển cảnh, chuyển chương **không ngắt**: chuyển cảnh mờ dần giữa các chương không phải "điểm dừng", hủy chế độ ở đó sẽ ép người dùng mỗi chương
  phải bật lại một lần.
- Phím thật bất kỳ lập tức trả quyền điều khiển; còn công tắc chế độ không thể bị chính sự kiện nhả của nó hủy (xem mục nhập liệu ba phím).
- Chế độ **không được giữ qua khởi động lại**: thiết bị vừa bật đã tự lật tiếp sẽ khiến người ta bối rối.
- Hiển thị chế độ này trên màn hình. Một dấu nhỏ ở góc là đủ — một chế độ không qua nhập liệu mà đổi hành vi phải
  có thể phát hiện được.

## Tương tác với đồng hồ rảnh

Tự động tiến là "hoạt động", nên nó không được nạp dữ liệu cho bộ đếm giảm sáng / tắt màn hình / ngủ sâu: theo mặc định 45 giây giảm sáng,
150 giây tắt màn hình, để lâu không ai trông sẽ đen màn giữa chừng. Nhưng dừng ở một điểm quyết định đợi người chơi lại là "rảnh", nên điều kiện
miễn trừ này là "chế độ đang bật **và** đang tiến".

Biểu hiện đo thực tế: sau khi sửa, tự động đọc không trông coi giữ sáng suốt quá trình; sau khi tắt chế độ đồng hồ rảnh bắt đầu lại từ đầu, mọi giao diện chờ
nhập liệu vẫn giảm sáng, tắt màn hình và ngủ sâu bình thường.
