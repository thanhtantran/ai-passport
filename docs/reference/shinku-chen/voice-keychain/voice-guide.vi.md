<p align="right">
  <strong>Tiếng Việt</strong> · <a href="voice-guide.md">English</a>
</p>

# Hướng dẫn Móc khóa hiệu ứng âm thanh

Tài liệu này giải thích sản phẩm **Móc khóa hiệu ứng âm thanh** dùng tư liệu giọng nói thế nào: âm thanh gốc đặt ở đâu, cách nén và đóng gói,
cũng như cách build và nạp firmware cùng phân vùng dữ liệu của nó.

## Tư liệu gốc

Âm thanh gốc nằm ở `assets/project/<thư mục>/*.mp3|ogg|wav`. Mỗi thư mục tương ứng một mục cấp cao nhất trong giao diện móc khóa; mỗi file
âm thanh tương ứng một đoạn hiệu ứng âm thanh có thể chọn. Tên thư mục và tên file sẽ hiển thị trong giao diện, hãy giữ chúng dễ đọc.

- Tư liệu gốc là tư liệu của người dùng; trước khi nộp file gốc nên ghi lại nguồn và giấy phép phân phối lại. Kho mã này nghiêng về chỉ giữ
  sản phẩm sau chuyển mã (xem dưới đây), để giữ tinh gọn và tránh đóng gói nhị phân gốc.
- Ký tự không phải BMP trong tên file (như emoji `🐦`) sẽ được bộ chuyển mã thay bằng chữ Hán dễ đọc, vì phông tập con CJK nhúng không có glyph tương ứng.

## Pipeline chuyển mã

Sau khi thêm hoặc sửa âm thanh gốc thì chạy bộ chuyển mã, cần `ffmpeg` có bộ mã hóa `libopus`, và môi trường Python có `numpy` và `miniaudio`:

```bash
pip install numpy miniaudio     # Lần đầu
python tools/encode_opus.py
```

Script thực hiện trên từng đoạn:

1. Dùng `miniaudio` giải mã mp3/ogg/wav và lấy mẫu lại 16 kHz đơn kênh.
2. Lọc thông thấp (băng thông giọng nói khoảng 4 kHz) và cắt khoảng lặng đầu cuối.
3. Dùng `ffmpeg` (libopus) mã hóa thành Opus 8 kbps, ghi thành dòng gói Opus thô (mỗi gói = 2 byte độ dài little-endian + một khung Opus).
4. Ghi `assets/audio/dirNN/clipMM.opus`, cập nhật `assets/audio/voice_index.json`, sinh lại `main/voice_index.h` (bảng đường dẫn/tên tiếng Trung/độ dài lúc biên dịch cho firmware), và đóng gói `voicefs.img` bằng `spiffsgen.py` của ESP-IDF.

Firmware giải mã từng khung trong tác vụ riêng và ghi PCM ra đầu ra âm thanh. Bộ mã hóa IMA-ADPCM cũ (`encode_voice.py`) được giữ trong kho mã
như lịch sử quyết định đã ghi lại; đường giao hàng thực tế là Opus.

## Bố cục lưu trữ

`partitions.csv` thêm một phân vùng dữ liệu SPIFFS riêng:

```csv
voicefs, data, spiffs, 0x210000, 0x5F0000,
```

Firmware dùng `esp_vfs_spiffs_register` mount nó vào `/voices`, và đọc từng đoạn bằng `fopen`/`fread` thông thường. SPIFFS là thành phần
có sẵn của ESP-IDF, nên không cần Managed Component bên ngoài. `voicefs.img` chính là nội dung phân vùng đó; so với phân vùng khoảng
5,94 MB (0x5F0000) thì nó rất nhỏ (hiệu ứng âm thanh sau mã hóa chỉ vài trăm KB).

## Build và nạp

Build firmware ứng dụng như bình thường. Phân vùng dữ liệu được nạp riêng với ảnh ứng dụng hợp nhất:

```bash
# Ứng dụng + bootloader + bảng phân vùng
idf.py -p <cổng> flash
# Phân vùng dữ liệu (tư liệu giọng nói) — nạp voicefs.img vào offset voicefs
python -m esptool --chip esp32c3 -p <cổng> write_flash 0x210000 assets/audio/voicefs.img
```

Lần khởi động đầu mount với `format_if_mount_failed = true`, nên phân vùng dữ liệu trống sẽ tự định dạng trước khi đọc.

## Cập nhật tư liệu

Khi thêm, đổi tên hoặc xóa âm thanh gốc:

1. Đưa file vào `assets/project/<thư mục>/`.
2. Chạy `python tools/encode_opus.py` để sinh lại từng đoạn, `voice_index.h` và `voicefs.img`.
3. Build lại firmware (bảng `voice_index.h` đã đổi) và nạp lại phân vùng dữ liệu.
