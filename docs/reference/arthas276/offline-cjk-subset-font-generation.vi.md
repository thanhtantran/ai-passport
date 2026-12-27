<p align="right">
  <strong>Tiếng Việt</strong> · <a href="offline-cjk-subset-font-generation.md">English</a>
</p>

# Sinh phông tập con CJK ngoại tuyến

Phông tập con LVGL đã commit vào kho mã là sản phẩm sinh, chỉ sinh lại khi danh sách chuỗi đổi — với một ứng dụng dạng thẻ thì đó là khi thư viện thẻ đổi. Cách chọn glyph, định dạng bitmap nào sống được dưới LVGL 9 đã có mục khác bao phủ: quy trình sinh xem [Hiển thị tiếng Trung LVGL: tích hợp và xử lý](../../development/engineering/lvgl-chinese-fonts.vi.md), thiết kế tập con và bẫy định dạng xem [Tập con phông bitmap tiếng Trung của LVGL 9](../shinku-chen/lvgl-cjk-font-subsets.vi.md). Mục này hẹp hơn: làm sao trên một máy chỉ có node và cache npm, không có bun, chạy được bộ chuyển đổi (`lv_font_conv`) hoàn toàn ngoại tuyến.

## Đường ngoại tuyến: npx --no-install

`npx --no-install lv_font_conv ...` phân giải bộ chuyển đổi từ cache npm cục bộ, tuyệt không đụng mạng. Gói này chỉ cần từng được cài một lần — không cần cài toàn cục, không cần truy cập registry, cũng không cần bunx.

## Trên Windows khởi chạy nó từ script

Bộ sinh khởi động bộ chuyển đổi như tiến trình con, mà trên Windows, cách gọi ngây thơ nào cũng thất bại:

- spawn `npx` trực tiếp sẽ thất bại (ENOENT, một số môi trường là EINVAL): npm cài shim thành file `.cmd`, `CreateProcess` không qua shell không khởi động được file `.cmd`.
- Thêm `shell: true` khởi động được, nhưng bảng tham số sẽ bị hỏng — tham số `--symbols` của bộ chuyển đổi là một chuỗi ký tự CJK dài, qua xử lý dấu ngoặc và codepage của shell có thể bị xáo trộn, tập con sinh ra không còn khớp danh sách ký tự.

Cách làm khả thi là loại shell ra ngoài, để chính node khởi động. Tìm script điểm vào của npm ngay cạnh interpreter đang chạy (`node_modules/npm/bin/npx-cli.js`, tương đối theo `process.execPath`), rồi spawn
`process.execPath npx-cli.js --no-install lv_font_conv ...`. Cách cài của trình quản lý gói POSIX không có npx-cli.js bên cạnh node, khi đó lùi về `npx` trần — vẫn không qua shell.

Còn một bẫy riêng của Windows, xử lý bằng rào chắn chứ không sửa được: npx của npm vẫn tự khởi động binary của bộ chuyển đổi qua cmd.exe, tham số CJK có một đoạn không nằm trong tay bạn. Bước tự kiểm dưới đây chính là phương tiện bắt tập con bị xáo trộn — trên Windows đừng bỏ qua.

## Vệ sinh đường dẫn đầu ra

Truyền đường dẫn đầu ra tương đối cho bộ chuyển đổi (dạng `-o main/cheer_font.c`), và chạy với thư mục làm việc là gốc kho mã: header sinh ra sẽ không mang đường dẫn checkout tuyệt đối, file commit vào kho mã giữ nguyên byte giữa các lần checkout khác nhau.

## Tự kiểm phải thực sự kiểm chứng độ phủ

"Số ký tự bộ chuyển đổi in ra đúng" không phải bằng chứng. Điều thực sự quan trọng là cmap của phông sinh ra phủ mọi ký tự trong chuỗi literal nội tuyến, nên bước cuối của bộ sinh là chạy cổng kiểm tra của chính kho mã (`tools/check_glyphs.py`, cùng cách gọi với cổng tĩnh lúc build), và dùng mã thoát của nó để phán thành bại. Như vậy sinh và kiểm chứng không trôi dạt khỏi nhau. Đồng thời nhớ giới hạn của cổng — nó kiểm hợp của tất cả phông nội tuyến, nên chuỗi khung giao diện vẫn cần quy tắc ASCII theo file để đỡ (xem [Ngắt dòng CJK và ngân sách pixel nhãn của LVGL](lvgl-cjk-text-layout-and-label-budgets.vi.md)).

## Chỉ sinh lại khi danh sách đổi

Tập con dẫn xuất từ thư viện thẻ, thư viện thẻ là nguồn sự thật duy nhất của bộ ký tự; bộ sinh đọc trực tiếp nó. Khi thư viện thẻ không đổi, file sinh ra đối xử như mọi mã nguồn đã commit khác — thích chí sinh lại chỉ làm cây mã nguồn sạch vô cớ lệch khỏi CI.
