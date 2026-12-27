<p align="right">
  <strong>Tiếng Việt</strong> · <a href="environment-setup.md">English</a>
</p>

# Khởi tạo môi trường cho AI Agent

Tài liệu này giúp AI agent hoàn tất việc thiết lập môi trường trên một checkout mới, không phụ thuộc vào hàm shell riêng của nhà phát triển, đường dẫn tuyệt đối, IDE hay ESP-IDF cài sẵn. Dự án yêu cầu ESP-IDF 5.5.3 tương ứng với ESP32-C3.

## Ràng buộc thực thi của Agent

Trước khi cài đặt bất cứ thứ gì:

1. Trong checkout đã có, hãy chạy `git status --short --branch` và giữ nguyên mọi thay đổi của người dùng.
2. Phát hiện hệ điều hành và kiến trúc; trước khi tải môi trường mới, kiểm tra xem đã có ESP-IDF được kích hoạt chưa.
3. Chỉ tái sử dụng bản cài đặt sẵn có khi `idf.py --version` in ra `ESP-IDF v5.5.3`. Các phiên bản khác phải được cài song song, không được ghi đè.
4. Trước khi dùng `sudo`, cài gói hệ thống, ghi ra thư mục ngoài kho mã, thay đổi nhóm người dùng hoặc tải qua mạng bị hạn chế, hãy xin phép người dùng.
5. Không được sửa tệp khởi động shell, cấu hình Git toàn cục, proxy, kiểm tra chứng chỉ hay cấu hình trình quản lý gói nếu chưa có sự cho phép rõ ràng của người dùng.
6. Không được coi alias shell riêng của máy là lệnh bắt buộc.
7. Ưu tiên nguồn chính thức thượng nguồn và dịch vụ tải xuống do Espressif vận hành; không được lặng lẽ chuyển sang mirror chưa được xác minh.

Trước hết hãy thực hiện khảo sát chỉ đọc:

```bash
uname -s
uname -m
command -v idf.py || true
idf.py --version 2>/dev/null || true
printf 'IDF_PATH=%s\n' "${IDF_PATH:-}"
git status --short --branch
```

