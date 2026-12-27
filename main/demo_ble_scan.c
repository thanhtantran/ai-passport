// main/demo_ble_scan.c —— NimBLE 观察者扫描页：列出附近 BLE 广播，标注 Apple/Find My。
#include "demo.h"
#include "demo_radio.h"
#include "bsp_display.h"
#include "ui_pixel.h"
#include "ble_scan_model.h"

#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/semphr.h"
#include "freertos/task.h"
#include "host/ble_gap.h"
#include "host/ble_hs.h"
#include "host/util/util.h"
#include "lvgl.h"
#include "nimble/nimble_port.h"
#include "services/gap/ble_svc_gap.h"
#include <stdio.h>
#include <string.h>

static const char *TAG = "demo_ble_scan";

#define BLE_STOP_TIMEOUT_MS 2000
#define VISIBLE_ROWS 5

typedef enum {
    BLE_SCAN_OFF = 0,
    BLE_SCAN_STARTING,
    BLE_SCAN_SCANNING,
    BLE_SCAN_FAILED,
} ble_scan_state_t;

static lv_obj_t *s_scr;
static lv_obj_t *s_status;
static lv_obj_t *s_rows[VISIBLE_ROWS];
static lv_obj_t *s_detail;
static lv_timer_t *s_timer;
static SemaphoreHandle_t s_host_stopped;
static TaskHandle_t s_host_task;
static volatile ble_scan_state_t s_state;
static volatile int s_error;
static uint8_t s_addr_type;
static bool s_initialized;
static volatile bool s_start_requested;
static bool s_stop_in_progress;
static bool s_host_done;
static size_t s_selected;
static ble_scan_list_t s_list;
static ble_scan_queue_t s_queue;

static int gap_event(struct ble_gap_event *event, void *arg);

static int start_scan(void)
{
    struct ble_gap_disc_params params = { 0 };
    params.passive = 0;            // 主动扫描：scan response 可带设备名
    params.filter_duplicates = 0;  // 去重和 RSSI 刷新由 ble_scan_list 负责
    params.limited = 0;

    int rc = ble_gap_disc(s_addr_type, BLE_HS_FOREVER, &params, gap_event, NULL);
    if (rc == 0) s_state = BLE_SCAN_SCANNING;
    return rc;
}

// NimBLE host task 上下文：只解析并投递到无锁队列，不碰 LVGL。
static int gap_event(struct ble_gap_event *event, void *arg)
{
    (void)arg;
    switch (event->type) {
    case BLE_GAP_EVENT_DISC: {
        ble_scan_event_t item = { 0 };
        item.addr_type = event->disc.addr.type;
        memcpy(item.addr, event->disc.addr.val, BLE_SCAN_ADDR_LEN);
        item.rssi = (int8_t)event->disc.rssi;
        ble_scan_parse_ad(event->disc.data, event->disc.length_data, &item);
        (void)ble_scan_queue_push(&s_queue, &item);
        break;
    }
    case BLE_GAP_EVENT_DISC_COMPLETE:
        // 扫描被取消（OK 清空重扫）或到时结束：只要页面仍要求扫描就立即续扫。
        if (s_start_requested) {
            int rc = start_scan();
            if (rc != 0) {
                s_error = rc;
                s_state = BLE_SCAN_FAILED;
            }
        }
        break;
    default:
        break;
    }
    return 0;
}

static void on_reset(int reason)
{
    s_error = reason;
    s_state = BLE_SCAN_FAILED;
}

static void on_sync(void)
{
    int rc = ble_hs_util_ensure_addr(0);
    if (rc == 0) rc = ble_hs_id_infer_auto(0, &s_addr_type);
    if (rc == 0 && s_start_requested) rc = start_scan();
    if (rc != 0) {
        s_error = rc;
        s_state = BLE_SCAN_FAILED;
    }
}

static void host_task(void *arg)
{
    (void)arg;
    nimble_port_run();
    // Do not use the port wrapper: it keeps a private task handle and ignores
    // task-creation failure. This page owns creation, acknowledgement and deletion.
    xSemaphoreGive(s_host_stopped);
    for (;;) vTaskSuspend(NULL);
}

