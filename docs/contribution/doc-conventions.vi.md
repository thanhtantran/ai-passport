<p align="right">
  <strong>Tiếng Việt</strong> · <a href="doc-conventions.md">English</a>
</p>

# Quy chuẩn tài liệu (Doc Conventions)

Quy chuẩn này áp dụng cho người đóng góp con người và AI agent. Tài liệu cũng như mã được review, kiểm tra tự động và kiểm chứng sự thật; tính có thẩm quyền của tài liệu do trách nhiệm của nó quyết định, không phụ thuộc tác giả là người hay AI.

## Ngôn ngữ tài liệu và bố cục file

- Miễn trừ ngôn ngữ chỉ áp dụng cho README gốc: `README.md` có thể dùng bất kỳ ngôn ngữ nào, số lượng bản `README.<tag>.md` tùy ý có thể cùng tồn tại; khi có nhiều bản ngôn ngữ, mọi liên kết ngôn ngữ phải trỏ tới file có thật và giữ liên kết hai chiều.
- Mọi tài liệu Markdown được duy trì khác, bao gồm Markdown ở thư mục gốc như `AGENTS.md`, đường dẫn mặc định `name.md` phải dùng tiếng Anh; tiếng Việt dùng file ghép cặp `name.vi.md`.
- Các file ghép cặp ngoài thư mục gốc nêu trên phải có liên kết chuyển ngôn ngữ qua lại ở đầu file, và giữ nhất quán mục, sự thật, ví dụ, cảnh báo an toàn và liên kết trong cùng một thay đổi.
- Trang mặc định tiếng Anh ngoài thư mục gốc không được trộn văn bản tiếng Trung; nhãn chuyển ngôn ngữ là ngoại lệ duy nhất.
- Khi thêm, di chuyển hoặc xóa file của bất kỳ ngôn ngữ nào, phải xử lý đồng bộ file ghép cặp và mọi chỉ mục.
- `tools/check_repo.py` và CI sẽ từ chối thay đổi ngoài README gốc thiếu file ghép cặp, thiếu liên kết chuyển ngôn ngữ hoặc trang mặc định tiếng Anh chứa văn bản tiếng Trung.

### Liên kết tài liệu cộng đồng GitHub

