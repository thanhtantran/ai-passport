<p align="right">
  <strong>Tiếng Việt</strong> · <a href="README.md">English</a>
</p>

# Móc khóa hiệu ứng âm thanh (Voice Keychain)

Một móc khóa hiệu ứng âm thanh, biến AI Passport thành máy phát hiệu ứng âm thanh bỏ túi. Bật máy là phát ngay hàng chục gói nhân vật,
hàng trăm đoạn âm tiếng Trung — jojo, mèo meme, Lưu Hoa Cường, Hakimi, Nai Long, kiếm ma Tiểu Minh… bấm một phím là có tiếng.

## Thông tin phát hành

- **Tiêu đề**: Móc khóa hiệu ứng âm thanh (Voice Keychain)
- **Mô tả**: Một móc khóa hiệu ứng âm thanh, biến AI Passport thành máy phát hiệu ứng âm thanh bỏ túi; nhấn OK để phát hàng trăm đoạn âm
  tiếng Trung trong hàng chục gói nhân vật.
- **Bìa**: `voice-keychain-cover.png` (PNG, 1024×1024).

## Chức năng

- **Danh mục nhân vật**: duyệt toàn bộ gói nhân vật bằng danh sách cuộn được, mỗi gói nhân vật là một nhóm âm thanh (như jojo, MC,
  mèo meme, Lưu Hoa Cường, Lưu Hải Trụ, Kachumi Michelle, Lulu, meme Ấn Độ, Chiikawa, Hakimi, Nai Long,
  Bảo Bảo Đõ Đõ Sấm Sét, Tiểu Đoàn Đoàn, kiếm ma Tiểu Minh).
- **Danh sách đoạn**: vào gói nhân vật, duyệt các đoạn âm trong đó theo tên.
- **Phát một phím**: nhấn OK phát đoạn đã chọn; giải mã tích hợp phát âm Opus 16kHz đơn kênh.
- **Menu thiết lập** (nhấn giữ OK): hiển thị phần trăm và điện áp pin hiện tại, và điều chỉnh âm lượng phát.

## Cách tương tác

Cả máy điều khiển bằng ba phím. Thanh trên hiển thị tiêu đề, trang chủ phía phải hiển thị phần trăm pin (như `97%`).

- **UP / DOWN**: chọn lên xuống.
- **OK**: vào danh mục / chọn đoạn / phát.
- **OK nhấn giữ**: mở thiết lập, hoặc quay lại.

Đoạn quá dài sẽ cuộn ngang để hiển thị đầy đủ; dòng đang chọn được tô sáng màu xanh.

## Mã nguồn

- **Mã nguồn**: <https://github.com/Shinku-Chen/ai-passport/tree/feature/voice-keychain>,
  file điểm vào `main/voice_app.c` (chỉ mục đoạn trong `main/voice_index.h`)

Âm Opus lưu trong phân vùng dữ liệu SPIFFS `voicefs` (`esp_vfs_spiffs_register`, mount tại
`/voices`, nạp tại `0x210000`), đọc bằng đường chuẩn POSIX `fopen`/`fread`; ứng dụng
nạp bằng ảnh firmware hợp nhất, phân vùng dữ liệu cần nạp riêng.

## Bìa

`voice-keychain-cover.png` (PNG, 1024×1024), thể hiện màn hình thiết bị hiển thị danh mục nhân vật,
xung quanh là các móc khóa đồ chơi và đồ chơi bấm mà ứng dụng này có thể phát.
