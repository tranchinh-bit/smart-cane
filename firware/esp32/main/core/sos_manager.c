#include "sos_manager.h"
#include "drivers/a7680c_modem.h"
#include "drivers/neo6m_gps.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_log.h"

static const char *TAG = "SOS";
static int s_press_ms = 0;
static bool s_sending = false;
#define SOS_HOLD_MS 2000

void sos_manager_init(void)
{
    s_press_ms = 0;
    s_sending = false;
}

void sos_manager_tick(bool sos_pressed)
{
    const int step = 50;

    if (s_sending) return;

    if (sos_pressed) {
        s_press_ms += step;
        if (s_press_ms >= SOS_HOLD_MS) {
            s_sending = true;
            gps_fix_t fix;
            neo6m_gps_get_fix(&fix);

            char msg[160];
            if (fix.valid) {
                snprintf(msg, sizeof(msg),
                         "SOS! Location: %.6f, %.6f", fix.lat, fix.lon);
            } else {
                snprintf(msg, sizeof(msg), "SOS! Location unknown.");
            }
            // TODO: cấu hình số điện thoại người thân
            a7680c_modem_send_sms("+84000000000", msg);
            ESP_LOGW(TAG, "SOS sent: %s", msg);
            s_press_ms = 0;
            s_sending = false;
        }
    } else {
        s_press_ms = 0;
    }
}
