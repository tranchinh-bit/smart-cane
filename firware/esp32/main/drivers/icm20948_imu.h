#pragma once
#include "esp_err.h"

esp_err_t icm20948_init(i2c_port_t port);
esp_err_t icm20948_read_euler(float *pitch, float *roll, float *yaw);