esp_err_t demo_ble_scan_start(void)
{
    if (s_initialized) {
        s_error = ESP_ERR_INVALID_STATE;
        return ESP_ERR_INVALID_STATE;
    }

    s_state = BLE_SCAN_STARTING;
    s_stop_in_progress = false;
    s_host_done = false;
    s_start_requested = false;
    s_selected = 0;
    ble_scan_queue_init(&s_queue);
    ble_scan_list_clear(&s_list);

    esp_err_t err = demo_radio_nvs_prepare();
    if (err != ESP_OK) {
        s_error = err;
        s_state = BLE_SCAN_FAILED;
        return err;
    }

    err = nimble_port_init();
    if (err != ESP_OK) {
        s_error = err;
        s_state = BLE_SCAN_FAILED;
        return err;
    }
    s_initialized = true;
    s_host_stopped = xSemaphoreCreateBinary();
    if (!s_host_stopped) {
        err = ESP_ERR_NO_MEM;
        goto failed_start;
    }

    ble_svc_gap_init();

    ble_hs_cfg.reset_cb = on_reset;
    ble_hs_cfg.sync_cb = on_sync;
    s_start_requested = true;
    if (xTaskCreatePinnedToCore(host_task, "nimble_scan", NIMBLE_HS_STACK_SIZE,
                               NULL, configMAX_PRIORITIES - 4, &s_host_task,
                               NIMBLE_CORE) != pdPASS) {
        err = ESP_ERR_NO_MEM;
        goto failed_start;
    }
    return ESP_OK;

failed_start:
    // No host task exists, so nimble_port_stop() would return BLE_HS_EALREADY.
    // Directly deinitialize; retain ownership if cleanup itself needs a retry.
    s_start_requested = false;
    esp_err_t cleanup = demo_ble_scan_stop();
    if (cleanup != ESP_OK) {
        ESP_LOGE(TAG, "NimBLE startup cleanup failed: %s", esp_err_to_name(cleanup));
    }
    s_error = err;
    s_state = BLE_SCAN_FAILED;
    return err;
}

esp_err_t demo_ble_scan_stop(void)
{
    s_start_requested = false;
    if (!s_initialized) return ESP_OK;

    if (s_host_task && !s_stop_in_progress) {
        (void)ble_gap_disc_cancel();
        int rc = nimble_port_stop();
        if (rc != 0) {
            ESP_LOGE(TAG, "nimble_port_stop 失败: %d", rc);
            s_error = rc;
            s_state = BLE_SCAN_FAILED;
            return ESP_FAIL;
        }
        s_stop_in_progress = true;
    }

    if (s_host_task && !s_host_done) {
        if (!s_host_stopped ||
            xSemaphoreTake(s_host_stopped, pdMS_TO_TICKS(BLE_STOP_TIMEOUT_MS)) != pdTRUE) {
            ESP_LOGE(TAG, "等待 NimBLE host 停止超时");
            s_error = ESP_ERR_TIMEOUT;
            s_state = BLE_SCAN_FAILED;
            return ESP_ERR_TIMEOUT;
        }
        s_host_done = true;
    }

    if (s_host_task) {
        vTaskDelete(s_host_task);
        s_host_task = NULL;
    }

    esp_err_t err = nimble_port_deinit();
    if (err != ESP_OK) {
        ESP_LOGE(TAG, "nimble_port_deinit 失败: %s", esp_err_to_name(err));
        s_error = err;
        s_state = BLE_SCAN_FAILED;
        return err;
    }
    s_initialized = false;
    s_stop_in_progress = false;
    s_host_done = false;
    if (s_host_stopped) {
        vSemaphoreDelete(s_host_stopped);
        s_host_stopped = NULL;
    }
    s_state = BLE_SCAN_OFF;
    return ESP_OK;
}

static size_t findmy_count(void)
{
    size_t count = 0;
    for (size_t i = 0; i < s_list.count; i++) {
        if (s_list.devices[i].has_findmy) count++;
    }
    return count;
}

static void refresh_status_ui(void)
{
    char text[64];
    snprintf(text, sizeof(text), "%u dev  FM %u  adv %lu",
             (unsigned)s_list.count, (unsigned)findmy_count(),
             (unsigned long)s_list.seen_total);
    lv_label_set_text(s_status, text);
}

static void refresh_list_ui(void)
{
    char line[40];
    for (size_t row = 0; row < VISIBLE_ROWS; row++) {
        if (row < s_list.count) {
            const ble_scan_device_t *d = &s_list.devices[row];
            const char *tag = d->has_findmy ? "FM"
                            : (d->has_apple_manufacturer ? "AP" : "--");
            snprintf(line, sizeof(line), "%c%4d %s %02X:%02X:%02X",
                     row == s_selected ? '>' : ' ', (int)d->rssi, tag,
                     d->addr[5], d->addr[4], d->addr[3]);
            lv_label_set_text(s_rows[row], line);
        } else {
            lv_label_set_text(s_rows[row], row == 0 ? "No devices yet" : "");
        }
    }
}

static void refresh_detail_ui(void)
{
    if (s_selected >= s_list.count) {
        lv_label_set_text(s_detail, "OK: clear + rescan\nUP/DOWN: select");
        return;
    }
    const ble_scan_device_t *d = &s_list.devices[s_selected];
    const char *kind = d->has_findmy ? "FindMy"
                     : (d->has_apple_manufacturer ? "Apple" : "Other");
    char text[96];
    snprintf(text, sizeof(text), "%02X:%02X:%02X:%02X:%02X:%02X %s\n%d dBm %s",
             d->addr[5], d->addr[4], d->addr[3],
             d->addr[2], d->addr[1], d->addr[0],
             kind, (int)d->rssi, d->name);
    lv_label_set_text(s_detail, text);
}

