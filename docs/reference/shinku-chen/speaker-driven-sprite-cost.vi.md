<p align="right">
  <a href="speaker-driven-sprite-cost.md">English</a> · <strong>Tiếng Việt</strong>
</p>

# Quy tắc "sprite theo người nói" tốn bao nhiêu

Kinh nghiệm này rút ra từ quá trình phát hành trình đọc 《Chuyến tàu sao và hành trình màu trắng》.
Tiểu thuyết hình ảnh muốn "người đang nói xuất hiện trên hình". Đây là một quy tắc sản phẩm, mà trên bo mạch này nó có giá: chỉ cần
sprite nhìn thấy đổi, trình kết xuất phải dựng lại cả khung 240 × 320 — gồm cả giải mã JPEG nền — vì sprite và nền hợp thành trong
cùng một canvas. Ghi chú này đo giá thực tế của quy tắc chặt chẽ, để bản chuyển giao sau có số mà quyết định, chứ không phải
trên thiết bị thật mới phát hiện.

## Quy tắc và dữ liệu đằng sau nó

- Chỉ vẽ sprite khi "chính nhân vật sở hữu sprite đó đang nói". Dẫn chuyện, người khác nói, kết cục đều thu lại; sprite
  sở hữu không rõ cũng không vẽ.
- Quan hệ sở hữu do bộ đóng gói thống kê theo "người nói có tên nào tham chiếu sprite này" (kết quả thống kê ghi vào gói tài nguyên):
  tác phẩm này có 15 sprite, 7 nhân vật sở hữu; 105 nền có 69 nền mang cờ "đừng bao giờ chồng sprite lên tôi"
  (tranh sự kiện và cảnh nền đơn sắc). Làm việc này lúc đóng gói, quy tắc lúc chạy mới chỉ là một phép so sánh, chứ không phải suy đoán từ tên file.
- Đi hết kịch bản: **trong 11777 bước hội thoại có 3444 bước vẽ sprite**; phần còn lại thu lại vì dẫn chuyện (3606 bước), người khác nói
  (2465 bước) hoặc cờ nền (224 bước).

## Giá

- Chỉ cần sprite nhìn thấy hoặc nền đổi, bộ hợp thành dựng lại cả màn: giải mã JPEG nền (máy này 130–170ms) → dải chính văn →
  sprite → màn tối. Đi hết cốt truyện, việc này xảy ra **5837 lần / 12968 bước — khoảng 45%**, trong đó khoảng 1191 lần đến từ
  chuyển cảnh (nền).
- Tức là dưới quy tắc chặt, cứ khoảng hai lần "bàn giao người nói" thì phải trả thêm một lần hợp thành lại cả màn. Cùng một nhân vật nói liên tục thì sprite
  không đổi, giá rất nhỏ; đắt là **chuyển qua lại**.
- Cách sửa trực quan nhất — cache nền sạch bên dưới hình chữ nhật sprite, chỉ vẽ lại vùng đó — cần 168 × 252 × 2 = 84KB
  (giới hạn sprite của tác phẩm này). Đó đúng là bộ đệm giải mã sprite 84KB mà bản chuyển giao kiểu ATRI cố ý bỏ đi để chừa dư địa, trên bo 8MB
  không PSRAM không chứa nổi. Quy tắc này và ngân sách bộ nhớ thật ra là cùng một quyết định.

## Những núm đáng thử theo thứ tự

1. **Giữ dính trong một cảnh.** Hiện từ câu đầu tiên gọi tên nhân vật sở hữu, cho đến hết cảnh này; chỉ nền và
   cờ CG mới đổi được nó. Bản chuyển giao nguồn làm đúng vậy, xóa được phần lớn chuyển qua lại.
2. **Hạ giới hạn sprite.** Kích thước cache là `w × h × 2`; giới hạn 120 × 180 (43KB) làm cache gánh được,
   đổi lại sprite nhỏ hơn.
3. **Chỉ vẽ lại cục bộ khi có đệm nền sạch.** Không có cache thì hợp thành lại cả màn là lựa chọn đúng duy nhất; vẽ lại cục bộ cần
   lấy lại được pixel gốc.

**Quyết định việc này trước khi làm giao diện**: giữa "sprite theo người nói" và "sprite để đến đổi cảnh", trên phần cứng này là khác biệt vài chục mili giây
mỗi câu, mà trong ảnh chụp hoàn toàn không nhìn ra.

## Liên quan

- [`on-device-game-ai-wall-clock-budget.vi.md`](on-device-game-ai-wall-clock-budget.vi.md)
  — cùng thói quen: quy đổi một tính năng thành chi phí thời gian thực rồi mới phát hành.
- [`display-refresh-and-deep-sleep.vi.md`](display-refresh-and-deep-sleep.vi.md) — giá làm mới panel
  trên bo này, và việc vẽ lại cả khung gồm những gì.
