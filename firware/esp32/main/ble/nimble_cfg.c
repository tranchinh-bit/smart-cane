#include "nimble_cfg.h"
#include "esp_nimble_hci.h"
#include "nimble/nimble_port.h"
#include "nimble/nimble_port_freertos.h"
#include "host/ble_hs.h"
#include "esp_log.h"

static const char *TAG = "NIMBLE";

static void ble_host_task(void *param)
{
    nimble_port_run();
    nimble_port_freertos_deinit();
}

void nimble_cfg_init(void)
{
    esp_nimble_hci_and_controller_init();
    nimble_port_init();
    ble_hs_cfg.sync_cb = NULL;
    nimble_port_freertos_init(ble_host_task);
    ESP_LOGI(TAG, "NimBLE init");
}
