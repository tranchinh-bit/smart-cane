#include "vl53_tof.h"
#include "i2c_bus.h"
#include "esp_log.h"

static const char *TAG = "VL53";
#define VL53_ADDR 0x29

esp_err_t vl53_tof_init(i2c_port_t port)
{
    (void)port;
    // Ở đây bạn cần init thật sự theo datasheet VL53; tạm thời giả lập
    ESP_LOGI(TAG, "VL53 init (stub)");
    return ESP_OK;
}

float vl53_tof_read_m(void)
{
    // TODO: đọc thật từ sensor; tạm thời trả về 1.2 m
    return 1.2f;
}
