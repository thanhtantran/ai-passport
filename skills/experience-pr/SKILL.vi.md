---
name: experience-pr
description: Sau khi phát hành firmware, thu thập kinh nghiệm phát triển có thể tái sử dụng và gửi lên dự án upstream FoloToy ai-passport dưới dạng PR tài liệu.
---

<p align="right">
  <strong>Tiếng Việt</strong> · <a href="SKILL.md">English</a>
</p>

# Thu thập kinh nghiệm phát triển và gửi PR

Skill này tổng hợp những kinh nghiệm tái sử dụng được, bền vững trong quá trình phát hành firmware thành
PR tài liệu gửi lên dự án upstream `FoloToy/ai-passport`. Nó chỉ chạy sau khi phát hành và khi lập trình viên yêu cầu rõ ràng việc thu thập kinh nghiệm.

## Cổng an toàn và đồng ý (phải làm trước)

Trước khi thu thập, soạn thảo hoặc gửi bất kỳ nội dung nào, phải đáp ứng toàn bộ các cổng sau. Các cổng này là ràng buộc ưu tiên cao nhất.

1. **Xác nhận đồng ý trước.** Công việc này liên quan nội dung riêng tư của dự án. Trước khi bắt đầu thu thập hãy xác nhận với lập trình viên
   xem có đồng ý thực hiện công việc khép lại sau phát hành hay không; lập trình viên từ chối thì dừng ngay.
2. **Kiểm tra kênh truy cập GitHub.** Trước khi gửi xác nhận đã có kênh GitHub khả dụng. Thử lần lượt các kênh đã cấu hình,
   dùng kênh đầu tiên khả dụng: GitHub MCP (đã lưu bền và đã xác thực), GitHub skill (như khả năng `cindy-github` nếu đã cài),
   rồi đến `gh` CLI (`gh auth status`). Nếu đều không khả dụng thì tạo toàn bộ nội dung thay đổi để lập trình viên
   dán thủ công, rồi dừng; tuyệt đối không gửi thay lập trình viên.
3. **Tuyệt đối không sửa hoặc commit trên nhánh hiện tại.** Kinh nghiệm sau phát hành thường đến từ nhánh làm việc hiện tại, nhưng thay đổi đó **không được** commit vào
   nhánh hiện tại của lập trình viên. Lấy `main` upstream mới nhất làm nền sạch, tạo một nhánh hoặc worktree độc lập để chứa, đẩy lên
   fork của lập trình viên (`origin`), và mở PR từ nhánh fork đó lên upstream `FoloToy/ai-passport`.
   Giữ nguyên checkout hiện tại không bị thay đổi.
4. **Không gửi trước khi được xem xét.** Soạn thảo mọi thứ và trình bày cho lập trình viên, chờ phê duyệt rõ ràng. Trước khi lập trình viên xem xét và cho phép,
   không commit, không push, không mở PR. Việc mở PR còn cần xác nhận riêng thêm lần nữa.
5. **Không ghi thông tin xác thực hoặc dữ liệu riêng tư.** Không bao giờ chứa thông tin xác thực, khóa QR thiết bị, liên kết thiết bị riêng tư, dữ liệu cá nhân hoặc log chưa làm sạch.
   Trước khi gửi bất kỳ nội dung nào hãy chạy `python3 tools/check_repo.py`.

## Remote upstream

Quy trình này giả định tồn tại remote tên `upstream` trỏ tới
`https://github.com/FoloToy/ai-passport.git`. Nếu chưa cấu hình, thêm trước:

```bash
git remote add upstream https://github.com/FoloToy/ai-passport.git
```

Nếu `origin/main` của fork đã đồng bộ với `main` upstream, có thể dùng `git fetch origin` thay cho
`git fetch upstream`. Trước khi tạo nhánh từ một nguồn, xác nhận nguồn nào đang mới nhất.

## Thu thập kinh nghiệm tái sử dụng

Tập trung vào **khác biệt `docs/` của fork so với upstream** — các tài liệu `docs/` do lập trình viên tự tạo hoặc thay đổi trên fork, do đó
khác với upstream. Đây là những kinh nghiệm tái sử dụng được, riêng của fork, đáng ghi lại. Tìm ra bằng cách so sánh fork với nền upstream:

```bash
# File docs/ khác biệt so với upstream (được tạo hoặc thay đổi trên fork)
git diff --name-only upstream/main...HEAD -- docs/

# File docs/ chỉ tồn tại trên fork này, không có trên main upstream
comm -23 \
  <(git ls-tree -r --name-only HEAD -- docs/ | sort) \
  <(git ls-tree -r --name-only upstream/main -- docs/ | sort)
```

Từ các tài liệu khác biệt này, chỉ trích xuất kinh nghiệm bền vững, tái sử dụng được:

- Nội dung fork ghi lại hoặc thay đổi mà upstream không có, và lý do.
- Sự thật phần cứng, giao diện, thời điểm, ngân sách tài nguyên hoặc hành vi lỗi mà fork ghi lại.
- Cải tiến quy trình build, kiểm chứng hoặc phát hành của fork.
- Kết luận tổng quát có thể áp dụng cho lần phát hành tiếp theo.

**Không** giữ ghi chú gỡ lỗi tạm thời, thí nghiệm dang dở, hoặc thông tin vụn chỉ giải thích lần phát hành này.

## Phân luồng kinh nghiệm

