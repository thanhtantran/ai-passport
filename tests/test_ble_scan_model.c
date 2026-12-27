#include "ble_scan_model.h"

#include <assert.h>
#include <stdio.h>
#include <string.h>

static ble_scan_event_t event_with_addr(uint8_t id, int8_t rssi)
{
    ble_scan_event_t event = { 0 };
    event.addr[0] = id;
    event.addr_type = 1;
    event.rssi = rssi;
    return event;
}

static void test_parse_apple_findmy(void)
{
    // Apple Find My: len=0x1E, type=0xFF, company 4C 00, subtype 0x12.
    uint8_t ad[31] = { 0 };
    ad[0] = 0x1E;
    ad[1] = 0xFF;
    ad[2] = 0x4C;
    ad[3] = 0x00;
    ad[4] = 0x12;
    ad[5] = 0x19;
    ad[30] = 0x00;

    ble_scan_event_t event = { .rssi = -55, .addr_type = 1 };
    event.addr[0] = 0xAA;
    ble_scan_parse_ad(ad, sizeof(ad), &event);
    assert(event.has_apple_manufacturer);
    assert(event.has_findmy);
    assert(event.rssi == -55 && event.addr[0] == 0xAA && event.addr_type == 1);
    assert(event.name[0] == '\0');
}

static void test_parse_apple_other_and_non_apple(void)
{
    const uint8_t apple_other[] = { 0x05, 0xFF, 0x4C, 0x00, 0x10, 0x00 };
    ble_scan_event_t event = { 0 };
    ble_scan_parse_ad(apple_other, sizeof(apple_other), &event);
    assert(event.has_apple_manufacturer && !event.has_findmy);

    const uint8_t other_company[] = { 0x05, 0xFF, 0x81, 0x00, 0x12, 0x00 };
    ble_scan_parse_ad(other_company, sizeof(other_company), &event);
    assert(!event.has_apple_manufacturer && !event.has_findmy);
}

static void test_parse_name_and_multiple_fields(void)
{
    const uint8_t ad[] = {
        0x02, 0x01, 0x06,
        0x07, 0x09, 'A', 'i', 'r', 'T', 'a', 'g',
        0x05, 0xFF, 0x4C, 0x00, 0x12, 0x19,
    };
    ble_scan_event_t event = { 0 };
    ble_scan_parse_ad(ad, sizeof(ad), &event);
    assert(strcmp(event.name, "AirTag") == 0);
    assert(event.has_findmy);

    // Shortened name (0x08) with non-printable bytes is sanitized.
    const uint8_t short_name[] = { 0x04, 0x08, 'B', 0x01, 'T' };
    ble_scan_parse_ad(short_name, sizeof(short_name), &event);
    assert(strcmp(event.name, "B?T") == 0);
    assert(!event.has_findmy && !event.has_apple_manufacturer);

    // Long name is truncated to BLE_SCAN_NAME_MAX - 1.
    uint8_t long_name[1 + 1 + 20];
    long_name[0] = 21;
    long_name[1] = 0x09;
    memset(long_name + 2, 'X', 19);
    ble_scan_parse_ad(long_name, sizeof(long_name), &event);
    assert(strlen(event.name) == BLE_SCAN_NAME_MAX - 1);
}

static void test_parse_truncated_and_zero_padding(void)
{
    const uint8_t truncated[] = { 0x05, 0xFF, 0x4C };
    ble_scan_event_t event = { 0 };
    event.has_findmy = true;
    ble_scan_parse_ad(truncated, sizeof(truncated), &event);
    assert(!event.has_apple_manufacturer && !event.has_findmy);
    assert(event.name[0] == '\0');

    const uint8_t padding_first[] = { 0x00, 0x05, 0xFF, 0x4C, 0x00, 0x12, 0x19 };
    ble_scan_parse_ad(padding_first, sizeof(padding_first), &event);
    assert(!event.has_apple_manufacturer && !event.has_findmy);

    ble_scan_parse_ad(NULL, 10, &event);
    assert(!event.has_apple_manufacturer && !event.has_findmy);
}

