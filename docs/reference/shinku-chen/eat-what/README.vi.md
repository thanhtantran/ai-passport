<p align="right">
  <strong>Tiếng Việt</strong> · <a href="README.md">English</a>
</p>

# Hôm nay ăn gì (What to Eat Today)

Vòng xoay món ăn điều khiển bằng phím, biến AI Passport thành vòng quay nhỏ "hôm nay ăn gì" của bạn. Giữ một phím,
nhìn vòng đề xuất quay; nhả tay là dừng đúng thứ bạn muốn ăn.

## Thông tin phát hành

- **Tiêu đề**: Hôm nay ăn gì / What to Eat Today
- **Mô tả**: Biến AI Passport thành vòng quay nhỏ "hôm nay ăn gì" — giữ một phím, nhìn vòng
  đề xuất bữa trưa quay; giữ phím khác để quay qua các món ăn đa dạng. Nhả tay là dừng đúng thứ bạn muốn ăn, khi lưỡng lự không
  biết ăn gì thì rất chữa lành, cũng hợp để mọi người thay nhau quyết định trong buổi họp mặt.

## Chức năng

- **Khởi động thẳng vào ứng dụng**: firmware bật lên vào thẳng vòng xoay, không có menu chính.
- **Hoạt ảnh hướng dẫn bữa trưa** (giữ phím trên): phát lặp gợi ý "Bữa trưa hôm nay ăn gì nhỉ?" (10 fps).
- **Hoạt ảnh bộ chọn món** (giữ phím dưới): lặp qua nhiều lựa chọn món (20 fps).
- **Nhả là dừng**: thả phím dừng ở khung hiện tại.
- **Hiển thị pin**: góc trên phải hiện phần trăm pin thời gian thực, làm mới mỗi 2 giây; pin thấp (<20%) chuyển đỏ.
- **Tự tắt máy**: 2 phút không có thao tác phím sẽ tắt đèn nền và vào ngủ sâu (phím bất kỳ đánh thức).

## Tương tác

Ba phím điều khiển toàn bộ ứng dụng; góc trên phải hiển thị pin.

- **Phím trên (giữ)**: lặp hoạt ảnh "hướng dẫn bữa trưa".
- **Phím dưới (giữ)**: lặp hoạt ảnh "bộ chọn món".
- **Nhả**: dừng ở khung hiện tại.
- **OK (nhấp một lần)**: chuyển giữa bộ kết xuất vẽ lại cục bộ LVGL và bộ kết xuất nhanh cục bộ + xen kẽ
  (dùng để A/B so tốc độ làm mới và rách hình).

## Mã nguồn

- Kho: `Shinku-Chen/ai-passport`, nhánh `feature/cheerful-goodall`
  (<https://github.com/Shinku-Chen/ai-passport/tree/feature/cheerful-goodall>).
- Đã phát hành lên cộng đồng, mã dự án `community-3299e0e9`.