Không phải mọi khác biệt của fork đều thuộc về upstream. Trước khi gửi xác định quyền sở hữu của từng kinh nghiệm:

- **Gửi về upstream: kinh nghiệm phổ quát, upstream cũng được lợi** — kinh nghiệm có giá trị với mọi người dùng AI Passport và nên thuộc nền upstream
  (ví dụ cải tiến build/kiểm chứng phổ quát, sự thật phần cứng upstream công khai được, cải tiến giao diện hoặc quy trình phát hành tái sử dụng được). Những điều này
  được gửi lên upstream `FoloToy/ai-passport` dưới dạng PR.
- **Giữ ở fork: tùy biến sản phẩm thuần của fork** — nội dung tùy biến sản phẩm, quy tắc nghiệp vụ riêng của fork, hoặc tài nguyên riêng của fork,
  theo quy định trong `fork-guide.md` **không được** gửi ngược về upstream. Những điều này **không** gửi lên upstream; chỉ ghi lại như thay đổi tài liệu cục bộ
  (xem [`docs/fork-guide.md`](../../docs/fork-guide.vi.md) và README của fork / `docs/assets/`).

Phân luồng theo cách này cho từng kinh nghiệm; không nhét tùy biến riêng của fork vào PR upstream.

## Viết mục kinh nghiệm

Mỗi lần thu thập kinh nghiệm có thể tạo ra **một hoặc nhiều** mục kinh nghiệm, mỗi mục là một file `.md` độc lập kèm file `.vi.md` tương ứng, đặt dưới
`docs/reference/<username>/`, đặt tên theo nội dung tóm tắt của mục (chữ thường, nối bằng gạch nối, ví dụ
`audio-compression-trade-offs.md`), trong đó `<username>` là tên người dùng GitHub của lập trình viên đóng góp
(chữ thường tiếng Anh, nối bằng gạch nối), gom các mục của lập trình viên đó lại với nhau.
Kho mã này yêu cầu đường dẫn mặc định `.md` dùng tiếng Anh, kèm `.vi.md`, hai file liên kết ngôn ngữ qua lại, và file tiếng Anh không được trộn tiếng Trung.
Tạo liên kết tới nó từ chỉ mục `docs/reference/README.md`.

Lập trình viên không giới hạn ở một mục kinh nghiệm. Kho lưu trữ lưu **một hoặc nhiều kinh nghiệm cho mỗi lập trình viên**, mỗi kinh nghiệm là một file
`.md` độc lập dưới thư mục của lập trình viên đó (kèm `.vi.md` ghép cặp). Mỗi kinh nghiệm tái sử dụng được, đúc kết sau phát hành đều nên **thêm mục mới**,
không gộp vào mục đã có, để đảm bảo mỗi mục là một chủ đề độc lập, tự chứa.

Đưa thay đổi này lên **nhánh hoặc worktree độc lập**. **Không** commit vào nhánh hiện tại của lập trình viên.

## Xem xét và gửi

1. Đưa diff và bản nháp cho lập trình viên, xác nhận phân luồng (upstream hay giữ ở fork), chờ cho phép rõ ràng.
2. Sau khi được duyệt, commit trên nhánh độc lập (tiêu đề Conventional Commit dạng mệnh lệnh tiếng Anh, ví dụ
   `docs(development): add post-release experience notes`) và đẩy lên fork của lập trình viên (`origin`).
3. Điền đầy đủ `.github/PULL_REQUEST_TEMPLATE.md` của upstream bằng tiếng Anh, và báo cáo riêng Build, Host tests,
   Device tests, Unverified.
4. Trước khi mở PR hỏi xác nhận riêng, sau đó qua kênh GitHub khả dụng đầu tiên (GitHub MCP, GitHub skill,
   hoặc `gh pr create --repo FoloToy/ai-passport --base main --head <fork>:<branch>`)
   mở PR từ nhánh fork lên upstream `FoloToy/ai-passport`, và đọc lại để xác nhận.

## Báo cáo bàn giao

Báo cáo riêng theo `Build`, `Host tests`, `Device tests`, `Unverified`. Thay đổi chỉ tài liệu không có việc firmware hay
host-test, nên các báo cáo này là NOT RUN kèm lý do. PR kinh nghiệm không sửa changelog tiếng Anh/tiếng Việt; ảnh hưởng người dùng thấy được hoặc
quy trình phát hành ghi vào thân PR, sau đó người phụ trách phát hành tổng hợp thống nhất.

## Những điều skill này không làm

- Không phát hành firmware, không chạy quy trình publisher.
- Không gửi nội dung kinh nghiệm lên vị trí công khai bổ sung.
- Không commit hoặc sửa trên nhánh hiện tại của lập trình viên.
- Không tự động gửi bất kỳ nội dung nào khi chưa được lập trình viên xem xét và đồng ý.

## Tài liệu liên quan

- Tổng quan quy trình hoàn tất dự án: `docs/development/release/project-completion.md`
- Chỉ mục kinh nghiệm: `docs/reference/README.md`
- Mục kinh nghiệm: `docs/reference/`
- Phát hành firmware: `docs/development/release/publish-to-community.md`
- Mẫu PR: `.github/PULL_REQUEST_TEMPLATE.md`
- Quy tắc đóng góp và commit: `docs/contribution/commit-and-pr.md`
- Quy trình nhánh fork và PR: `docs/fork-guide.md`
