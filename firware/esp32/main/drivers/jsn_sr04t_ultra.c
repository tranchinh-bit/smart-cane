#include "jsn_sr04t_ultra.h"
#include "driver/gpio.h"
#include "esp_timer.h"
#include "esp_log.h"

static const char *TAG = "JSN";
static int s_trig, s_echo;

void jsn_sr04t_init(int trig_pin, int echo_pin)
{
    s_trig = trig_pin;
    s_echo = echo_pin;

    gpio_config_t io = {
        .pin_bit_mask = (1ULL << s_trig),
        .mode = GPIO_MODE_OUTPUT,
    };
    gpio_config(&io);

    io.pin_bit_mask = (1ULL << s_echo);
    io.mode = GPIO_MODE_INPUT;
    gpio_config(&io);

    ESP_LOGI(TAG, "JSN SR04T init");
}

float jsn_sr04t_read_m(void)
{
    // Rất đơn giản, không xử lý timeout phức tạp
    gpio_set_level(s_trig, 0);
    ets_delay_us(2);
    gpio_set_level(s_trig, 1);
    ets_delay_us(10);
    gpio_set_level(s_trig, 0);

    int64_t start = esp_timer_get_time();
    while (gpio_get_level(s_echo) == 0) {
        if (esp_timer_get_time() - start > 30000) return -1.0f;
    }
    int64_t echo_start = esp_timer_get_time();
    while (gpio_get_level(s_echo) == 1) {
        if (esp_timer_get_time() - echo_start > 30000) return -1.0f;
    }
    int64_t echo_end = esp_timer_get_time();

    float us = (float)(echo_end - echo_start);
    float dist_cm = us / 58.0f;
    return dist_cm / 100.0f;
}
