<p align="right">
  <strong>Tiếng Việt</strong> · <a href="visual-novel-story-graph-verification.md">English</a>
</p>

# Kiểm chứng đồ thị cốt truyện của tiểu thuyết hình ảnh chuyển giao

Rút ra từ lần phát hành **trình đọc 《Saya no Uta》**. Bản thân phương pháp là chung: bất kỳ bản chuyển giao tiểu thuyết hình ảnh nào có chương và lựa chọn,
đều đáng được chứng minh đồ thị cốt truyện hoàn chỉnh trước khi phát hành.

> **Trạng thái kiểm chứng.** Đã chạy trên gói tài nguyên commit trong lần phát hành này: xuất phát từ cảnh đầu, 44/44 chương, 473/473 cảnh đều đến được,
> ba kết cục đều đi tới được qua ba tổ hợp lựa chọn. Cùng phép duyệt này đã đưa vào host test của cổng kiểm chứng cục bộ.

## Mô hình hóa theo đúng "hàm tiến của người chơi"

Đồ thị phân tích được nằm ngay trong gói tài nguyên:

- Bản ghi **chương**: cảnh đầu, số cảnh, `next` chương kế;
- Bản ghi **cảnh**: nền, số lựa chọn, hội thoại đầu, số hội thoại, cảnh lựa chọn còn mang hai tên lựa chọn và chương đích;
- Bản ghi **hội thoại**: dải văn bản, người nói, sprite, và cờ trên **hội thoại cuối cùng của cảnh này**
  (nhảy trong chương, hoặc kết cục). Chỉ hội thoại cuối cùng mới kết thúc cảnh, nên những câu giữa dù có cờ cũng chỉ là chính văn.

Thứ tự chuyển trùng với lúc chạy: cảnh lựa chọn đợi người chơi chọn rồi tải chương đích; nếu không thì xem cờ nhảy/kết cục của hội thoại cuối;
nếu không thì vào cảnh kế; nếu không thì vào chương `next`; còn không thì kết thúc kết cục.

## Dùng host test chứng minh tính đến được và kết cục

Xuất phát từ cảnh đầu duyệt có tập visited, và khẳng định:

- Mỗi chương, mỗi cảnh đều đến được — chương không đến được thì hoặc là bug đóng gói, hoặc là nội dung người chơi không bao giờ thấy;
- Mỗi kết cục đều đến được: liệt kê tổ hợp lựa chọn (dữ liệu này có hai điểm lựa chọn, nên ba tuyến dẫn tới ba kết cục);
- Phép duyệt dừng được: sau kết cục tiếp tục tiến chỉ luôn trả về kết cục đó, không đọc vượt biên.

Chạy việc này trên máy chủ với gói tài nguyên thật, không cần thiết bị, không cần nạp firmware, nên có thể đặt cùng cổng với kiểm tra biên dịch,
và bắt được: bảng chương hỏng, đích lựa chọn trỏ sai chương, và cảnh "không tuyến nào đến được".

## Tiện thể kiểm chứng quy tắc tương tác nằm trên đồ thị cốt truyện

Chứng minh tính đến được không chứng minh được chính thao tác đọc, nên hãy khẳng định luôn các hành vi phụ thuộc cùng dữ liệu đó:

- Cảnh lựa chọn phải dừng máy đánh chữ và tua nhanh: khi người chơi dừng trên lựa chọn, vòng tự động tiến phải bị cấm chạy;
- "Bỏ qua chương" dừng lại ở lựa chọn chưa gặp phía sau trong chương này, chứ không chọn thay người chơi; nếu hiện đã ở trên lựa chọn,
  hoặc chương này không có chương tiếp theo, phải từ chối bỏ qua;
- Sau khi thêm biến thể nội dung, chạy lại cùng phép duyệt trên từng biến thể: dấu vân tay từng chương (văn bản hội thoại, người nói, nội dung ảnh nền, sprite,
  cờ) cộng so sánh tập ảnh nền, mới là bằng chứng "biến thể chỉ sửa đúng chương nó nên sửa". Trong lần phát hành này kiểm tra cho thấy:
  biến thể kèm bản vá chỉ khác 7 chương và 22 ảnh, còn lại hoàn toàn giống nhau.

## Số liệu của bản chuyển giao này

| Chỉ số | Giá trị |
| --- | --- |
| Chương / cảnh | 44 / 473 |
| Hội thoại | 3.828 câu |
| Điểm lựa chọn | 2 chỗ (chương 10, chương 20) |
| Kết cục | 3 (`End`, `BadEnd`, `MadEnd`) |
| Tính đến được | 44/44 chương, 473/473 cảnh |
