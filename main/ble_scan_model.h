// main/ble_scan_model.h —— BLE 扫描页的纯逻辑：解析广播 AD、去重列表、回调→UI 队列。
// 不依赖 ESP-IDF/LVGL，可在主机上测试。
#pragma once

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define BLE_SCAN_ADDR_LEN 6
#define BLE_SCAN_NAME_MAX 16
#define BLE_SCAN_MAX_DEVICES 16
#define BLE_SCAN_QUEUE_DEPTH 16

// Apple 在 AD type 0xFF(manufacturer specific) 里的 company ID(小端 4C 00)。
#define BLE_SCAN_APPLE_COMPANY_ID 0x004C
// Find My network 广播在 company ID 之后的首字节。
#define BLE_SCAN_FINDMY_TYPE 0x12

typedef struct {
    uint8_t addr[BLE_SCAN_ADDR_LEN];
    uint8_t addr_type;
    int8_t rssi;
    bool has_apple_manufacturer;
    bool has_findmy;
    char name[BLE_SCAN_NAME_MAX];
} ble_scan_event_t;

typedef struct {
    uint8_t addr[BLE_SCAN_ADDR_LEN];
    uint8_t addr_type;
    int8_t rssi;
    bool has_apple_manufacturer;
    bool has_findmy;
    char name[BLE_SCAN_NAME_MAX];
} ble_scan_device_t;

typedef struct {
    ble_scan_device_t devices[BLE_SCAN_MAX_DEVICES];
    size_t count;
    uint32_t seen_total;   // 已处理的广播条数（含重复）
} ble_scan_list_t;

// 单生产者（NimBLE host task）/单消费者（LVGL timer）无锁环形队列。
typedef struct {
    ble_scan_event_t items[BLE_SCAN_QUEUE_DEPTH];
    volatile uint32_t head;  // 仅生产者写
    volatile uint32_t tail;  // 仅消费者写
    volatile uint32_t dropped;
} ble_scan_queue_t;

// 解析一条广播载荷的 AD 结构，写入 event 的 has_apple_manufacturer/has_findmy/name。
// 先清空这三个字段，不修改 addr/addr_type/rssi。截断或非法长度处停止解析。
void ble_scan_parse_ad(const uint8_t *data, size_t len, ble_scan_event_t *event);

void ble_scan_list_clear(ble_scan_list_t *list);

// 按 addr+addr_type 去重：已有条目刷新 RSSI，标志按位累积，非空名字覆盖。
// 新设备在列表未满时追加；已满时仅当比当前最弱条目更强才替换它。
// 返回对应条目，未写入时返回 NULL。
ble_scan_device_t *ble_scan_list_upsert(ble_scan_list_t *list,
                                        const ble_scan_event_t *event);

// 按 RSSI 降序稳定排序。
void ble_scan_list_sort(ble_scan_list_t *list);

void ble_scan_queue_init(ble_scan_queue_t *queue);
bool ble_scan_queue_push(ble_scan_queue_t *queue, const ble_scan_event_t *event);
bool ble_scan_queue_pop(ble_scan_queue_t *queue, ble_scan_event_t *event);
// 取出队列中全部广播并写入列表，返回处理条数（list 可为 NULL 只清队列）。
size_t ble_scan_queue_drain(ble_scan_queue_t *queue, ble_scan_list_t *list);
