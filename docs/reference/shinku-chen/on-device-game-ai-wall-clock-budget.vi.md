<p align="right">
  <strong>Tiếng Việt</strong> · <a href="on-device-game-ai-wall-clock-budget.md">English</a>
</p>

# Ngân sách thời gian thực cho AI chơi cờ trên thiết bị

Kinh nghiệm rút ra từ lần phát hành **Bốn quân liên tiếp**: đối thủ máy của nó phải tìm kiếm trên bàn 10 × 7 trên ESP32-C3 không PSRAM.

## Đừng dùng số node để giới hạn thời gian tìm kiếm

Phiên bản đầu dùng một giới hạn số node cố định. Đo trên thiết bị, 150.000 node mất khoảng 11 giây — khoảng 15.000 node/giây, chậm hơn ước lượng trên máy tính một bậc, vì đây là nhân RISC-V đơn phát, mã còn chạy trong bộ đệm flash. Đồng thời nó bỏ đói tác vụ rảnh đủ lâu để kích hoạt watchdog.

Cách sửa là đổi sang **giới hạn thời gian thực** và để độ sâu tự thích ứng: lặp sâu dần từ độ sâu 2, luôn giữ kết quả đầy đủ của tầng trước làm đáp án, mỗi bước ngân sách khoảng nửa giây. Trên bo mạch này khoảng tương ứng 8k–12k node, đã là đối thủ giải trí ra dáng; đổi sang bo nhanh hơn hay chậm hơn sẽ tự động tìm sâu hơn hay nông hơn, chứ không treo.

## Nhường CPU, và chọn độ hạt kiểm tra phù hợp

Tác vụ ngốn CPU có độ ưu tiên cao hơn idle chạy liên tục vài giây sẽ kích hoạt task watchdog, nên mỗi N node trong lúc tìm kiếm gọi lại tầng nền tảng một lần: `vTaskDelay(1)` cho tác vụ rảnh chạy, đồng thời so thời gian hiện tại với thời điểm hạn; trả về false là bỏ tầng này, dùng kết quả đầy đủ của lần trước.

N nên chọn theo tốc độ node đo thực tế, chứ không theo cảm tính: ở đây 4.096 node tương đương vượt 270ms, nên đổi thành 1.024 node (vượt khoảng 70ms, chi phí nhường chỉ dưới 2%).

## Tầng tìm kiếm không phụ thuộc nền tảng, độ khó là quyết định sản phẩm

Bản thân tìm kiếm không phụ thuộc ESP-IDF: ngân sách thời gian, đồng hồ, hành động nhường đều tiêm vào qua cấu trúc options, nhờ đó mô-đun này chạy được host test — unit test dùng tìm kiếm xác định với ngân sách tắt để khẳng định "thắng trong một bước" "phải chặn", và chạy tự đấu trọn trận.

Độ khó biểu đạt bằng **tỷ lệ sai**, chứ không hạ độ sâu tìm kiếm. Tìm kiếm nông không yếu hơn thật, nó chỉ không nhìn thấy mối đe dọa, trông như bị hỏng; trước khi phán "thắng trong một bước/phải chặn" thì đi ngẫu nhiên một bước với xác suất cố định, vừa tạo được đối thủ rõ ràng thắng được, vừa vẫn trừng phạt sai lầm rõ ràng.

Mô hình, hình học, máy trạng thái menu và tìm kiếm đều được host test bao phủ; trên thiết bị mỗi bước khoảng nửa giây, cảm giác là "đang suy nghĩ" chứ không "bị treo".
