#pragma once
#include "esp_err.h"
#include <stdint.h>

esp_err_t drv2605l_init(i2c_port_t port, int enable_pin);
void drv2605l_play_pattern(uint8_t effect_id);
