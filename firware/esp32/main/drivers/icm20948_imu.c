#include "icm20948_imu.h"
#include "i2c_bus.h"
#include "esp_log.h"

static const char *TAG = "IMU";
#define ICM_ADDR 0x68

esp_err_t icm20948_init(i2c_port_t port)
{
    (void)port;
    uint8_t data = 0x01; // clock select
    esp_err_t err = i2c_bus_write(ICM_ADDR, 0x06, &data, 1); // PWR_MGMT_1
    if (err != ESP_OK) {
        ESP_LOGE(TAG, "IMU init fail: %d", err);
    }
    return err;
}

// NOTE: Đơn giản hóa – chỉ đọc các raw accel và convert "tương đối"
esp_err_t icm20948_read_euler(float *pitch, float *roll, float *yaw)
{
    uint8_t buf[6];
    if (i2c_bus_read(ICM_ADDR, 0x2D, buf, 6) != ESP_OK) {
        return ESP_FAIL;
    }
    int16_t ax = (buf[0] << 8) | buf[1];
    int16_t ay = (buf[2] << 8) | buf[3];
    int16_t az = (buf[4] << 8) | buf[5];

    float fax = ax / 16384.0f;
    float fay = ay / 16384.0f;
    float faz = az / 16384.0f;

    *pitch = atan2f(-fax, sqrtf(fay * fay + faz * faz)) * 180.0f / 3.14159f;
    *roll  = atan2f(fay, faz) * 180.0f / 3.14159f;
    *yaw   = 0.0f; // cần fusion với gyro/mag nếu muốn chính xác
    return ESP_OK;
}
