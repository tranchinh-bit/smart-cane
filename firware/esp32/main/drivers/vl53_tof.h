#pragma once
#include "esp_err.h"

esp_err_t vl53_tof_init(i2c_port_t port);
float vl53_tof_read_m(void);