GitHub còn hiển thị các tài liệu `CONTRIBUTING`, `CODE_OF_CONDUCT`,
`SECURITY` và `SUPPORT` trong `.github/` ngoài trang file. Việc chuyển đổi hai ngôn ngữ phải đặt
ở dòng không rỗng đầu tiên, ngoài khối HTML, dùng liên kết Markdown theo đường dẫn gốc kho mã,
ví dụ `[Tiếng Việt](/.github/CODE_OF_CONDUCT.vi.md)`; các liên kết khác trong kho mã cũng dùng
đường dẫn gốc, ví dụ `/docs/README.md`. Tên file trần trong chuyển ngôn ngữ HTML có thể mất
thư mục `.github/` trên trang chủ kho mã. Đừng viết cứng chủ sở hữu kho mã upstream hoặc `main` trong các liên kết tài liệu này, liên kết tương đối gốc
sẽ giữ nguyên kho mã và nhánh hiện tại. Xem thêm
[quy tắc liên kết tương đối](https://docs.github.com/en/get-started/writing-on-github/getting-started-with-writing-and-formatting-on-github/basic-writing-and-formatting-syntax#relative-links) của GitHub.
Cổng kiểm tra kho mã sẽ kiểm tra các liên kết tài liệu cộng đồng này; sau khi triển khai còn cần thực tế nhấp vào chuyển ngôn ngữ
hai chiều từ trang chủ và trang từng file.

## Tài liệu bên thứ ba đưa vào kho mã

Khi sao chép thành phần bên thứ ba vào kho mã, nên giữ tài liệu gốc thượng nguồn của nó. Nếu cần miễn trừ kiểm tra liên kết cục bộ và song ngữ cho Markdown trong đó,
hãy đăng ký rõ ràng thư mục thành phần trong `VENDORED_DOC_ROOTS` của [`tools/check_repo.py`](../../tools/check_repo.py).
Danh sách này mặc định rỗng. Ví dụ, sau khi đưa thành phần ở
`components/vendor_audio` vào, có thể đăng ký:

```python
VENDORED_DOC_ROOTS: tuple[str, ...] = (
    "components/vendor_audio",
)
```

Mục đăng ký phải là thư mục thành phần cụ thể đã tồn tại, dùng đường dẫn tương đối so với thư mục gốc kho mã và dấu phân cách `/`.
Đường dẫn rỗng, thư mục gốc kho mã, đường dẫn tuyệt đối, đoạn đường dẫn `.` hoặc `..` và thư mục liên kết tượng trưng đều bị từ chối.
Việc khớp theo đoạn đường dẫn đầy đủ, nên mục này không miễn trừ `components/vendor_audio_extra`.
File liên kết ra ngoài thư mục đã đăng ký cũng không được miễn trừ. Đừng đăng ký các thư mục diện rộng như `components`, `docs` chứa nội dung tự có.

Chỉ Markdown thượng nguồn trong thư mục đăng ký được bỏ qua `check_markdown_links` và
`check_document_languages`. Các file này vẫn tham gia quét kho mã bình thường: mẫu thông tin xác thực nhạy cảm,
liên kết QR thiết bị chưa làm sạch và dấu xung đột hợp nhất vẫn làm kiểm tra thất bại. Không được lọc qua `.gitignore`,
`git_files()` hoặc `text_files()` để hiện thực các miễn trừ này.

URL nguồn thượng nguồn của thành phần, phiên bản hoặc commit cố định, giấy phép và sửa đổi cục bộ nên được ghi lại ngoài thư mục được miễn trừ,
trong tài liệu song ngữ do dự án duy trì. Hướng dẫn tích hợp do chính dự án viết vẫn phải tuân theo quy tắc song ngữ và liên kết thông thường.
Thêm miễn trừ không yêu cầu viết lại hoặc dịch tài liệu gốc bên thứ ba.

## Nạp ngữ cảnh theo nhiệm vụ

- Mọi nhiệm vụ chỉ bắt buộc đọc `AGENTS.md` ở thư mục gốc kho mã trước.
- Đọc tài liệu và mã nguồn liên quan thay đổi hiện tại theo bảng định tuyến của `AGENTS.md`, không mặc định đọc toàn bộ README.
- Tổng quan sản phẩm xem `docs/README.md`; khi cần khám phá tài liệu khác thì đọc `docs/README.md`.
- Khi sửa một sự thật, cập nhật nguồn có thẩm quyền của nó và các tài liệu dẫn chiếu trực tiếp sự thật đó, không sao chép nguồn sự thật mới.

## Trách nhiệm tài liệu

- **Tài liệu nền upstream**: mô tả phần cứng AI Passport, BSP, demo gốc, ràng buộc kỹ thuật và phương pháp nghiệm thu, có thể và nên đưa lên upstream.
- **Quy chuẩn cộng tác và kỹ thuật phổ quát**: mô tả phong cách mã, kiểm thử, commit, CI và luồng công việc AI, có thể đưa lên upstream, nhưng phải dựa trên công cụ và quy trình thật của kho mã này.
- **Tài liệu dự án fork**: chỉ mô tả yêu cầu sản phẩm, logic nghiệp vụ hoặc tài nguyên của một fork, đặt ở `README.md` gốc của fork hoặc `docs/assets/`, không gửi ngược lên upstream.

## Vị trí đặt tài liệu

- Thư mục gốc kho mã chỉ giữ cửa ngõ AI (`AGENTS.md` và bản tiếng Việt được duy trì `AGENTS.vi.md`), file README fork tùy chọn, giấy phép, danh sách build và cấu hình ESP-IDF.
- Mô tả dự án và lịch sử thay đổi đặt trong `docs/`, phân loại theo trách nhiệm cộng tác, phát triển, phần cứng và phần mềm.
- Tài liệu cộng đồng, mẫu, Issue Form và workflow được GitHub tự động nhận diện đặt trong `.github/`.
- Tài nguyên tái sử dụng đặt trong `assets/`, skill dự án đặt trong `skills/`, script tự động đặt trong `tools/`.
- Kiểm tra kho mã sẽ từ chối thêm Markdown khác ở thư mục gốc. Đừng đặt tài liệu ở thư mục gốc để dễ thấy, hãy lập cửa ngõ từ `docs/README.md`.
- Phạm vi nội dung của README gốc theo mô hình nhánh: README của nhánh `main` giới thiệu các ứng dụng được lưu trữ trên các nhánh; nếu phát triển trực tiếp trên `main` thì chuyển sang giới thiệu chức năng của chính `main`. README gốc của nhánh khác chỉ giới thiệu ứng dụng của nhánh đó, không được liệt kê hay giới thiệu ứng dụng của nhánh khác.

Đừng tạo khung rỗng chỉ có mô tả thư mục mà không có mục đích thực tế. Tài liệu mới phải được ghi vào `docs/README.md` hoặc chỉ mục của thư mục chứa nó; khi xóa hoặc di chuyển tài liệu hãy cập nhật đồng bộ mọi liên kết.

## Quyền sở hữu changelog

- PR tính năng, ứng dụng và tài liệu thông thường không sửa `docs/CHANGELOG.md` và `docs/CHANGELOG.vi.md`. Ảnh hưởng hành vi người dùng thấy được, tương thích và quy trình phát hành ghi vào thân PR, đồng thời cập nhật tài liệu có thẩm quyền về sản phẩm hoặc ứng dụng tương ứng.
- Trong giai đoạn chuẩn bị phát hành, người phụ trách phát hành kiểm tra các PR đã hợp nhất kể từ phiên bản trước, chỉ giữ thay đổi người dùng thấy được, và cập nhật đồng thời changelog hai ngôn ngữ trước khi tạo tag.
- Thay đổi chuẩn bị phát hành đưa các mục của lần phát hành này vào tiêu đề có số phiên bản và ngày, đồng thời để lại mục `Unreleased` mới. Các mục `Unreleased` hiện có là đầu vào cần đối chiếu cho lần phát hành tiếp theo, phải đối chiếu với nội dung thực tế đã hợp nhất, không được chép nguyên.

## Viết và duy trì

- Văn bản tiếng Việt dùng dấu câu chuẩn; mã, lệnh, đường dẫn, URL, định danh, trường YAML/JSON và câu tiếng Anh giữ định dạng ASCII.
- Chú thích và tài liệu giải thích "vì sao", ranh giới, cách thất bại và cách kiểm chứng, tránh lặp lại nội dung mà mã nguồn đã diễn đạt trực tiếp.
- Trình bày trực tiếp sự thật sản phẩm và giao diện phần cứng công khai, không thêm phần nguồn gốc và trạng thái công khai tài liệu.
- Tài liệu song ngữ Anh–Việt phải giữ nhất quán mục và sự thật; khi chỉ sửa một phía, hãy nêu rõ trong bàn giao phía kia có cần đồng bộ hay không.
- Quy tắc có thể kiểm tra bằng script phải được hiện thực trong `tools/` và CI, không chỉ viết trong tài liệu.

## An toàn nội dung

Thông tin xác thực, token, khóa, file cấp quyền, khóa riêng, dữ liệu cá nhân và endpoint nội bộ không được vào kho mã hoặc lịch sử Git. Trước khi commit chạy `./tools/validate.sh --static`; khi phát hiện dấu hiệu thông tin xác thực hãy dừng commit và chuyển sang dùng biến môi trường hoặc keychain hệ thống. Sau khi vô tình commit phải báo cáo riêng tư và xoay thông tin xác thực, chỉ xóa file trong không gian làm việc không thể xóa rò rỉ trong lịch sử Git.

Tham số `s`, `k` trong liên kết QR thiết bị là định danh nhạy cảm, không được ghi vào mã, cấu hình, tài liệu, ví dụ, kiểm thử, log hoặc commit message. Tài liệu chỉ được dùng dạng đã làm sạch rõ ràng:

```text
https://ai-passport.folotoy.cn/trae/?s=<secret>&k=<key>
```

## An toàn thao tác file

- Giữ nguyên các thay đổi sẵn có và file chưa theo dõi của người dùng.
- Khi xóa file người dùng hoặc file sinh ra không rõ nguồn gốc hãy dùng thùng rác của hệ thống; khi không có cách xóa an toàn hãy hỏi người dùng trước.
- Công cụ có thể dọn thư mục tạm do chính nó tạo bằng `mktemp` và đường dẫn đã được kiểm chứng.
- Nhánh Git, tag và tham chiếu từ xa không phải file thông thường; trước khi xóa chúng vẫn cần xác nhận mục tiêu và ý định của người dùng.
