#include "drv2605l_haptic.h"
#include "i2c_bus.h"
#include "driver/gpio.h"
#include "esp_log.h"

static const char *TAG = "HAPTIC";
#define DRV_ADDR 0x5A
static int s_en_pin;

esp_err_t drv2605l_init(i2c_port_t port, int enable_pin)
{
    (void)port;
    s_en_pin = enable_pin;
    gpio_config_t io = {
        .pin_bit_mask = 1ULL << s_en_pin,
        .mode = GPIO_MODE_OUTPUT,
    };
    gpio_config(&io);

    gpio_set_level(s_en_pin, 1);
    // very simplified init sequence
    uint8_t mode = 0x00;
    i2c_bus_write(DRV_ADDR, 0x01, &mode, 1); // out of standby
    ESP_LOGI(TAG, "DRV2605L init");
    return ESP_OK;
}

void drv2605l_play_pattern(uint8_t effect_id)
{
    i2c_bus_write(DRV_ADDR, 0x04, &effect_id, 1); // waveform seq1
    uint8_t go = 1;
    i2c_bus_write(DRV_ADDR, 0x0C, &go, 1); // GO
}