static void tick(lv_timer_t *timer)
{
    (void)timer;
    switch (s_state) {
    case BLE_SCAN_STARTING:
        lv_label_set_text(s_status, "Starting NimBLE...");
        break;
    case BLE_SCAN_SCANNING:
        if (ble_scan_queue_drain(&s_queue, &s_list) > 0) {
            ble_scan_list_sort(&s_list);
            if (s_list.count == 0) {
                s_selected = 0;
            } else if (s_selected >= s_list.count) {
                s_selected = s_list.count - 1;
            }
        }
        refresh_status_ui();
        refresh_list_ui();
        refresh_detail_ui();
        break;
    case BLE_SCAN_FAILED:
        lv_label_set_text_fmt(s_status, "BLE failed: %d", s_error);
        s_state = BLE_SCAN_OFF;
        break;
    default:
        break;
    }
}

void demo_ble_scan_enter(void)
{
    s_scr = ui_pixel_screen_create("BLE SCAN");

    s_status = lv_label_create(s_scr);
    lv_obj_set_width(s_status, 210);
    lv_obj_set_style_text_font(s_status, &lv_font_montserrat_14, 0);
    lv_obj_set_style_text_color(s_status, lv_color_hex(UI_INK), 0);
    lv_obj_align(s_status, LV_ALIGN_TOP_LEFT, 15, 52);
    lv_label_set_text(s_status, "Starting NimBLE...");

    lv_obj_t *list = ui_pixel_panel_create(s_scr, 12, 76, 216, 126, UI_PAPER);
    for (size_t row = 0; row < VISIBLE_ROWS; row++) {
        s_rows[row] = lv_label_create(list);
        lv_obj_set_width(s_rows[row], 200);
        lv_obj_set_style_text_font(s_rows[row], &lv_font_montserrat_14, 0);
        lv_obj_set_style_text_color(s_rows[row], lv_color_hex(UI_INK), 0);
        lv_obj_align(s_rows[row], LV_ALIGN_TOP_LEFT, 0, (int)row * 21);
        lv_label_set_text(s_rows[row], "");
    }

    lv_obj_t *detail = ui_pixel_panel_create(s_scr, 12, 210, 216, 66, UI_PAPER);
    s_detail = lv_label_create(detail);
    lv_obj_set_width(s_detail, 200);
    lv_obj_set_style_text_font(s_detail, &lv_font_montserrat_14, 0);
    lv_obj_set_style_text_color(s_detail, lv_color_hex(UI_SKY_DARK), 0);
    lv_obj_align(s_detail, LV_ALIGN_TOP_LEFT, 0, 0);
    lv_label_set_text(s_detail, "OK: clear + rescan\nUP/DOWN: select");

    s_timer = lv_timer_create(tick, 100, NULL);
    lv_screen_load(s_scr);
    s_state = BLE_SCAN_STARTING;
}

void demo_ble_scan_exit(void)
{
    if (s_timer) {
        lv_timer_delete(s_timer);
        s_timer = NULL;
    }
    if (s_scr) {
        lv_obj_delete(s_scr);
        s_scr = NULL;
        s_status = s_detail = NULL;
        for (size_t row = 0; row < VISIBLE_ROWS; row++) s_rows[row] = NULL;
    }
}

void demo_ble_scan_key(bsp_btn_t btn, bsp_btn_ev_t ev)
{
    if (ev != BSP_BTN_CLICK || !s_initialized || s_state != BLE_SCAN_SCANNING) return;

    if (btn == BSP_BTN_UP || btn == BSP_BTN_DOWN) {
        if (!bsp_lvgl_lock(250)) return;
        if (s_list.count > 0) {
            if (btn == BSP_BTN_UP) {
                s_selected = (s_selected + s_list.count - 1) % s_list.count;
            } else {
                s_selected = (s_selected + 1) % s_list.count;
            }
        }
        bsp_lvgl_unlock();
        return;
    }

    if (btn == BSP_BTN_OK) {
        if (!bsp_lvgl_lock(250)) return;
        // 队列由 LVGL timer 单线程消费，这里只清列表，避免与 NimBLE 生产者竞争队列索引。
        ble_scan_list_clear(&s_list);
        s_selected = 0;
        bsp_lvgl_unlock();
        // 取消当前扫描；gap_event 收到 DISC_COMPLETE 后会按 s_start_requested 续扫。
        int rc = ble_gap_disc_cancel();
        if (rc != 0 && rc != BLE_HS_EALREADY) {
            s_error = rc;
            s_state = BLE_SCAN_FAILED;
        }
    }
}
