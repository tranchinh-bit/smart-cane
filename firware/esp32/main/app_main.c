#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/timers.h"
#include "freertos/queue.h"
#include "esp_log.h"
#include "nvs_flash.h"

#include "app_config.h"
#include "drivers/i2c_bus.h"
#include "drivers/neo6m_gps.h"
#include "drivers/a7680c_modem.h"
#include "drivers/icm20948_imu.h"
#include "drivers/vl53_tof.h"
#include "drivers/jsn_sr04t_ultra.h"
#include "drivers/drv2605l_haptic.h"
#include "drivers/audio_out.h"
#include "drivers/gpio_keys.h"
#include "drivers/power_mgr.h"

#include "core/sensor_hub.h"
#include "core/hazard_detect.h"
#include "core/ui_feedback.h"
#include "core/sos_manager.h"
#include "core/nav_cue.h"

#include "ble/nimble_cfg.h"
#include "ble/ble_svc.h"

static const char *TAG = "APP";

// Queues
QueueHandle_t g_sensor_queue;
QueueHandle_t g_hazard_queue;
QueueHandle_t g_nav_queue;

// Tasks prototypes
static void sensor_task(void *arg);
static void fusion_task(void *arg);
static void ui_task(void *arg);
static void sos_task(void *arg);

void app_main(void)
{
    esp_err_t ret = nvs_flash_init();
    if (ret != ESP_OK) {
        ESP_LOGE(TAG, "NVS init failed: %s", esp_err_to_name(ret));
    }

    i2c_bus_init();
    power_mgr_init();
    gpio_keys_init();
    audio_out_init(GPIO_AUDIO_PWM);
    drv2605l_init(I2C_PORT, GPIO_DRV2605_EN);
    vl53_tof_init(I2C_PORT);
    jsn_sr04t_init(GPIO_JSN_TRIG, GPIO_JSN_ECHO);
    icm20948_init(I2C_PORT);
    neo6m_gps_init(GPS_UART_NUM, GPS_TX_PIN, GPS_RX_PIN);
    a7680c_modem_init(MODEM_UART_NUM, MODEM_TX_PIN, MODEM_RX_PIN);

    // Create queues
    g_sensor_queue = xQueueCreate(8, sizeof(sc_sensor_snapshot_t));
    g_hazard_queue = xQueueCreate(8, sizeof(sc_hazard_t));
    g_nav_queue    = xQueueCreate(8, sizeof(sc_nav_cue_t));

    // Init BLE
    nimble_cfg_init();
    ble_svc_init();

    // Core init
    hazard_detect_init();
    ui_feedback_init();
    sos_manager_init();
    nav_cue_init();

    xTaskCreatePinnedToCore(sensor_task, "sensor_task", 4096, NULL, 8, NULL, 0);
    xTaskCreatePinnedToCore(fusion_task, "fusion_task", 4096, NULL, 9, NULL, 0);
    xTaskCreatePinnedToCore(ui_task, "ui_task", 4096, NULL, 6, NULL, 1);
    xTaskCreatePinnedToCore(sos_task, "sos_task", 4096, NULL, 7, NULL, 1);

    ESP_LOGI(TAG, "Smart cane started");
}

static void sensor_task(void *arg)
{
    sc_sensor_snapshot_t snap;

    while (1) {
        snap.tof_m   = vl53_tof_read_m();
        snap.ultra_m = jsn_sr04t_read_m();
        icm20948_read_euler(&snap.pitch_deg, &snap.roll_deg, &snap.yaw_deg);
        snap.batt_v  = power_mgr_read_batt_v();

        if (xQueueOverwrite(g_sensor_queue, &snap) != pdPASS) {
            // ignore
        }

        vTaskDelay(pdMS_TO_TICKS(SC_SENSOR_TICK_MS));
    }
}

static void fusion_task(void *arg)
{
    sc_sensor_snapshot_t snap;
    sc_hazard_t hazard;

    while (1) {
        if (xQueueReceive(g_sensor_queue, &snap, portMAX_DELAY) == pdTRUE) {
            hazard_detect_run(&snap, &hazard);

            if (hazard.type != HAZARD_NONE) {
                xQueueSend(g_hazard_queue, &hazard, 0);
                ble_svc_notify_hazard(&hazard);
            }

            ui_feedback_on_sensor(&snap, &hazard);
        }
        vTaskDelay(pdMS_TO_TICKS(SC_FUSION_TICK_MS));
    }
}

static void ui_task(void *arg)
{
    sc_hazard_t hazard;
    sc_nav_cue_t cue;

    while (1) {
        if (xQueueReceive(g_hazard_queue, &hazard, pdMS_TO_TICKS(50)) == pdTRUE) {
            ui_feedback_on_hazard(&hazard);
        }

        if (xQueueReceive(g_nav_queue, &cue, pdMS_TO_TICKS(10)) == pdTRUE) {
            ui_feedback_on_nav_cue(cue);
        }
    }
}

static void sos_task(void *arg)
{
    while (1) {
        bool sos_pressed = gpio_keys_read_sos();
        sos_manager_tick(sos_pressed);
        vTaskDelay(pdMS_TO_TICKS(50));
    }
}
