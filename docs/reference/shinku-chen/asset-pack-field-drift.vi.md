<p align="right">
  <a href="asset-pack-field-drift.md">English</a> · <strong>Tiếng Việt</strong>
</p>

# Trường trong gói tài sản bị lệch: phải làm nó thất bại thật to

Kinh nghiệm này rút ra từ quá trình phát hành trình đọc *Starry Sky Railroad and Shiro's Journey*.
Ứng dụng đọc kịch bản, nền và sprite từ một gói tài sản nhị phân do bộ đóng gói Python tạo ra, phía C phân tích theo offset cố định.
Có lần thêm một trường vào một loại bản ghi: bộ đóng gói ghi, trình phân tích chưa bao giờ đọc. Kết quả là không crash, build toàn xanh, host test đều qua,
còn sản phẩm thì sai theo một cách "trông có vẻ hợp lý" suốt một thời gian dài. Bài này ghi lại chuyện đã xảy ra, cùng ba thói quen có thể bắt được nó từ sớm.

## Đã xảy ra chuyện gì

- Bản ghi sprite (`SEC_FG`) dài từ 24 byte thành 26 byte: `color_offset`, `color_len`, `mask_offset`,
  `mask_len` (bốn `uint32`), rồi đến `w`, `h`, `x`, `y`, `owner` (năm `uint16`).
  Bộ đóng gói ghi `owner` — nhân vật mà sprite này thuộc về, tính từ "người nói có tên nào tham chiếu tới nó".
- Trình phân tích C đọc đến `y` (offset 22) rồi trả về. `owner` giữ giá trị 0 do `memset` ở đầu hàm để lại,
  âm thầm mang nghĩa "mục 0 trong bảng name".
- Quy tắc giao diện là "sprite chỉ xuất hiện khi chính nhân vật đó đang nói". Sau khi mọi sprite đều thuộc về mục 0, quy tắc thoái hóa thành
  "chỉ khi nhân vật chính nói mới có sprite" — trong 11777 bước hội thoại chỉ còn 1005 bước (thay vì 3444 bước),
  sáu nhân vật còn lại không bao giờ xuất hiện nữa. Nó trông giống "quy tắc quá chặt" chứ không giống bug.

## Vì sao test không bắt được

- Host test assert **số lượng** — `sprite_steps > 800` — mà 1005 thì qua. Ngưỡng này được hiệu chỉnh theo hành vi sai.
- Nó còn assert "sprite được vẽ phải có chủ sở hữu bằng người nói hiện tại", mà khi mọi chủ sở hữu đều là cùng một chỉ số thì điều này đương nhiên đúng.
- Test phía Python phân tích tệp gói tài sản, xác nhận trường owner tồn tại và chỉ số hợp lệ — nó kiểm tra **phía sản xuất**,
  không phải **phía tiêu thụ**.
- Không có test nào so sánh "hai phía nhìn thấy gì với cùng một bản ghi".

## Ba thói quen có thể bắt được loại bug này

1. **Assert phân phối, không phải số lượng.** "Sprite được vẽ phải phủ ít nhất 5 chủ sở hữu khác nhau" sẽ fail khi phân tích bị lệch (chỉ có 1)
   và qua sau khi sửa xong (7). Số lượng đo "đã xảy ra bao nhiêu", phân phối đo "dữ liệu còn giữ được sự đa dạng của nó không".
2. **Cùng một bản ghi thật, mỗi phía dump một lần.** Một đoạn script năm dòng: Python in các trường đã phân tích của bản ghi thứ n,
   phía C phân tích đúng những byte đó rồi in ra các trường y hệt — chỗ lệch lộ ra trong vài giây. Chi phí bảo trì cực thấp, lại còn bắt được
   lỗi bố cục mà test cấp tệp không nhìn thấy.
3. **Để phía sản xuất cũng assert bất biến.** Bộ đóng gói nắm trong tay thống kê tham chiếu, có thể trực tiếp làm build thất bại khi dữ liệu thoái hóa (ví dụ "hơn một nửa số sprite dùng chung một chủ sở hữu"),
   thay vì để sự im lặng đó lại cho quy tắc lúc chạy.

Hãy giữ **chỉ một bảng offset là nguồn sự thật duy nhất** (hằng số độ dài bản ghi đặt ngay cạnh chuỗi định dạng của bộ đóng gói, trình phân tích chú thích theo cùng thứ tự),
và mỗi lần **thêm trường thì đọc lại trình phân tích một lần** — thêm trường đúng là kiểu thay đổi mà cả trình biên dịch lẫn kiểm tra định dạng đều không nhìn thấy.

## Liên quan

- [`release-artifact-verification.vi.md`](release-artifact-verification.vi.md) — cùng thói quen
  "xác minh sản phẩm chứ không phải ý định", áp dụng cho image đã phát hành.
