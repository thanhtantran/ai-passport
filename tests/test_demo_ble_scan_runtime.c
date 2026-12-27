#include "demo_stubs/demo_runtime.c"
#include "../main/demo_ble_scan.c"

int main(void) {
    test_sem_fails = true;
    assert(demo_ble_scan_start() == ESP_ERR_NO_MEM);
    assert(!s_initialized && !s_host_stopped && !s_host_task);
    assert(test_nimble_stops == 0);
    test_sem_fails = false;
    test_nimble_deinits = 0;

    test_create_fails = true;
    assert(demo_ble_scan_start() == ESP_ERR_NO_MEM);
    assert(!s_initialized && !s_host_task && !s_host_stopped);
    assert(test_nimble_stops == 0 && test_nimble_deinits == 1);
    assert(demo_ble_scan_stop() == ESP_OK); // Creation failure must not trap the page.
    test_create_fails = false;

    assert(demo_ble_scan_start() == ESP_OK);
    assert(demo_ble_scan_start() == ESP_ERR_INVALID_STATE); // No double start.
    assert(s_queue.head == 0 && s_list.count == 0 && s_selected == 0);

    // Sync infers the address and starts the first scan.
    on_sync();
    assert(s_state == BLE_SCAN_SCANNING && test_ble_disc_starts == 1);

    // One Find My advertisement delivered from the NimBLE host context reaches
    // the model through the SPSC queue, not through LVGL.
    static const uint8_t ad[] = { 0x05, 0xFF, 0x4C, 0x00, 0x12, 0x19 };
    struct ble_gap_event event = { 0 };
    event.type = BLE_GAP_EVENT_DISC;
    event.disc.addr.type = 1;
    for (int i = 0; i < 6; i++) event.disc.addr.val[i] = (uint8_t)(i + 1);
    event.disc.rssi = -42;
    event.disc.data = ad;
    event.disc.length_data = sizeof(ad);
    assert(test_ble_disc_cb(&event, test_ble_disc_arg) == 0);
    assert(s_queue.head == 1 && s_list.count == 0);

    ble_scan_queue_drain(&s_queue, &s_list);
    ble_scan_list_sort(&s_list);
    assert(s_list.count == 1 && s_list.seen_total == 1);
    assert(s_list.devices[0].has_findmy && s_list.devices[0].has_apple_manufacturer);
    assert(s_list.devices[0].rssi == -42 && s_list.devices[0].addr[5] == 6);

    // A completed scan restarts while the page still wants scanning.
    event.type = BLE_GAP_EVENT_DISC_COMPLETE;
    assert(test_ble_disc_cb(&event, test_ble_disc_arg) == 0);
    assert(test_ble_disc_starts == 2 && s_state == BLE_SCAN_SCANNING);

    TaskHandle_t task = s_host_task;
    assert(demo_ble_scan_stop() == ESP_ERR_TIMEOUT);
    assert(s_host_task == task && !task->deleted);
    assert(test_nimble_stops == 1 && test_ble_disc_cancels == 1);
    assert(!s_start_requested);

    // No restart after stop request even if a completion event is delivered late.
    event.type = BLE_GAP_EVENT_DISC_COMPLETE;
    assert(test_ble_disc_cb(&event, test_ble_disc_arg) == 0);
    assert(test_ble_disc_starts == 2);

    test_run_worker(task);
    assert(s_host_task == task && s_host_stopped->available);
    test_nimble_deinit_result = ESP_FAIL;
    assert(demo_ble_scan_stop() == ESP_FAIL);
    assert(task->deleted && !s_host_task && s_initialized);
    assert(test_nimble_stops == 1); // Do not restart an already stopped host.
    test_nimble_deinit_result = ESP_OK;
    assert(demo_ble_scan_stop() == ESP_OK);
    assert(!s_initialized && !s_host_stopped && s_state == BLE_SCAN_OFF);

    puts("BLE scan lifecycle, queue handoff and restart tests: PASS");
    return 0;
}
