<p align="right">
  <strong>Tiếng Việt</strong> · <a href="README.md">English</a>
</p>

# Pinyin hay sai

Bài luyện pinyin chỉ xoay quanh "vài âm mà người mới học liên tục sai". 6 nhóm trọng tâm, 48 câu, sai tự động vào sổ bài sai,
mỗi câu trả lời xong có một câu phân tích chỉ rõ nguyên nhân sai, thay vì chỉ phán đúng sai.

## Thông tin phát hành

- **Tiêu đề tiếng Trung**: 拼音易错题 (Pinyin hay sai)
- **Dự án cộng đồng**: `community-96e759d7` (project 2158, revision 5187), nộp ngày 2026-11-10, trạng thái chờ duyệt.
- **Bìa**: `pinyin-cover.png` — PNG, 1152×1536, 3:4. Ở đây chỉ ghi metadata phát hành; bản thân ảnh lưu cùng bài phát hành cộng đồng,
  không nằm trong thư mục này.
- **Giới thiệu**: Đây là làm cho con nhà mình học lớp một. Phần lớn pinyin của bé còn giữ được, nhưng luôn có vài âm
  lặp đi lặp lại sai, mà cách sai rất có tính chung — âm trước/sau mũi thiếu chữ `g`, lẫn lộn tròn xoắn, không phân biệt
  `n` với `l`, hai chấm trên `ü` đáng bỏ mà không bỏ, dấu thanh đặt sai chỗ. Nên tách riêng các điểm dễ sai tần suất cao này ra,
  làm thành máy luyện bỏ túi này. 48 câu chia 6 nhóm trọng tâm,
  phương án gây nhiễu của mỗi câu đều là đáp án thật sự sẽ viết sai. Sai thì vào sổ bài sai, trong sổ trả lời đúng một lần thì trừ đi một câu, cho đến khi xóa hết.
  Ba phím là chơi được: lên xuống chọn, OK trả lời.

## Nó làm gì

- **Chỉ gom điểm dễ sai, không làm màu**: 48 câu chia 6 nhóm — `z/zh` với `c/ch`, âm trước/sau mũi, `n` với `l`, quy tắc bỏ chấm của `ü`,
  vị trí đặt dấu thanh, chữ hình gần (`b d p q f t`).
- **Phương án nhiễu đều là cách sai thật**: mỗi đáp án sai đều mô phỏng lỗi người học thật sự mắc ở từ đó (thiếu `g`, viết ngược âm đầu,
  đặt dấu sai chỗ), nên không thể đoán mò bằng loại trừ.
- **Sổ bài sai lưu trong NVS**: sai ở bất kỳ chế độ nào đều ghi theo từng câu. Trong sổ bài sai trả lời đúng một lần, số lần sai của câu đó giảm một; giảm về 0
  thì chuyển ra. Giới hạn số lần sai là 9, thứ tự ôn tập theo số lần sai từ cao xuống thấp, câu sai nhiều nhất luyện trước.
- **Có phân tích, không chỉ đúng sai**: trang phân tích hiển thị từ, pinyin đúng với cỡ chữ lớn nhất toàn màn, cùng một câu quy tắc
  giải thích âm này sai ở đâu (ví dụ `péng` có `g`, `pén` là "chậu").
- **Bốn giao diện**: chọn nhóm câu (trộn toàn bộ, sổ bài sai, 6 nhóm trọng tâm), trả lời, phân tích, tổng kết (điểm, tỷ lệ đúng, số sao).
- **Ngoại tuyến hoàn toàn**: không cần nối mạng, ghép đôi hay cấu hình nào. Góc trên phải hiển thị pin, đọc không được hiện `--`.

## Tương tác

- **Lên / Xuống (nhấn ngắn)**: di chuyển tô sáng.
- **OK (nhấn ngắn)**: vào nhóm câu, nộp bài, câu tiếp, vòng mới.
- **OK (nhấn giữ)**: từ bất kỳ giao diện quay về chọn nhóm câu.

Sổ bài sai là trạng thái bền duy nhất. Nó giữ được sau mất điện và cập nhật firmware — điều này đã được kiểm chứng bằng cách nạp đè firmware mới
trên thiết bị đã có dữ liệu bài sai, rồi đọc log khởi động.

## Mã nguồn

- **Mã nguồn công khai**: nhánh `app/pinyin-quiz` của `macwoos-crypto/ai-passport`
  (<https://github.com/macwoos-crypto/ai-passport/tree/app/pinyin-quiz>). Nhánh này thêm ứng dụng này lên trên
  upstream `FoloToy/ai-passport`; bản thân ứng dụng không nằm trong kho upstream. Cùng địa chỉ đã được ghi trên dự án cộng đồng.
- Mã ứng dụng nằm ở `main/`: `pinyin_quiz.*` (kiểu kho đề và máy trạng thái trả lời thuần C), `pinyin_quiz_data.c` (48 câu),
  `wrong_book*.c` (logic sổ bài sai và tầng NVS của nó), `app_pinyin.c` (giao diện và xử lý phím).
- Phông: tập con Noto Sans SC sinh bởi `tools/gen_app_fonts.py`. Montserrat sẵn có của kho mã không có dấu thanh
  pinyin (`ā á ǎ à`, `ǖ ǘ ǚ ǜ`) cũng không có glyph chữ Hán. Danh sách ký tự của bộ sinh được suy từ các file nguồn
  thực tế được biên dịch trong `main/CMakeLists.txt`, `--check` sẽ kiểm chứng từng code point độ phủ thật, chứ không chỉ nhìn file có tồn tại. Noto Sans SC cấp theo
  SIL Open Font License 1.1.
