<p align="right">
  <strong>Tiếng Việt</strong> · <a href="README.md">English</a>
</p>

# Quy chuẩn kỹ thuật (Development)

Thư mục này lưu quy chuẩn phát triển kỹ thuật và luồng công việc tái sử dụng được của AI Passport, nhóm theo mục đích: luồng phát triển AI (`ai-guide.md`), quy ước kỹ thuật (`engineering/`), tài liệu CI (`ci/`), quy trình phát hành/hoàn tất (`release/`).

## Tiêu chí thu thập

- Thu thập kiểm chứng build, phong cách mã, chú thích, kiểm thử, ràng buộc tài nguyên và luồng phát triển AI.
- `ai-guide.md` dành cho trợ lý lập trình AI, được phép chứa cấu trúc dự án và ranh giới phần cứng của dự án này.
- Mỗi quy tắc phải nêu rõ điều kiện kích hoạt, việc phải làm, việc cấm làm, cách kiểm chứng và điều kiện ngoại lệ.
- Kết luận liên quan sự thật phần cứng cụ thể của bo mạch này dẫn chiếu `docs/hardware-design/`, không lặp lại.
- Yêu cầu có thể cưỡng chế bằng lint, kiểm thử hoặc script phải đồng thời được hiện thực thành kiểm tra tự động, không chỉ dựa vào việc agent đọc văn bản.
- Khi thêm quy chuẩn mới hãy cập nhật chỉ mục trong file này.

## Luồng AI

- [ai-guide.vi.md](ai-guide.vi.md): luồng phát triển AI (dành cho trợ lý lập trình AI: thiết lập ngữ cảnh, chia yêu cầu, ranh giới BSP, định dạng nghiệm thu bàn giao).
- [Kỹ năng AI cốt lõi](../../skills/README.vi.md): phát triển, chuẩn bị môi trường, build, kiểm thử thiết bị thật và chẩn đoán, kèm ví dụ cài đặt và sử dụng.

## Quy ước kỹ thuật (engineering)

- [game-demo-to-device-acceptance.vi.md](engineering/game-demo-to-device-acceptance.vi.md): logic trò chơi C/Wasm dùng chung, nghiệm thu cách chơi trên web trước rồi nghiệm thu biểu hiện trên thiết bị thật.
- [environment-setup.vi.md](engineering/environment-setup.vi.md): hướng dẫn môi trường cho AI trên máy mới, gồm tuyến tải xuống quốc tế và Trung Quốc đại lục.
- [build-and-test.vi.md](engineering/build-and-test.vi.md): xây dựng và kiểm chứng (lệnh ESP-IDF, kiểm thử logic, yêu cầu kiểm chứng thay đổi).
- [firmware-layout.vi.md](engineering/firmware-layout.vi.md): bố cục phân vùng mặc định/tùy chỉnh của người dùng và kiểm chứng sản phẩm hợp nhất.
- [coding-conventions.vi.md](engineering/coding-conventions.vi.md): quy ước mã (phong cách ngôn ngữ, tái sử dụng, chú thích, đồng bộ kiểm thử, ràng buộc tài nguyên, v.v.), gồm tích hợp phông chữ tiếng Trung, rà soát khoảng trắng/ô vuông và nghiệm thu hiển thị.
- [lvgl-chinese-fonts.vi.md](engineering/lvgl-chinese-fonts.vi.md): hướng dẫn từng bước về cấu hình CJK, sinh/liên kết phông, ví dụ fallback, kiểm tra ký tự thiếu và xử lý sự cố.
- [wifi-provisioning.vi.md](engineering/wifi-provisioning.vi.md): tham khảo cấu hình Wi-Fi qua Bluetooth từ nhánh BLUFI, gồm tên ứng dụng nhỏ đi kèm và kiểm tra tích hợp.

## CI (ci)

- [CI-validation.vi.md](ci/CI-validation.vi.md): kiểm tra kho mã tự động, host tests và kiểm chứng firmware cho Pull Request và main.
- [CI-build-and-release.vi.md](ci/CI-build-and-release.vi.md): mô tả build và phát hành tự động (tag kích hoạt biên dịch firmware tự động và phát hành Release).
- [CI-sync-main.vi.md](ci/CI-sync-main.vi.md): mô tả đồng bộ upstream (định kỳ đồng bộ `main` của upstream `FoloToy/ai-passport` về `main` của fork này).

## Quy trình phát hành/hoàn tất (release)

- [publish-to-community.vi.md](release/publish-to-community.vi.md): hướng dẫn phát hành lên cộng đồng (phát hành firmware hiện tại lên chợ cộng đồng AI Passport).
- [project-completion.vi.md](release/project-completion.vi.md): hướng dẫn quy trình hoàn tất phát triển dự án (một nhóm thao tác khép lại tùy chọn).
- [file-issues.vi.md](release/file-issues.vi.md): hướng dẫn gửi issue (gửi đề xuất dưới dạng GitHub issue upstream).
