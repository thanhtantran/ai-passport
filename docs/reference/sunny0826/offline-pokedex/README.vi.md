<p align="right">
  <strong>Tiếng Việt</strong> · <a href="README.md">English</a>
</p>

# Bách khoa toàn thư Pokémon ngoại tuyến

Bách khoa toàn thư Pokémon hoàn toàn ngoại tuyến biến AI Passport thành máy tra cứu bỏ túi: Quốc gia toàn thư 1..1025 (thế hệ I–IX)
cùng sprite pixel, dữ liệu cơ bản, mô tả và tiếng kêu tất cả nhúng trong firmware, không cần nối mạng.

## Thông tin phát hành

- **Tiêu đề**: Bách khoa toàn thư Pokémon ngoại tuyến
- **Giới thiệu**: Biến AI Passport thành một máy tra cứu Pokémon bỏ túi: thế hệ I đến IX tổng 1025 loài đều nhét vào túi,
  không nối mạng vẫn xem bất cứ lúc nào. Khởi động vào menu chính phong cách pixel, chọn "Pokédex" để bắt đầu lật: phím lên xuống duyệt
  từng loài, nhấp đôi một lần nhảy 10 loài, nhấn giữ nhảy thẳng tới thế hệ trước/sau; nhấn OK còn nghe được tiếng kêu thật của
  Pokémon đó. Mỗi loài đều có hình nhỏ pixel, nhãn thuộc tính, chiều cao cân nặng và mô tả, giao diện toàn thư điện tử màu xanh cổ điển
  lật lên như cầm một máy tra cứu thật. Bản ghi đã xem và con lần cuối xem đến sẽ tự động lưu, mất điện cũng không mất.

## Chức năng

- **1025 loài nhúng đủ**: dữ liệu cơ bản của Quốc gia toàn thư 1..1025 (thế hệ I–IX), mô tả tiếng Anh và sprite pixel 48×48
  đều nhúng trong ảnh firmware; ứng dụng hoàn toàn không đụng Wi-Fi và HTTP.
- **Phát tiếng kêu**: nhấp một lần OK phát tiếng kêu của Pokémon hiện tại, giải mã từ dòng Opus nhúng trong phân vùng tài nguyên riêng.
- **Bản ghi đã xem**: duyệt tức đánh dấu "đã xem", chân trang hiển thị số đã xem, lần mở máy sau khôi phục đúng con lần trước xem đến.
- **Giao diện toàn thư cổ điển**: màn toàn thư điện tử màu xanh, tô sáng xanh bạc hà, sprite tiền trộn (không viền trắng), chip
  số/tên/thuộc tính, bảng chiều cao cân nặng và mô tả toàn thư.
- **Giảm sáng khi rảnh**: 60 giây không phím sẽ giảm đèn nền, phím bất kỳ khôi phục.
- **Hiển thị pin**: phần trăm pin thời gian thực trong thanh tiêu đề màu tối.

## Tương tác

Chọn thẻ "Pokédex" trong menu chính phong cách pixel để vào; nhấn giữ OK quay về menu từ bất kỳ trang nào. Trong trang toàn thư:

- **UP/DOWN (nhấp)**: loài trước/sau (±1).
- **UP/DOWN (nhấp đôi)**: nhảy ±10 loài.
- **UP/DOWN (nhấn giữ)**: nhảy tới mục đầu của thế hệ trước/sau.
- **OK (nhấp)**: phát tiếng kêu hiện tại.

## Nguồn

- Kho: `sunny0826/ai-passport`, nhánh `feature/ble-artwork`
  (<https://github.com/sunny0826/ai-passport/tree/feature/ble-artwork>).
- Đã phát hành lên cộng đồng, dự án `community-ef164568`; bìa ghi là
  `offline-pokedex-cover.png` (PNG, 1152×1536, 3:4) — chỉ là metadata phát hành,
  ảnh lưu cùng bài phát hành cộng đồng.
- Dữ liệu, sprite và tiếng kêu lấy từ [PokeAPI](https://pokeapi.co/) (CC-BY 4.0),
  nhúng bằng `tools/gen_pokedex_static.py` và `tools/gen_pokedex_cries.py`.