Nếu môi trường đúng đã được kích hoạt, chuyển thẳng đến [Khởi tạo checkout](#初始化-checkout).

## Chọn tuyến tải xuống

Mặc định sử dụng tuyến quốc tế. Dùng tuyến Trung Quốc đại lục khi người dùng yêu cầu rõ ràng, hoặc khi truy cập trực tiếp GitHub/Registry không khả dụng hay quá chậm. Biến mirror chỉ có hiệu lực trong terminal hiện tại hoặc cho một lệnh duy nhất.

| Nội dung tải xuống | Tuyến quốc tế mặc định | Tuyến chính thức Trung Quốc đại lục |
| --- | --- | --- |
| Mã nguồn ESP-IDF | GitHub `espressif/esp-idf` | Mirror dịch vụ Git của Espressif (`git.espressif.com.cn`), hoặc mirror Gitee kèm `esp-gitee-tools` |
| Kho lưu trình biên dịch và công cụ | GitHub Release Assets | `dl.espressif.cn/github_assets` |
| Managed Components | Lưu trữ mặc định của ESP Component Registry | `components-file.espressif.cn` |
| Kho mã của dự án hiện tại | URL do người dùng cung cấp | Mirror của cùng kho mã do người dùng cung cấp |

Không được tự bịa địa chỉ mirror cho dự án hiện tại. Nếu URL kho mã do người dùng cung cấp không truy cập được, hãy hỏi địa chỉ mirror hoặc kho lưu trữ đã được cho phép.

Mirror dịch vụ Git của Espressif lưu trữ toàn bộ lịch sử `esp-idf` và tất cả các kho mã mô-đun con của v5.5.3
(`espressif/esp32-wifi-lib`, `espressif/esp-lwip`, `ThrowTheSwitch/CMock`, v.v.).
Vì các mục `.gitmodules` của v5.5.3 đều là URL tương đối, sau khi clone kho cha từ mirror đó, mỗi
mô-đun con sẽ tự động được phân giải về cùng mirror mà không cần bước viết lại mirror riêng. Checkout
clone từ mirror hoàn toàn giống với bản clone từ GitHub: hãy đối chiếu commit của tag trùng với
`https://github.com/espressif/esp-idf/releases/tag/v5.5.3` (hiện tại là
`b31fcc7a314a44ad992b58f589f7d1d8a4fadff6`).

Các script cài đặt mirror cũ đôi khi ghi một quy tắc chuyển hướng `insteadOf` toàn cục theo từng kho mã
(`jihulab.com/esp-mirror/...`, hoặc công tắc
`git config --global url."https://jihulab.com/esp-mirror/".insteadOf`).
Mục theo từng kho mã cụ thể hơn bất kỳ công tắc chung nào và sẽ lặng lẽ chuyển hướng các mô-đun con đến
nguồn trả về 404 hoặc hết thời gian chờ. Khi việc kéo mô-đun con thất bại vì lý do này, hãy kiểm tra và
dọn dẹp phần còn sót lại sau khi được người dùng cho phép, thay vì mù quáng thử lại:

```bash
git config --global --get-regexp 'url\..*jihulab'
# Dọn dẹp cần được người dùng cho phép: unset từng mục một; chỉ xóa công tắc chung sẽ để lại các mục theo kho vẫn chuyển hướng mô-đun con.
```

## Cài đặt phụ thuộc trên máy chủ

### Ubuntu và Debian

Sau khi được cho phép thay đổi hệ thống:

```bash
sudo apt-get update
sudo apt-get install -y git wget curl flex bison gperf python3 \
    python3-pip python3-venv cmake ninja-build ccache libffi-dev \
    libssl-dev dfu-util libusb-1.0-0 build-essential
```

### Fedora và các bản phân phối liên quan

```bash
sudo dnf install -y git wget curl flex bison gperf python3 cmake \
    ninja-build ccache libffi-devel openssl-devel dfu-util libusb1-devel \
    gcc gcc-c++ make
```

### Arch Linux

```bash
sudo pacman -S --needed base-devel git wget curl flex bison gperf python \
    cmake ninja ccache dfu-util libusb
```

### macOS

Cài Xcode Command Line Tools và Homebrew trước, sau đó chạy:

```bash
xcode-select --install
brew install cmake ninja ccache dfu-util libusb python
```

`xcode-select --install` và cài đặt Homebrew đều là thay đổi trên máy chủ và có thể cần tương tác; AI không được tự chạy chúng khi chưa được người dùng cho phép.

### Windows và WSL2

Trên Windows gốc, dùng ESP-IDF Tools Installer chính thức của Espressif và chọn ESP-IDF v5.5.3. Các lệnh tiếp theo nên được chạy trong ESP-IDF PowerShell hoặc Command Prompt do trình cài đặt tạo ra; không được dịch máy móc lệnh kích hoạt POSIX sang PowerShell.

WSL2 có thể chạy quy trình biên dịch Linux. Việc nạp và theo dõi thiết bị cần chuyển tiếp thiết bị USB vào WSL; nếu không, hãy biên dịch trong WSL và nạp từ terminal Windows gốc đã kích hoạt ESP-IDF.

## Cài đặt ESP-IDF 5.5.3

Vị trí cài đặt nên nằm ngoài kho mã hiện tại và đường dẫn không được chứa dấu cách. Biến dưới đây chỉ phục vụ nhiệm vụ này và người dùng có thể ghi đè:

```bash
export AI_PASSPORT_IDF_ROOT="${AI_PASSPORT_IDF_ROOT:-${HOME}/esp/esp-idf-v5.5.3}"
```

### Tuyến quốc tế

```bash
mkdir -p "$(dirname "${AI_PASSPORT_IDF_ROOT}")"
git clone --branch v5.5.3 --recursive \
    https://github.com/espressif/esp-idf.git \
    "${AI_PASSPORT_IDF_ROOT}"
"${AI_PASSPORT_IDF_ROOT}/install.sh" esp32c3
```

Nếu quá trình clone bị gián đoạn, hãy sửa chữa checkout hiện có thay vì tải lại từ đầu:

```bash
git -C "${AI_PASSPORT_IDF_ROOT}" submodule update --init --recursive
"${AI_PASSPORT_IDF_ROOT}/install.sh" esp32c3
```

### Tuyến Trung Quốc đại lục

Các tuyến sau sử dụng kho mã và điểm tải xuống do Espressif vận hành, không sửa cấu hình Git toàn cục hay pip.

**Mirror dịch vụ Git của Espressif (ưu tiên).** Clone trực tiếp từ URL của mirror — `origin` chính là địa chỉ mirror,
các URL mô-đun con tương đối bên trong `esp-idf` (`../../espressif/...`) sẽ đều được phân giải về cùng mirror,
không cần quy tắc viết lại cũng không cần cấu hình Git toàn cục:

```bash
mkdir -p "$(dirname "${AI_PASSPORT_IDF_ROOT}")"
git clone --branch v5.5.3 --recursive \
    https://git.espressif.com.cn/espressif/esp-idf.git \
    "${AI_PASSPORT_IDF_ROOT}"
IDF_GITHUB_ASSETS=dl.espressif.cn/github_assets \
    "${AI_PASSPORT_IDF_ROOT}/install.sh" esp32c3
```

Mirror đã phát hành cùng commit tag v5.5.3 như trên GitHub
(`b31fcc7a314a44ad992b58f589f7d1d8a4fadff6`), đồng thời lưu trữ chính các kho mã mô-đun con,
vì vậy checkout thu được hoàn toàn giống với bản clone từ GitHub.

**Mirror Gitee kèm esp-gitee-tools (phương án dự phòng).**

```bash
export AI_PASSPORT_GITEE_TOOLS_ROOT="${AI_PASSPORT_GITEE_TOOLS_ROOT:-${HOME}/esp/esp-gitee-tools}"
mkdir -p "$(dirname "${AI_PASSPORT_IDF_ROOT}")"
git clone --branch v5.5.3 \
    https://gitee.com/EspressifSystems/esp-idf.git \
    "${AI_PASSPORT_IDF_ROOT}"
git clone https://gitee.com/EspressifSystems/esp-gitee-tools.git \
    "${AI_PASSPORT_GITEE_TOOLS_ROOT}"
"${AI_PASSPORT_GITEE_TOOLS_ROOT}/submodule-update.sh" \
    "${AI_PASSPORT_IDF_ROOT}"
IDF_GITHUB_ASSETS=dl.espressif.cn/github_assets \
    "${AI_PASSPORT_IDF_ROOT}/install.sh" esp32c3
```

Khi công cụ hỗ trợ Gitee báo tải xuống bị gián đoạn, hãy chạy lại lệnh mô-đun con cho cùng checkout đó. Không được trộn lẫn các mô-đun con từng phần của những phiên bản ESP-IDF khác nhau.

### Kéo mô-đun con và thời gian chờ dài

`esp-idf` v5.5.3 chứa hơn 20 mô-đun con, trong đó
(`components/esp_wifi/lib`, `components/esp_phy/lib`,
`components/bt/controller/lib_esp32c3_family`) là các thư viện biên dịch sẵn có kích thước lớn.
`git submodule update --init --recursive` có thể không in ra gì trong thời gian dài, và shell của agent
cũng thường tiêu diệt nó theo thời gian chờ cố định (ví dụ 300000 ms hoặc "exceeding timeout"), trong khi
tiến trình vẫn đang tiếp tục kéo. Hãy kiểm tra trạng thái thực trước, đừng vội cho rằng mirror đã thất bại:

- Chừng nào shell chưa báo mã thoát và `git status` vẫn chưa sạch, việc kéo mô-đun con chưa bị coi là thất bại.
  Hãy thử lại với thời gian chờ shell dài hơn, hoặc chạy ở chế độ nền cho đến khi thực sự thoát.
- Sau khi `git submodule update` bị ngắt, các mục `modified:` sẽ xuất hiện dưới
  `components/` (ví dụ `components/esp_wifi/lib`). Đây là checkout từng phần, không phải trạng thái hỏng.

Sửa chữa tại chỗ thay vì clone lại:

```bash
git -C "${AI_PASSPORT_IDF_ROOT}" submodule update --init --recursive
# Nếu status vẫn liệt kê đường dẫn mô-đun con, hãy cập nhật từng đường dẫn một:
git -C "${AI_PASSPORT_IDF_ROOT}" submodule update --init components/<đường-dẫn-trong-status>
git -C "${AI_PASSPORT_IDF_ROOT}" status --short
```

Giữ checkout sạch trước khi chạy `install.sh`; các phiên bản `idf.py` khác nhau xử lý mô-đun con chưa khởi tạo khác nhau,
và cây thư mục được cập nhật dở dang sẽ gây ra lỗi biên dịch khó lần ra.

### Sửa chữa mô-đun con lớn

`components/esp_wifi/lib` tương ứng với `espressif/esp32-wifi-lib`, là kho mã biên dịch sẵn có kích thước
rất lớn, và việc kéo đầy đủ thường vượt quá mọi giới hạn chờ hợp lý. Đừng thử lại việc kéo đầy đủ nhiều lần với thời gian chờ ngắn;
thay vào đó hãy chỉ lấy đúng commit đã được ghim:

1. Đọc commit mà `esp-idf` ghim cho đường dẫn đó:

```bash
git -C "${AI_PASSPORT_IDF_ROOT}" ls-tree HEAD components/esp_wifi/lib
# 160000 commit <sha>  components/esp_wifi/lib
```

2. Xóa thư mục dở dang và lấy nông theo đúng commit đó:

```bash
git -C "${AI_PASSPORT_IDF_ROOT}" rm -rf components/esp_wifi/lib
mkdir -p "${AI_PASSPORT_IDF_ROOT}/components/esp_wifi/lib"
cd "${AI_PASSPORT_IDF_ROOT}/components/esp_wifi/lib"
git init
git remote add origin https://github.com/espressif/esp32-wifi-lib.git
git fetch --depth 1 origin <sha-lấy-từ-ls-tree>
git checkout FETCH_HEAD
```

3. Để `git submodule update --init` ghi nhận checkout này, rồi xác minh:

```bash
git -C "${AI_PASSPORT_IDF_ROOT}" submodule update --init components/esp_wifi/lib
git -C "${AI_PASSPORT_IDF_ROOT}" status --short
```

Không được dùng `git submodule update --depth=1 <path>` cho các đường dẫn được ghim này: lệnh đó chỉ lấy nông
đầu mút nhánh mặc định, khi commit được ghim không phải đầu mút nhánh sẽ báo lỗi
`Unable to find current revision in submodule path`. Với bất kỳ đường dẫn nào sau lần sửa chữa thông thường vẫn còn dirty,
hãy chạy `git submodule deinit -f <path>` trước rồi `update --init` lại. Đường dẫn luôn lấy theo giá trị thực do
`git status` lần này in ra, đừng chép nguyên đường dẫn ví dụ.

### Kho lưu ngoại tuyến làm phương án cuối cùng

Khi đã thử lại nhiều lần mà mọi nguồn đều không truy cập được, kho lưu phát hành chính thức của Espressif là bản chụp một checkout đầy đủ
— đã chứa `.git` và toàn bộ mô-đun con của v5.5.3 — tải về giải nén là dùng ngay, không cần bất kỳ thao tác mạng hay
Git nào:

```bash
curl -fL -o /tmp/esp-idf-v5.5.3.zip \
    https://dl.espressif.com/github_assets/espressif/esp-idf/releases/download/v5.5.3/esp-idf-v5.5.3.zip
mkdir -p "$(dirname "${AI_PASSPORT_IDF_ROOT}")"
unzip -q /tmp/esp-idf-v5.5.3.zip -d "$(dirname "${AI_PASSPORT_IDF_ROOT}")"
"${AI_PASSPORT_IDF_ROOT}/install.sh" esp32c3
```

Sau khi giải nén, kho lưu tạo ra thư mục `esp-idf-v5.5.3/` (khoảng 1.8 GB). Nếu `dl.espressif.com` chậm,
có thể dùng biến thể máy chủ `dl.espressif.cn`, cả hai đều cung cấp cùng một tệp. Trước khi tái sử dụng thư mục đó làm nền cài đặt,
hãy xác minh kết quả giải nén bằng giá trị kiểm tra phát hành kèm theo kho lưu.

## Kích hoạt và xác minh ESP-IDF

Việc kích hoạt chỉ ảnh hưởng đến shell hiện tại và là phương án thay thế phổ quát cho alias cá nhân:

```bash
source "${AI_PASSPORT_IDF_ROOT}/export.sh"
idf.py --version
python --version
printf 'IDF_PATH=%s\n' "${IDF_PATH}"
```

Khi phiên bản không đúng chính xác là `ESP-IDF v5.5.3`, phải dừng lại và không được dùng phiên bản khác để sinh cấu hình dự án.

Việc kích hoạt chỉ có hiệu lực trong shell hiện tại: khi chạy `export.sh` phải dùng dạng có dấu chấm ở đầu (hoặc `source`),
không được viết `./export.sh` — cách đó sẽ chạy trong một subshell và shell hiện tại sẽ không được cấu hình thành công
(sau đó báo `IDF_PATH is not set` hoặc `idf.py: command not found`). Nếu khi cài đặt đã dùng
`IDF_TOOLS_PATH` tùy chỉnh, mỗi lần trước khi chạy `export.sh` đều phải đặt lại — script không nhớ
giá trị của phiên trước.

### Cài đặt toolchain thất bại

Khi tải xuống toolchain gặp sai lệch checksum hoặc kho lưu bị hỏng, trước hết hãy chạy lại trình cài đặt từ
checkout ESP-IDF 5.5.3 đã chọn, giữ nguyên `IDF_TOOLS_PATH` và thiết lập tuyến tải xuống. Ví dụ trên
Linux/macOS:

```bash
"${AI_PASSPORT_IDF_ROOT}/install.sh" esp32c3
```

Khi dùng tuyến Trung Quốc đại lục, hãy áp dụng `IDF_GITHUB_ASSETS` cho lần gọi này theo ví dụ trong [Chọn tuyến tải xuống](#选择下载路线).
[Trình cài đặt ESP-IDF 5.5.3](https://github.com/espressif/esp-idf/blob/v5.5.3/tools/idf_tools.py)
sẽ xác minh các kho lưu hiện có và thay thế kho lưu hỏng, thay vì xóa sạch toàn bộ bộ nhớ đệm tải xuống.

Bộ nhớ đệm tải xuống nằm ở thư mục `dist` dưới `IDF_TOOLS_PATH` thực tế. Khi không ghi đè đường dẫn, thường là
`~/.espressif/dist` trên Linux/macOS hoặc
`%USERPROFILE%\.espressif\dist` trên Windows. Đừng xóa sạch toàn bộ thư mục, vì ở đó có thể chứa các kho lưu ngoại tuyến hợp lệ
dùng chung với các phiên bản ESP-IDF khác. Nếu vẫn cần xử lý thủ công, trước hết hãy xác định chính xác kho lưu thất bại dựa trên log và đường dẫn công cụ thực tế,
sau khi được cho phép chỉ di chuyển tệp đó sang vị trí có thể khôi phục, rồi thử lại.
Trên Windows, hãy thử lại trình cài đặt chính thức, hoặc trong ESP-IDF Command Prompt chuyển vào checkout đã chọn
rồi chạy lại `install.bat esp32c3`; trong terminal đó giữ nguyên đường dẫn công cụ tùy chỉnh và thiết lập
tuyến tải xuống.

`[SSL: CERTIFICATE_VERIFY_FAILED]` trên macOS chỉ cho biết kiểm tra chứng chỉ thất bại, không thể
xác định cách sửa duy nhất. Trước hết hãy xác nhận trình thông dịch Python mà trình cài đặt thực sự dùng và nguồn cài đặt của nó,
rồi kiểm tra kho tin cậy chứng chỉ của trình thông dịch đó và proxy đã được cho phép.
[Script hỗ trợ `Install Certificates.command`](https://docs.python.org/3.13/using/mac.html#installation-steps)
thuộc quy trình cài đặt macOS của python.org, chỉ dùng cho bản cài Python tương ứng có cung cấp script đó.
Các hình thức phân phối Python khác như Homebrew có thể không cung cấp nó; hãy làm theo quy trình cấu hình chứng chỉ của chúng.
Cần được cho phép trước khi thay đổi kho tin cậy chứng chỉ; cấm vượt qua lỗi bằng cách tắt kiểm tra TLS.

Trên Apple Silicon, `tool riscv32-esp-elf has no installed versions` có thể chỉ là công cụ chưa được cài hoặc đường dẫn công cụ sai,
không thể dựa vào đó để kết luận kiến trúc không khớp. Trước hết hãy kiểm tra `IDF_TOOLS_PATH`
và chạy lại trình cài đặt ESP32-C3. Nếu xuất hiện `bad CPU type in executable`, hãy kiểm tra thêm
kiến trúc của máy chủ, shell/Python hiện tại và tệp nhị phân thất bại. ESP-IDF 5.5.3 cung cấp
[toolchain ESP32-C3 ARM64 macOS gốc](https://github.com/espressif/esp-idf/blob/v5.5.3/tools/tools.json),
nên ưu tiên sử dụng. Chỉ sau khi xác nhận bắt buộc phải dùng chương trình thực thi chỉ hỗ trợ x86-64 mới cân nhắc Rosetta,
và phải được cho phép trước khi cài đặt; nó không phải điều kiện tiên quyết thông thường của ESP32-C3.

Ở môi trường Trung Quốc đại lục, có thể tạm thời tăng tốc tải kho lưu Managed Component trong terminal hiện tại:

```bash
export IDF_COMPONENT_STORAGE_URL="https://components-file.espressif.cn"
```

Biến này chỉ thay đổi điểm cuối lưu trữ tệp thành phần; việc chọn phiên bản vẫn do `components/bsp/idf_component.yml` và `dependencies.lock` đã commit quyết định.

## Lấy dự án

Nếu agent chỉ được cung cấp địa chỉ kho mã mà chưa có checkout:

```bash
git clone <repository-url> ai-passport
cd ai-passport
git status --short --branch
```

Phải dùng nguyên văn URL do người dùng cung cấp, không được nhúng thông tin xác thực vào URL, in ra token hay ghi thông tin xác thực vào tệp trong kho mã.

<a id="初始化-checkout"></a>
## Khởi tạo checkout

Khi biên dịch lần đầu tại thư mục gốc của kho mã, ưu tiên chạy cổng kiểm tra firmware. Nó sẽ sinh ra và xác minh
hình ảnh firmware hợp nhất dùng cho giao hàng và nạp firmware:

```bash
./tools/validate.sh --firmware
```

Chỉ dùng `idf.py set-target esp32c3` và `idf.py build` khi cần biên dịch phát triển tăng dần.
Trước khi chạy `set-target` trong workspace đã có, cần kiểm tra và giữ lại cấu hình cục bộ có chủ đích, vì nó có thể
đổi tên `sdkconfig` hiện có, đang bị bỏ qua thành `sdkconfig.old`.

`idf.py fullclean` chỉ xóa đầu ra biên dịch, không thể đồng bộ hoàn toàn `sdkconfig` hiện có với các giá trị mặc định mới.

Lần biên dịch đầu tiên sẽ tải các phiên bản được `dependencies.lock` khóa về `managed_components/`. Không được sửa thư mục sinh ra này; một lần biên dịch thông thường không được để lại diff `dependencies.lock` không giải thích được.

Đối chiếu cấu hình nền tảng:

```bash
grep -E 'CONFIG_IDF_TARGET|CONFIG_ESPTOOLPY_FLASHSIZE|CONFIG_ESP_CONSOLE_USB_SERIAL_JTAG|CONFIG_SPIRAM' sdkconfig
```

Kỳ vọng là ESP32-C3, 8 MB Flash, console USB Serial/JTAG và không có PSRAM.

## Chạy cổng kiểm tra của kho mã

Chạy cổng kiểm tra tĩnh trước, sau đó chạy cổng kiểm tra firmware:

```bash
./tools/validate.sh --static
./tools/validate.sh --firmware
./tools/validate.sh
```

Cổng kiểm tra tĩnh cần Python 3, trình biên dịch C, `curl`, `tar` và công cụ SHA-256; khi chưa cài
`actionlint`, nó sẽ tải phiên bản có checksum cố định vào `/tmp`. Máy không có mạng có thể đặt
`ACTIONLINT=offline`: chỉ dùng phiên bản đã cài hoặc đã lưu trong bộ nhớ đệm, nếu không có thì báo
`actionlint: SKIPPED` mà không tải xuống; `ACTIONLINT=/path/to/actionlint` có thể chỉ định tệp thực thi cụ thể.
Cổng kiểm tra firmware là cách biên dịch được ưu tiên mặc định, nó dùng bản biên dịch tạm cách ly
và sinh ra hình ảnh `0x0` đã được xác minh:

```text
build/FoloToy-AI-Passport-full.bin
```

Với agent đã được cho phép dùng Docker và chỉ cần biên dịch, hình ảnh chính thức của Espressif có thể thay thế việc cài đặt trên máy chủ:

```bash
docker run --rm \
    -v "${PWD}:/project" \
    -w /project \
    -e IDF_GIT_SAFE_DIR=/project \
    espressif/idf:v5.5.3 \
    ./tools/validate.sh --firmware
```

Bản thân Docker không cung cấp quyền truy cập USB an toàn để nạp firmware, và sau khi gắn checkout, container cũng có thể ghi các tệp sinh ra. Phải được cho phép trước khi kéo hình ảnh hoặc dùng Docker.

## Nạp và theo dõi thiết bị

Biên dịch không yêu cầu thiết bị, nhưng kiểm tra phần cứng bắt buộc phải truy cập thiết bị. Dùng cáp USB hỗ trợ truyền dữ liệu, phát hiện cổng thực tế, không được viết cứng vào kho mã:

```bash
ls /dev/ttyACM* /dev/ttyUSB* 2>/dev/null
```

Trên Linux, truy cập cổng nối tiếp thường yêu cầu người dùng thuộc nhóm `dialout` (một số bản phân phối là `uucp`). Phải được cho phép trước khi thay đổi nhóm người dùng, và sau khi thay đổi cần đăng nhập lại:

```bash
sudo usermod -aG dialout "${USER}"
```

Đóng trang WebSerial và các trình theo dõi nối tiếp khác trước khi nạp firmware. Không chạy quy trình phát triển hằng ngày với quyền root lâu dài. Dùng `Ctrl+]` để thoát ESP-IDF monitor.

Ưu tiên nạp hình ảnh hợp nhất đã xác minh từ `0x0`:

```bash
python -m esptool --chip esp32c3 -p <port> -b 460800 \
    write-flash 0x0 build/FoloToy-AI-Passport-full.bin
idf.py -p <port> monitor
```

`build/FoloToy-AI-Passport.bin` thông thường chỉ là app, chỉ có thể nằm tại `0x10000`, không được nạp vào
`0x0`. `idf.py flash` chỉ dùng cho việc nạp phát triển tăng dần khi thực sự cần thiết, không phải phương thức giao hàng hoặc nghiệm thu mặc định.

## Xử lý sự cố

| Triệu chứng | Cách xử lý |
| --- | --- |
| Không tìm thấy `idf.py` | Kích hoạt `export.sh` của bản cài đã chọn; không đoán alias cá nhân. |
| Sai phiên bản ESP-IDF | Dừng lại và kích hoạt/cài song song v5.5.3. |
| Tải mã nguồn hoặc công cụ từ GitHub chậm | Chuyển sang tuyến Trung Quốc đại lục của Espressif trong tài liệu này. |
| Kéo mô-đun con hết thời gian chờ hoặc shell báo vượt giới hạn chờ | Trước hết xác nhận `git status`; nếu vẫn đang kéo, thử lại với thời gian chờ dài hơn hoặc chạy nền, rồi sửa bằng `git submodule update --init --recursive`. |
| Kéo mô-đun con 404 hoặc liên tục quay về mirror cũ | Kiểm tra `git config --global --get-regexp 'url\..*jihulab'`; phải được người dùng cho phép trước khi dọn phần còn sót lại. |
| Tải thành phần ở Trung Quốc đại lục chậm | Đặt `IDF_COMPONENT_STORAGE_URL` trong terminal hiện tại. |
| Tải thành phần thất bại | Kiểm tra mạng, proxy, DNS và chứng chỉ; không được vượt qua bằng cách tắt kiểm tra TLS. |
| Cấu hình thiếu giá trị mặc định đã theo dõi | Giữ cấu hình có chủ đích, rồi chạy `idf.py set-target esp32c3`. |
| Bản biên dịch đến từ ESP-IDF khác | Kích hoạt v5.5.3, chạy `idf.py fullclean`, rồi set-target/build. |
| Cổng nối tiếp không tồn tại | Kiểm tra cáp, việc nhận cổng, chuyển tiếp USB máy chủ/máy ảo và nguồn điện. |
| Cổng nối tiếp đang bị chiếm | Đóng WebSerial, VS Code monitor, `idf.py monitor` và các client nối tiếp khác. |
| Cổng nối tiếp permission denied | Thêm người dùng vào nhóm cổng nối tiếp của nền tảng và đăng nhập lại. |

## Báo cáo hoàn tất

AI agent phải báo cáo riêng kết quả môi trường, biên dịch và phần cứng:

```text
Environment: PASS / FAIL (hệ điều hành, kiến trúc, phiên bản ESP-IDF, tuyến tải xuống)
Build: PASS / FAIL / NOT RUN
Host tests: PASS / FAIL / NOT RUN
Device tests: PASS / FAIL / NOT RUN
Unverified: những mục vẫn cần USB, bo mạch, thiết bị đo hoặc người dùng xác nhận
```

Tài liệu tham khảo chính thức:

- [Cài đặt toolchain ESP-IDF v5.5](https://docs.espressif.com/projects/esp-idf/en/release-v5.5/esp32c3/get-started/linux-macos-setup.html)
- [Khởi tạo dự án ESP-IDF v5.5](https://docs.espressif.com/projects/esp-idf/en/release-v5.5/esp32c3/get-started/linux-macos-start-project.html)
- [Cấu hình mirror tải xuống của Espressif](https://docs.espressif.com/projects/esp-idf/en/v5.5/esp32c3/api-guides/tools/idf-tools.html)
- [Cấu hình IDF Component Manager](https://docs.espressif.com/projects/idf-component-manager/en/latest/use/how_to_configuration.html)
- [Công cụ Gitee của Espressif](https://gitee.com/EspressifSystems/esp-gitee-tools)
- [Cài đặt ESP-IDF trên Windows](https://docs.espressif.com/projects/esp-idf/en/release-v5.5/esp32c3/get-started/windows-setup.html)
