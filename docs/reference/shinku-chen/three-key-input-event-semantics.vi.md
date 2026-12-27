<p align="right">
  <strong>Tiếng Việt</strong> · <a href="three-key-input-event-semantics.md">English</a>
</p>

# Ngữ nghĩa sự kiện nhập liệu ba phím: chỉ nhấp và nhấn giữ mới tính là ý định người dùng

Tổng kết sau khi phát hành **trình đọc ATRI**: "nhấn giữ phím xuống để bật tắt tự động đọc" của trình đọc ba phím này vừa bật xong đã tự
tắt ngay chính nó.

## Sự kiện nhả không phải phím bấm

Thành phần phím báo bốn sự kiện PRESS / RELEASE / CLICK / LONG. Bản đầu hủy chế độ tự động đọc trên **mọi** sự kiện, thế là lần nhấn giữ "bật nó"
lập tức nhận sự kiện nhả của chính nó, chế độ chết ngay tại chỗ. Công tắc, hàm xử lý, phán định nhấn giữ đều đúng — sai là "sự kiện nào tính là ý định người dùng".

Quy tắc đáng giữ:

- Chỉ **CLICK** và **LONG** biểu thị "người dùng đã ra lệnh". RELEASE chỉ biểu thị "phím không còn được giữ", không bao giờ
  coi là lệnh.
- RELEASE chỉ có một công dụng: kết thúc hành vi "giữ phím tác dụng liên tục" (ở đây là tua nhanh). Chuyển trang cũng phải dừng nó,
  nếu không một lần giữ còn sót sẽ tiếp tục đẩy màn hình đã đi tiếp.
- Công tắc chế độ do nhấn giữ kích hoạt phải bỏ qua lần nhả ngay sau đó.

## Thời gian phím thuộc phần khế ước

- **Ngưỡng nhấn ngắn 120ms**: tiếp điểm sẽ dội, tiếp xúc cực ngắn không nên coi là một lệnh.
- **Nhấn giữ 300ms**: khoảng này vừa giống "cố ý giữ", vừa không mất cảm giác tức thì. Vài bản chuyển giao dùng 1 giây cho cùng cử chỉ,
  khiến thao tác đọc trông chậm chạp; nếu nhấn giữ là thao tác chính chứ không phải phím tắt menu thì nên rút ngắn nó.
- "Giữ để lặp lại" (tua nhanh) thuộc tick của chính ứng dụng, không phải driver phím: driver chỉ báo cạnh, tốc độ lặp và khi nào
  dừng do ứng dụng quyết định.

## Kỷ luật callback

Callback phím chạy trong tác vụ `esp_timer` dùng chung của thành phần nhà cung cấp. Đưa sự kiện vào hàng đợi rồi quay về ngay: đừng ở đó khóa LVGL,
đừng đụng lưu trữ, đừng khởi động âm thanh. Tác vụ nhập liệu của chính ứng dụng chịu trách nhiệm xả hàng đợi, mỗi vòng xử lý một sự kiện, và chỉ lấy khóa
LVGL một lần.

## Phân biệt "hoạt động" và "chờ đợi"

Đồng hồ rảnh (giảm sáng, tắt màn hình, ngủ sâu) về 0 trên mọi sự kiện phím thật. Chế độ tự động tiến không cần trông coi phải tính là hoạt động,
nếu không để lâu không ai trông sẽ đen màn giữa chừng; nhưng "dừng ở điểm quyết định đợi người chơi" không được tính là hoạt động, nếu không màn hết
đang cần nhập liệu sẽ không bao giờ ngủ. Hãy viết thành một phán định rõ ràng (chế độ bật **và** đang tiến), thay vì miễn trừ cả màn.
