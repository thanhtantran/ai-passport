<p align="right">
  <strong>Tiếng Việt</strong> · <a href="README.md">English</a>
</p>

# Danh mục kỹ năng (Skills)

Các kỹ năng này tổ chức quy chuẩn kỹ thuật của kho mã thành các luồng công việc AI có ranh giới rõ ràng. Khi phát triển ứng dụng hãy bắt đầu từ
`passport-develop`, nhiệm vụ đơn lẻ thì dùng thẳng kỹ năng tương ứng. Kỹ năng dẫn chiếu tài liệu và
cổng kiểm chứng hiện có, không duy trì thêm một bộ quy tắc phần cứng hay lệnh build khác.

## Quy ước thư mục

- Mỗi skill một thư mục con, tên thư mục là tên skill, đặt tên ngắn gọn, rõ nghĩa.
- Mỗi thư mục skill phải chứa `SKILL.md`, phần đầu dùng YAML frontmatter ghi `name` và `description`, trong đó `description` là dấu vân tay kích hoạt, nói rõ "khi nào kích hoạt, làm gì".
- Skill phức tạp có thể thêm `references/` (tài liệu dài), `scripts/` (script thực thi), `assets/` (mẫu/ví dụ) dưới thư mục của nó, tách riêng khỏi file chính.
- Tài liệu phải là Markdown thuần, không chứa nội dung nhị phân.

## Cách thêm một skill

1. Tạo thư mục mới dưới `skills/` đặt tên theo tên skill.
2. Tạo `SKILL.md` trong thư mục, đầu file viết frontmatter `name` + `description`.
3. Tùy nhu cầu thêm các thư mục con `references/`, `scripts/`, `assets/`.
4. Ghi kỹ năng đó vào bảng chỉ mục trong `README.md` này kèm tên và mô tả một câu.

## Chỉ mục kỹ năng hiện có

| Kỹ năng | Chức năng |
| --- | --- |
| [passport-develop](passport-develop/SKILL.vi.md) | Hiện thực yêu cầu thành ứng dụng, kiểm thử và bàn giao đã kiểm chứng, phối hợp các kỹ năng cốt lõi khác khi cần. |
| [passport-setup](passport-setup/SKILL.vi.md) | Kiểm tra và chuẩn bị môi trường ESP-IDF 5.5.3, không ghi đè bản cài khác, không giả định truy cập được USB. |
| [passport-build](passport-build/SKILL.vi.md) | Chạy cổng kiểm tra thống nhất, giữ lại ảnh hợp nhất đã kiểm chứng và ELF/MAP khớp. |
| [passport-device-test](passport-device-test/SKILL.vi.md) | Sau khi được phép thì nhận diện mục tiêu, nạp firmware chỉ định, phân biệt log cổng nối tiếp với nghiệm thu thiết bị thật. |
| [passport-debug](passport-debug/SKILL.vi.md) | Dựa trên log và ký hiệu khớp, chẩn đoán crash, bộ nhớ, chữ tiếng Trung bị trắng và lỗi ngoại vi. |
| [issue-suggestions](issue-suggestions/SKILL.vi.md) | Sau khi phát hành, thu thập điểm cải tiến của lập trình viên, tổng hợp thành issue đề xuất tính năng gửi lên upstream. |
| [experience-pr](experience-pr/SKILL.vi.md) | Sau khi phát hành, thu thập kinh nghiệm phát triển tái sử dụng được và gửi dưới dạng PR tài liệu. |
| [plays-archive](plays-archive/SKILL.vi.md) | Sau khi phát hành, lưu trữ ứng dụng đã phát hành vào `docs/reference/<username>/<app-name>/` tương đối so với thư mục gốc kho mã, kèm mô tả song ngữ do AI tạo; chỉ ghi metadata bìa, không commit ảnh. |

## Chuẩn bị bắt buộc, do AI tự hoàn tất

Năm kỹ năng `passport-*` trong bảng trên là yêu cầu bắt buộc, không phải gợi ý tùy chọn. Tuân theo
[quy chuẩn kỹ năng bắt buộc](../AGENTS.vi.md#必需-ai-技能): AI tự kiểm tra khả năng sử dụng trước khi phát triển,
thiếu thì tự cài đặt. Cách cụ thể do AI quyết định dựa trên công cụ, hệ điều hành và quyền hạn hiện tại, người dùng
không cần cung cấp cách cài đặt hay lệnh.

Dùng các file nguồn được duy trì trong `skills/` của kho mã này. Trợ lý cài đặt của kho mã là công cụ tùy chọn, không phải cách cài đặt
bắt buộc. Không được giả định mọi công cụ AI đều dùng cùng quy tắc khám phá; khi cần hãy tra tài liệu của công cụ đang dùng,
Codex có thể tham khảo [hướng dẫn kỹ năng chính thức](https://learn.chatgpt.com/docs/build-skills).

Sau khi cài đặt phải kiểm chứng môi trường AI hiện tại thực sự khám phá/đọc được kỹ năng, không được chỉ vì file đã được tạo mà tuyên bố
khả dụng. Khi việc cài đặt hoặc bật kỹ năng bị cản trở, nêu nguyên nhân và sự hỗ trợ tối thiểu cần có. Trong lúc giải quyết trở ngại có thể đọc trực tiếp
file nguồn để hỗ trợ công việc, nhưng không được báo cáo đây là cài đặt thành công. Giữ nguyên kỹ năng/cấu hình sẵn có, và
xin các quyền cần thiết theo yêu cầu của môi trường.

## Ví dụ sử dụng

```text
Dùng $passport-develop để phát triển ứng dụng đồng hồ cà chua tiếng Trung ngoại tuyến.
Dùng $passport-setup để kiểm tra môi trường phát triển, trước mắt đừng cài lại bất cứ thứ gì.
Dùng $passport-build để đóng gói firmware hiện tại, không nạp.
Dùng $passport-device-test để kiểm thử firmware đã kiểm chứng, giữ nguyên thiết lập của tôi.
Dùng $passport-debug để phân tích đoạn log crash này, trước mắt đừng sửa mã.
```

Cũng có thể đưa yêu cầu bằng ngôn ngữ tự nhiên, mô tả kỹ năng sẽ đảm nhận việc khớp. Cài đặt kỹ năng không có nghĩa là cấp quyền USB, mạng,
Git hay phát hành. Không có thiết bị không chặn viết mã và host test; build không cấp quyền nạp, chẩn đoán không
cấp quyền sửa. Sau khi triển khai đầy đủ yêu cầu firmware, AI nên chủ động mời kiểm thử thiết bị thật, thay vì tự nạp.

## Duy trì và kiểm chứng

Mỗi kỹ năng một thư mục độc lập, duy trì cặp mô tả tiếng Anh/tiếng Việt, mô tả kích hoạt rõ ràng, và ghi vào chỉ mục này.
Thao tác tất định giao cho công cụ có thể kiểm tra lại, quy chuẩn dự án vẫn lấy tài liệu có thẩm quyền làm chuẩn. Thực hiện kiểm thử định tuyến và tình huống ranh giới theo
[kiểm chứng kỹ năng](validation.vi.md). Cổng tĩnh thống nhất kiểm thử
trợ lý cài đặt và công cụ lưu trữ; cổng đầy đủ còn biên dịch và kiểm chứng bản lưu trữ gỡ lỗi thực tế; những điều này không thay thế kiểm thử thiết bị thật.
