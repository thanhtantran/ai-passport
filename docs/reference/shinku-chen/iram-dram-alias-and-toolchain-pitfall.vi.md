<p align="right">
  <strong>Tiếng Việt</strong> · <a href="iram-dram-alias-and-toolchain-pitfall.md">English</a>
</p>

# Đổi toolchain mới, firmware không khởi động được: IRAM và DRAM là cùng một miếng SRAM

Bài này ghi lại một lần xử lý "trông như bug heap, thật ra là thay đổi bố cục bộ nhớ" trên firmware **Pocket Intercom** v1.13 (2026-10-03). Kết luận là chung: **trên ESP32-C3, IRAM và DRAM là hai địa chỉ của cùng một miếng SRAM vật lý**, nên ứng dụng nào cũng gặp chuyện tương tự.

> **Trạng thái kiểm chứng.** Kích thước đoạn, địa chỉ ký hiệu và điểm bắt đầu heap đọc từ ELF của hai bản build cục bộ (`objdump -h`, `nm`),
> lần lỗi và lần sửa mỗi lần có một log khởi động trên thiết bị thật. Kết luận đo trên một thiết bị, một firmware; điều "mã IRAM phình ra = heap ít đi"
> đến từ chính script liên kết, không liên quan ứng dụng cụ thể.

## Biểu hiện: một vòng khởi động lại kỳ lạ gắn với heap

Firmware build lại cục bộ lần nào khởi động cũng sụp:

```
E (703) NimBLE: Failed to allocate memory for ble_store_config_vars
assert failed: ble_store_config_init ble_store_config.c:1227 (0)
```

Lần cấp phát thất bại rất nhỏ, mà dòng log trước đó còn hiện trống vài chục KB; cùng mã nguồn đó build bằng
toolchain **được ghim trong kho mã** lại khởi động bình thường. "Mâu thuẫn" này chính là tín hiệu của **thay đổi bố cục** (chứ không phải rò rỉ).

## Vì sao thay đổi 16 byte ăn mất 4 KB heap

So kích thước đoạn giữa hai bản build cùng mã nguồn:

| Đoạn | IDF 5.5.5 + `esp-14.2.0_20260121` | IDF 5.5.3 + `esp-14.2.0_20251107` |
| --- | --- | --- |
| `.iram0.text` (mã thường trú IRAM) | 100.982 B | 96.908 B |
| `.dram0.dummy` | 101.376 B | 97.280 B |
| `.dram0.data` | 10.636 B | 10.620 B |
| `.dram0.bss` | 135.640 B | 135.584 B |
| `_heap_start` | `0x3fcbc770` | `0x3fcbb720` |

Đoạn DRAM tự dưng nhiều thêm 4 KB này hoàn toàn không phải dữ liệu. `esp32c3/sections.ld.in` của esp-idf
ghi chú cho nó như sau:

```ld
/**
 * This section is required to skip .iram0.text area because iram0_0_seg and
 * dram0_0_seg reflect the same address space on different buses.
 */
.dram0.dummy (NOLOAD):
{
  . = ORIGIN(dram0_0_seg) + _iram_end - _iram_start;
} > dram0_0_seg
```

Nên `.dram0.dummy` là **bóng của ảnh IRAM trong không gian địa chỉ DRAM**: mã trong IRAM và dữ liệu trong DRAM trên bus là hai địa chỉ,
vật lý là cùng một miếng SRAM, trình liên kết phải đẩy con trỏ vị trí của DRAM vượt qua đoạn IRAM đã chiếm. `NOLOAD` nghĩa là nó không chiếm flash,
cũng không chiếm thêm byte nào — **kích thước của nó chỉ là "mã trong IRAM đã chiếm bao nhiêu SRAM dùng chung"**.

Thế nên trên con chip này:

- **Mã IRAM tăng bao nhiêu, heap giảm bấy nhiêu**, tương ứng một một. Không cấu hình nào lấy lại được 4 KB đó, chỉ có thể dời mã
  ra khỏi IRAM (hoặc biên dịch nhỏ hơn).
- GCC mới hơn nhả ra thêm một chút mã IRAM là đủ khiến firmware vốn khởi động được không lên nổi. Lần này toolchain mới thêm
  **4.074 B** mã IRAM, mà khối rảnh liền mạch lớn nhất lúc chạy của thiết bị chỉ khoảng **8,7 KB**, lần cấp phát lúc khởi động
  thất bại thẳng.

## Toolchain đi theo phiên bản IDF

Hai bản build khác nhau ở bản vá IDF, mà `tools.json` của IDF quyết định dùng trình biên dịch nào: 5.5.3 chọn
`esp-14.2.0_20251107`, 5.5.5 chọn `esp-14.2.0_20260121`. Nên **ghim phiên bản IDF đồng thời cũng ghim toolchain** — mà nâng bản vá trong cùng dòng phiên bản nhỏ
vẫn có thể đổi mã sinh ra, ép hết heap.

## Kiểm tra trước khi nạp (không cần nối thiết bị)

```bash
# Kích thước đoạn: ảnh IRAM và bóng của nó trong DRAM
riscv32-esp-elf-objdump -h build/<app>.elf | awk '$2 ~ /\.iram0\.text|\.dram0\.dummy|\.dram0\.data|\.dram0\.bss/'

# Heap sẽ bắt đầu từ đâu
riscv32-esp-elf-nm build/<app>.elf | grep -E " (_heap_start|_bss_end)$"
```

Lấy mấy con số này so với "lần build bạn xác nhận khởi động được". Coi `_heap_start` là khế ước: nó lùi bao nhiêu,
heap mất bấy nhiêu, mà thiết bị này không có chút dư địa nào để hấp thụ.

## Quy tắc thực hành

1. Ghim **đúng** phiên bản IDF mà CI và release đã phát hành dùng, dựng lại bằng cùng môi trường; đừng dùng "bản vá mới hơn
   biên dịch được".
2. Mọi firmware build ở môi trường khác, trước khi nạp hãy so `.iram0.text` và `_heap_start`; chênh vài KB là quyết định
   thiết bị này có lên nổi hay không.
3. Coi mọi `IRAM_ATTR` là đang tiêu heap (trên chip này đúng là vậy): chỉ đặt ngắt và mã "phải chạy trong lúc tắt cache flash".
4. Nếu heap rảnh trông vẫn khỏe mà cấp phát lúc khởi động lại thất bại, trước tiên nghi bố cục chứ không nghi heap: **đọc kích thước đoạn trước,
   rồi mới thêm probe vào bộ cấp phát**.

## Kinh nghiệm liên quan

- [BLE đưa giọng nói lên mạng để điện thoại lo phần kết nối](ble-voice-uplink-and-pairing.vi.md)
- [Lưu trữ Pocket Intercom](intercom/README.vi.md)
