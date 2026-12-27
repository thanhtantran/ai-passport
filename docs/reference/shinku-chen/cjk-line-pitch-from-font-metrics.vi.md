<p align="right">
  <strong>Tiếng Việt</strong> · <a href="cjk-line-pitch-from-font-metrics.md">English</a>
</p>

# Khoảng cách dòng phải tính theo độ đo phông chữ, không phải theo cỡ chữ sinh

Mục này rút ra từ **trình đọc limelight lemonade jam** (`v0.1.0-limelight`). Khi nghiệm thu trên thiết bị thật phát hiện năm dòng chính văn
tràn hộp văn bản — dòng cuối bị vẽ ra ngoài vùng bố cục của chính người đọc, trên màn hình trông như "hộp thoại bị chữ lấp đầy".
Sau khi sửa đã kiểm chứng bằng cách đọc lại khung trên thiết bị thật, đếm số dòng có vết mực.

## Công thức LVGL thực dùng

Khoảng cách dòng của nhãn LVGL là:

```text
pitch = font->line_height + text_line_space
```

`line_height` thuộc về phông chữ; và với tập con CJK, nó thường **lớn hơn cỡ chữ sinh**: tập con
16px sinh từ Noto Sans SC báo `line_height = 20`, `base_line = 3`. Vì vậy khi viết style "cỡ chữ sinh trừ khung chữ" — đúng cách của
vài trình đọc trước đây trong fork này:

```c
/* 从模板抄来的,对这个字体是错的 */
lv_obj_set_style_text_line_space(ui->body, LIME_UI_LINE_H - 16, 0);
```

khoảng cách dòng thực tế thành 24px chứ không phải 20px mong muốn. Năm dòng do đó cần 120px, mà hộp chính văn chỉ có 100px, dòng thứ năm bị vẽ ra ngoài hộp.

## Cách sửa

Tính khoảng cách theo phông chữ mà nhãn thực sự dùng, để khi đổi phông khoảng cách dòng vẫn bằng hằng số bố cục:

```c
lv_obj_set_style_text_line_space(
    ui->body, LIME_UI_LINE_H - (int32_t)ui->font_cjk->line_height, 0);
lv_obj_set_style_max_height(ui->body, LIME_UI_LINES * LIME_UI_LINE_H, 0);
```

Thêm một rào chắn lúc biên dịch để quan hệ này không bị âm thầm sửa hỏng — số dòng mỗi trang dùng cho phân trang phải khớp hình học nhãn:

```c
_Static_assert(LIME_UI_LINES * LIME_UI_LINE_H + 7 <= LIME_UI_BOX_H,
               "Số dòng chính văn × chiều cao dòng phải vừa hộp chính văn (gồm lề trên 7px)");
```

## Đo trên thiết bị thật, đừng tin mã sắp chữ

Trình đọc có thể truyền cả khung về cổng nối tiếp, nên khoảng cách dòng **đo được**: đọc lại vùng ảnh 240 × 214 cùng dải chính văn, đếm các dòng
có vết chữ là được. Bản ghi đo thực tế trên máy:

| | Dòng có mực (tọa độ khung) | Khoảng dòng |
| --- | --- | --- |
| Trước sửa | 220–235, 244–259 | **24 px** |
| Sau sửa | 220–235, 240–255, 260–275, 280–295, 300–315 | **20 px** |

Dòng thứ hai chính là bằng chứng nghiệm thu: năm dòng × 20px chiếm đúng 100px, dòng cuối kết thúc ở dòng 315, không có nội dung nào vẽ ra ngoài dải chính văn
(phủ các dòng 214–319).

## Cách viết này từ đâu ra

`- 16` viết cứng được chép từ một trình đọc tiểu thuyết hình ảnh trước đây của fork này, phông của nó tình cờ sinh cùng cách, còn hội thoại
lại ngắn đến mức hiếm khi tràn. **Chỉ cần liên quan tập con CJK, hãy coi "cỡ chữ sinh" và "chiều cao dòng phông" là hai số khác nhau**, và
cố gắng dùng một khẳng định tĩnh để gắn bố cục phân trang với hộp nhãn.