static void test_list_upsert_dedup_and_limits(void)
{
    ble_scan_list_t list = { 0 };
    ble_scan_event_t event = event_with_addr(1, -70);
    event.has_findmy = true;
    strcpy(event.name, "Tag");
    ble_scan_device_t *slot = ble_scan_list_upsert(&list, &event);
    assert(slot && list.count == 1 && list.seen_total == 1);
    assert(slot->has_findmy && strcmp(slot->name, "Tag") == 0);

    // Same address updates RSSI and accumulates flags; empty name keeps old one.
    event = event_with_addr(1, -45);
    event.has_apple_manufacturer = true;
    slot = ble_scan_list_upsert(&list, &event);
    assert(list.count == 1 && list.seen_total == 2);
    assert(slot->rssi == -45 && slot->has_findmy && slot->has_apple_manufacturer);
    assert(strcmp(slot->name, "Tag") == 0);

    // Same address bytes but different address type is a separate device.
    event = event_with_addr(1, -60);
    event.addr_type = 0;
    ble_scan_list_upsert(&list, &event);
    assert(list.count == 2);

    ble_scan_list_clear(&list);
    for (uint8_t i = 0; i < BLE_SCAN_MAX_DEVICES; i++) {
        event = event_with_addr(i, (int8_t)(-50 - i));
        assert(ble_scan_list_upsert(&list, &event) != NULL);
    }
    assert(list.count == BLE_SCAN_MAX_DEVICES);

    // Weaker than the weakest (-65) is ignored; stronger replaces the weakest.
    event = event_with_addr(99, -70);
    assert(ble_scan_list_upsert(&list, &event) == NULL);
    event = event_with_addr(77, -40);
    slot = ble_scan_list_upsert(&list, &event);
    assert(slot && slot->addr[0] == 77 && slot->rssi == -40);
    assert(list.count == BLE_SCAN_MAX_DEVICES);
    assert(list.seen_total == BLE_SCAN_MAX_DEVICES + 2);
    for (size_t i = 0; i < list.count; i++) {
        assert(list.devices[i].addr[0] != (BLE_SCAN_MAX_DEVICES - 1));
    }
}

static void test_list_sort_stable_desc(void)
{
    ble_scan_list_t list = { 0 };
    ble_scan_event_t a = event_with_addr(1, -60);
    ble_scan_event_t b = event_with_addr(2, -40);
    ble_scan_event_t c = event_with_addr(3, -60);
    ble_scan_event_t d = event_with_addr(4, -80);
    ble_scan_list_upsert(&list, &a);
    ble_scan_list_upsert(&list, &b);
    ble_scan_list_upsert(&list, &c);
    ble_scan_list_upsert(&list, &d);
    ble_scan_list_sort(&list);
    assert(list.devices[0].addr[0] == 2);
    assert(list.devices[1].addr[0] == 1);
    assert(list.devices[2].addr[0] == 3);
    assert(list.devices[3].addr[0] == 4);
}

static void test_queue_fifo_overflow_and_drain(void)
{
    ble_scan_queue_t queue;
    ble_scan_queue_init(&queue);
    for (uint8_t i = 0; i < BLE_SCAN_QUEUE_DEPTH; i++) {
        ble_scan_event_t event = event_with_addr(i, -50);
        assert(ble_scan_queue_push(&queue, &event));
    }
    ble_scan_event_t extra = event_with_addr(100, -50);
    assert(!ble_scan_queue_push(&queue, &extra));
    assert(queue.dropped == 1);

    ble_scan_event_t popped = { 0 };
    assert(ble_scan_queue_pop(&queue, &popped) && popped.addr[0] == 0);
    assert(ble_scan_queue_push(&queue, &extra));
    assert(ble_scan_queue_pop(&queue, &popped) && popped.addr[0] == 1);

    ble_scan_list_t list = { 0 };
    size_t drained = ble_scan_queue_drain(&queue, &list);
    assert(drained == BLE_SCAN_QUEUE_DEPTH - 1);
    assert(list.count == BLE_SCAN_QUEUE_DEPTH);
    assert(!ble_scan_queue_pop(&queue, &popped));
    assert(list.seen_total == BLE_SCAN_QUEUE_DEPTH);

    // Drain with NULL list only empties the queue.
    ble_scan_event_t event = event_with_addr(5, -30);
    assert(ble_scan_queue_push(&queue, &event));
    assert(ble_scan_queue_drain(&queue, NULL) == 1);
    assert(queue.head == queue.tail);
}

int main(void)
{
    test_parse_apple_findmy();
    test_parse_apple_other_and_non_apple();
    test_parse_name_and_multiple_fields();
    test_parse_truncated_and_zero_padding();
    test_list_upsert_dedup_and_limits();
    test_list_sort_stable_desc();
    test_queue_fifo_overflow_and_drain();
    puts("BLE scan model tests: PASS");
    return 0;
}
