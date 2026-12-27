<p align="right">
  <strong>Tiếng Việt</strong> · <a href="ported-script-text-cleanup.md">English</a>
</p>

# Kịch bản chuyển giao phải làm sạch trước khi vào trình đọc

Mục này rút ra từ **trình đọc limelight lemonade jam** (`v0.1.0-limelight`). Dữ liệu nguồn của nó là bản chỉnh sửa lần hai của kịch bản
thương mại: trong 68.229 câu có **111 câu** lẫn nội dung không phải hội thoại — kết xuất như chữ thường trông như cốt truyện
rối, chứ không giống lỗi sắp chữ. Việc làm sạch làm trong bộ đóng gói, trình đọc và firmware đều không thấy văn bản gốc.

## Trong dữ liệu có gì

- **Lệnh sắp chữ nội tuyến (104 câu)**: `%f` / `%r` chuyển và đặt lại phông, `$tên$` (cũng có `$tên` không có dấu kết thúc)
  chèn một ảnh có tên, `#rrggbbaa` đặt màu — ví dụ
  `「来，射出来吧%f$ハート$#00ffadd6♥%r快点」`. Cần xóa chính lệnh đó, còn `♥` nhìn thấy được xen giữa là chính văn.
- **Ghi chú người dịch lẫn vào chính văn (7 câu)**: sau `memo:` là nguyên văn tiếng Nhật và giải thích tiếng Anh, có ba cách viết
  (`memo:`, `memo :`, `memo「:」`). Câu dài nhất 740 byte, sau phân trang là sáu màn giải thích tiếng Anh chen trong hộp thoại.

## Mấy quy tắc thực sự hiệu quả

- **Chỉ làm sạch trong bộ đóng gói, không làm trong trình đọc.** Trình đọc chỉ thấy chính văn UTF-8, quy tắc kiểm được trên máy chủ,
  firmware không tốn kém gì.
- **Khớp cách viết có cặp trước, rồi mới khớp cách viết đơn.** `$tên$` và `$tên` cần hai quy tắc, và loại có cặp ưu tiên:
  nếu không `$ハート$#00ffadd6` sẽ để lại một `$` lẻ loi.
- **Không được ăn dấu câu bình thường.** Bản đầu dùng `\$[^\s]{1,16}` đã ăn luôn `$5` trong `价格 $5 的琴弦` —
  tức là **âm thầm sửa chính văn**. Đổi thành yêu cầu tên bắt đầu bằng chữ cái/kana/Hán
  (`\$(?=[^\W\d_])[^\W\d_]{2,16}`) là đúng, ca này giờ là một kiểm thử hồi quy.
- **Làm sạch xong phải tự kiểm.** Sau khi làm sạch quét lại các hình dạng "vẫn giống lệnh" (`$` + chữ cái, `#rrggbb`, `%` + chữ cái) và đếm;
  khi sau này xuất hiện cách viết mới, nó sẽ thành một con số trong báo cáo đóng gói, chứ không đợi đến ảnh chụp mới phát hiện.

## Khác biệt trước và sau làm sạch

| | Trước làm sạch | Sau làm sạch |
| --- | --- | --- |
| Hội thoại cần lật trang | 20 câu | 13 câu |
| Số trang nhiều nhất một câu | 6 trang | 2 trang |
| Câu dài nhất | 740 byte | 240 byte |

Để tìm phần dư cùng loại, còn quét cả những câu "tỷ lệ chữ cái Latin ≥ 60%": còn lại 5 câu đều là nội dung chính đáng — một tên
Livehouse, một "OK", một tên ban nhạc, và hai câu từ tượng thanh romaji.

## Phạm vi áp dụng

Bất kỳ tập dữ liệu chuyển giao nào "đã được người dịch, sắp chữ hay biên tập" đều có thể mang phần dư kiểu này, mà trình đọc không phân biệt được với hội thoại.
Hãy dành ngân sách cho một lần quét toàn kịch bản: đếm số dấu hiệu, tìm tiền tố giống ghi chú, và để lại một
kiểm thử hồi quy cho mỗi lần báo nhầm của quy tắc làm sạch.
