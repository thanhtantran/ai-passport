#include "ble_scan_model.h"

#include <string.h>

void ble_scan_parse_ad(const uint8_t *data, size_t len, ble_scan_event_t *event)
{
    if (!event) return;
    event->has_apple_manufacturer = false;
    event->has_findmy = false;
    event->name[0] = '\0';
    if (!data) return;

    size_t offset = 0;
    while (offset < len) {
        uint8_t field_len = data[offset++];
        if (field_len == 0) break;                    // 后续填充
        if ((size_t)field_len > len - offset) break;  // 截断字段
        uint8_t type = data[offset];
        size_t payload_len = (size_t)field_len - 1;
        const uint8_t *payload = data + offset + 1;

        if (type == 0xFF && payload_len >= 2) {
            uint16_t company = (uint16_t)(payload[0] | ((uint16_t)payload[1] << 8));
            if (company == BLE_SCAN_APPLE_COMPANY_ID) {
                event->has_apple_manufacturer = true;
                if (payload_len >= 3 && payload[2] == BLE_SCAN_FINDMY_TYPE) {
                    event->has_findmy = true;
                }
            }
        } else if ((type == 0x08 || type == 0x09) && payload_len > 0) {
            size_t n = payload_len < BLE_SCAN_NAME_MAX - 1
                     ? payload_len : BLE_SCAN_NAME_MAX - 1;
            for (size_t i = 0; i < n; i++) {
                uint8_t c = payload[i];
                event->name[i] = (c >= 0x20 && c <= 0x7E) ? (char)c : '?';
            }
            event->name[n] = '\0';
        }
        offset += field_len;
    }
}

void ble_scan_list_clear(ble_scan_list_t *list)
{
    if (!list) return;
    list->count = 0;
    list->seen_total = 0;
}

ble_scan_device_t *ble_scan_list_upsert(ble_scan_list_t *list,
                                        const ble_scan_event_t *event)
{
    if (!list || !event) return NULL;
    list->seen_total++;

    ble_scan_device_t *slot = NULL;
    for (size_t i = 0; i < list->count; i++) {
        if (list->devices[i].addr_type == event->addr_type &&
            memcmp(list->devices[i].addr, event->addr, BLE_SCAN_ADDR_LEN) == 0) {
            slot = &list->devices[i];
            break;
        }
    }
    if (!slot) {
        if (list->count < BLE_SCAN_MAX_DEVICES) {
            slot = &list->devices[list->count++];
            memset(slot, 0, sizeof(*slot));
        } else {
            ble_scan_device_t *weakest = &list->devices[0];
            for (size_t i = 1; i < list->count; i++) {
                if (list->devices[i].rssi < weakest->rssi) weakest = &list->devices[i];
            }
            if (event->rssi <= weakest->rssi) return NULL;
            slot = weakest;
            memset(slot, 0, sizeof(*slot));
        }
        memcpy(slot->addr, event->addr, BLE_SCAN_ADDR_LEN);
        slot->addr_type = event->addr_type;
    }

    slot->rssi = event->rssi;
    slot->has_apple_manufacturer |= event->has_apple_manufacturer;
    slot->has_findmy |= event->has_findmy;
    if (event->name[0] != '\0') {
        memcpy(slot->name, event->name, sizeof(slot->name));
        slot->name[BLE_SCAN_NAME_MAX - 1] = '\0';
    }
    return slot;
}

void ble_scan_list_sort(ble_scan_list_t *list)
{
    if (!list) return;
    for (size_t i = 1; i < list->count; i++) {
        ble_scan_device_t key = list->devices[i];
        size_t j = i;
        while (j > 0 && list->devices[j - 1].rssi < key.rssi) {
            list->devices[j] = list->devices[j - 1];
            j--;
        }
        list->devices[j] = key;
    }
}

void ble_scan_queue_init(ble_scan_queue_t *queue)
{
    if (!queue) return;
    queue->head = 0;
    queue->tail = 0;
    queue->dropped = 0;
}

bool ble_scan_queue_push(ble_scan_queue_t *queue, const ble_scan_event_t *event)
{
    if (!queue || !event) return false;
    uint32_t head = __atomic_load_n(&queue->head, __ATOMIC_RELAXED);
    uint32_t tail = __atomic_load_n(&queue->tail, __ATOMIC_ACQUIRE);
    if (head - tail >= BLE_SCAN_QUEUE_DEPTH) {
        __atomic_add_fetch(&queue->dropped, 1, __ATOMIC_RELAXED);
        return false;
    }
    queue->items[head % BLE_SCAN_QUEUE_DEPTH] = *event;
    __atomic_store_n(&queue->head, head + 1, __ATOMIC_RELEASE);
    return true;
}

bool ble_scan_queue_pop(ble_scan_queue_t *queue, ble_scan_event_t *event)
{
    if (!queue || !event) return false;
    uint32_t tail = __atomic_load_n(&queue->tail, __ATOMIC_RELAXED);
    uint32_t head = __atomic_load_n(&queue->head, __ATOMIC_ACQUIRE);
    if (tail == head) return false;
    *event = queue->items[tail % BLE_SCAN_QUEUE_DEPTH];
    __atomic_store_n(&queue->tail, tail + 1, __ATOMIC_RELEASE);
    return true;
}

size_t ble_scan_queue_drain(ble_scan_queue_t *queue, ble_scan_list_t *list)
{
    size_t processed = 0;
    ble_scan_event_t event;
    while (ble_scan_queue_pop(queue, &event)) {
        if (list) (void)ble_scan_list_upsert(list, &event);
        processed++;
    }
    return processed;
}
