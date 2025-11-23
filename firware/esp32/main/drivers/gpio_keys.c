#include "gpio_keys.h"
#include "driver/gpio.h"
#include "app_config.h"

void gpio_keys_init(void)
{
    gpio_config_t io = {
        .pin_bit_mask = 1ULL << GPIO_SOS_BTN,
        .mode = GPIO_MODE_INPUT,
        .pull_up_en = GPIO_PULLUP_ENABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE
    };
    gpio_config(&io);
}

bool gpio_keys_read_sos(void)
{
    // active low button
    return gpio_get_level(GPIO_SOS_BTN) == 0;
}
