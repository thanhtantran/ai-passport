<p align="right">
  <a href="shared-block-buffer-caches.md">English</a> · <strong>Tiếng Việt</strong>
</p>

# Bộ đệm giải khối dùng chung chỉ được có một chủ sở hữu

Một trình đọc thường phải giải nhiều luồng dữ liệu (bảng trang, luồng chính văn, khối hàng ảnh), trên bo mạch không PSRAM chỉ có thể dùng chung
một bộ đệm giải khối. Bẫy nằm ở chỗ "mỗi luồng tự ghi bộ đệm của mình": bảng trang từng tra khối số 7, ngay sau đó luồng chính văn giải khối số 3 vào
cùng bộ đệm đó, lần tra bảng trang tiếp theo sẽ trúng "bộ đệm cũ", mà thứ lấy ra thực chất là dữ liệu chính văn.

## Triệu chứng

Một trang trông hoàn toàn bình thường: nhảy tới một trang nào đó, kết xuất, hình đúng, chữ cũng đúng. Chỉ khi **đọc liên tục** mới lộ ra: từ trang thứ hai
bản ghi giải ra bị xáo trộn, lát cắt chính văn cũng không định vị được, còn cách viết "tải thất bại == không còn nội dung" sẽ coi đó là hết
cốt truyện, thoát thẳng về trang tiêu đề. Người chơi mô tả là "chương không nối được" "đọc hai dòng thì bị đẩy về" — nghe như vấn đề dữ liệu kịch bản,
không giống vấn đề bộ đệm.

Đây cũng là lý do **pipeline chụp một khung** (nhảy tới trang N → chụp ảnh) không bắt được nó: mỗi lần chụp đều bắt đầu từ bộ đệm nguội hoặc trạng thái
tự nhất quán. Lỗi liên tục phải dùng cách kiểm chứng "có tiến lên": tiêm liên tiếp phím bấm để tiến, hoặc trên máy chủ đi qua đồ thị trang
theo cùng bộ quy tắc.

## Cách sửa

Biến bộ đệm dùng chung thành "cùng một thời điểm chỉ một chủ sở hữu": mỗi lần giải khối, ngoài ghi lại luồng của mình, còn phải vô hiệu hóa bộ đệm của
**luồng kia**, chứ không chỉ cập nhật của mình.

```c
int32_t *cache = is_page ? &scn->cached_page_block : &scn->cached_text_block;
int32_t *other = is_page ? &scn->cached_text_block : &scn->cached_page_block;
if (*cache == (int32_t)index) return scn->scratch;
/* ... Giải nén vào scn->scratch ... */
*cache = (int32_t)index;
*other = -1;   /* Lần giải nén này đã xóa dữ liệu của luồng kia */
```

Hai quy tắc đi kèm có thể chặn cùng loại vấn đề:

- Bên gọi phải coi "giải nén thất bại" và "nội dung luồng kết thúc" là hai kết quả khác nhau. Gộp cả hai thành "không còn nội dung"
  sẽ khiến lỗi bộ đệm ngụy trang thành kết cục bình thường, trong log cũng không nhìn ra.
- Tự kiểm tra lúc khởi động in số byte sau khi giải khối đầu tiên và câu đầu tiên. Biến "vào đọc là thoát" thành một dòng chẩn đoán.

## Bối cảnh

Điều này được phát hiện khi chuyển giao 《DRACU-RIOT!》 sang AI Passport (ESP32-C3, không PSRAM): một bộ đệm giải khối
4 KB đồng thời phục vụ bảng trang kịch bản và luồng chính văn. Bất kỳ định dạng gói nào kiểu "nhiều luồng khối + một bộ đệm dùng chung" cũng gặp cùng
một bẫy; pipeline xung quanh xem trang lưu trữ của ứng dụng đó.
