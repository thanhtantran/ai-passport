<p align="right">
  <strong>Tiếng Việt</strong> · <a href="README.md">English</a>
</p>

# Bốn quân liên tiếp (Connect Four)

Bốn quân liên tiếp màn ngang trên AI Passport. Xoay ngang thiết bị, đặt quân trên bàn 10 cột × 7 hàng: có thể đấu với máy (ba mức độ), cũng có thể hai người thay nhau chơi trên cùng một thiết bị.

## Thông tin phát hành

- **Tiêu đề**: Bốn quân liên tiếp (Connect Four)
- **Giới thiệu**: văn bản gửi đi:

  > Biến AI Passport thành bàn cờ bốn quân liên tiếp bỏ túi.
  >
  > Chơi ngang: bàn 10 cột 7 hàng, phím lên/xuống chọn cột trái phải, phím OK đặt quân, ai nối được bốn quân trước thì thắng.
  >
  > · Chọn người đi trước: người chơi đi trước, hoặc để máy đi trước (khởi động nó sẽ tự đặt quân).
  > · Đấu người–máy chia ba mức thấp, trung, cao: muốn thắng nhẹ nhàng chọn mức thấp, muốn đấu nghiêm túc chọn mức cao.
  > · Cũng có thể hai người thay nhau chơi trên cùng một thiết bị, ván này nối ván kia.
  > · Trước khi đặt quân có thể chọn cách xem trước: hiển thị quân này thật sự rơi vào ô nào, hoặc chỉ gợi ý ở hàng trên cùng.
  > · Đổi cột, đặt quân, thắng thua đều có âm thanh; để rảnh một lát sẽ tự tắt màn hình tiết kiệm điện, nhấn phím bất kỳ để tiếp tục.
  >
  > Nhấn giữ OK có thể quay về màn hình thiết lập bất cứ lúc nào, đổi chế độ, độ khó hoặc cách xem trước.

- **Phân loại**: games
- **Bìa**: `comm_cover.png` (PNG, 1152 × 1536, 3:4) — chỉ ghi metadata phát hành, ảnh bìa không vào kho mã này.
- **Mã nguồn**: <https://github.com/Shinku-Chen/ai-passport>

## Chức năng

- **Bật máy vào thẳng trò chơi**: firmware mở màn hình thiết lập riêng, không có menu kiểm thử, cũng không dùng mạng.
- **Bàn 10 cột × 7 hàng**: 70 ô, ngang, dọc, hai đường chéo đều nối bốn quân được thắng; bốn quân thắng được thêm vòng tô sáng, bàn đầy là hòa.
- **Ba chế độ**: `HUMAN vs AI` (người đi trước), `AI vs HUMAN` (máy đi trước, khởi động đặt quân ngay) và `TWO PLAYERS` (hai người cùng máy thay nhau, thanh trạng thái nhắc lượt ai); hai chế độ máy chỉ khác người đi trước.
- **Ba độ khó**: thấp, trung, cao. Mỗi bước đều giới hạn theo ngân sách thời gian tìm kiếm, máy luôn đặt quân trong 1 giây; độ khó thấp/trung có tỷ lệ sai cố định nhường, người mới cũng thắng được.
- **Xem trước đặt quân tùy chọn**: hiển thị điểm rơi thật của quân này, hoặc chỉ gợi ý ở hàng trên cùng của cột đã chọn.
- **Âm thanh**: đổi cột, đặt quân, thắng, thua, hòa mỗi loại có tiếng nhắc; âm thanh tổng hợp thời gian thực, không chiếm lưu trữ.
- **Tự ngủ sâu khi rảnh**: màn hình thiết lập rảnh 60 giây, trong trận rảnh 180 giây sẽ hiện `SLEEPING` và vào ngủ sâu; nhấn phím bất kỳ đánh thức, đánh thức xong về màn hình thiết lập.
- **Hiển thị pin**: góc trên phải hiện phần trăm pin thời gian thực, dưới 20% chuyển đỏ, đọc không được hiện `--`.

## Tương tác

Ba phím điều khiển toàn bộ ứng dụng. Hãy đặt thiết bị theo chiều ngang cạnh dài, phím "lên" lúc này nằm ở phía tay phải.

Màn hình thiết lập:

- **Lên / Xuống**: chọn dòng (`MODE`, `LEVEL`, `PREVIEW`, `START`).
- **OK**: đổi giá trị dòng hiện tại; con trỏ trên `START` thì bắt đầu trận đấu. Giá trị `MODE` là `HUMAN vs AI` / `AI vs HUMAN` / `TWO PLAYERS`; chế độ hai người thì dòng `LEVEL` không dùng được.

Trong trận:

- **Lên / Xuống**: di chuyển cột đặt quân trái phải.
- **OK**: đặt quân ở cột đã chọn.
- **Nhấn giữ OK**: quay về màn hình thiết lập (trận hiện tại hủy).

Sau khi phân thắng thua:

- **OK**: chơi thêm ván với cùng bộ thiết lập.
- **Nhấn giữ OK**: quay về màn hình thiết lập.

Thời gian phím: nhấn ngắn hơn 120ms không có hiệu lực; giữ 300ms kích hoạt hành động nhấn giữ.

## Mã nguồn

- Kho: `Shinku-Chen/ai-passport` nhánh `feature/connect-four`
  (<https://github.com/Shinku-Chen/ai-passport/tree/feature/connect-four>),
  release `v1.6.0-connect-four`.
- Đã phát hành lên chợ cộng đồng, mã dự án `community-7dc95814`.
