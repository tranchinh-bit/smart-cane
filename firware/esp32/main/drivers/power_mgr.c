#include "power_mgr.h"
#include "driver/adc.h"
#include "esp_adc_cal.h"
#include "app_config.h"

static esp_adc_cal_characteristics_t adc_chars;

void power_mgr_init(void)
{
    adc1_config_width(ADC_WIDTH_BIT_12);
    adc1_config_channel_atten(BATT_ADC_CHANNEL, ADC_ATTEN_DB_11);
    esp_adc_cal_characterize(ADC_UNIT_1, ADC_ATTEN_DB_11,
                             ADC_WIDTH_BIT_12, 1100, &adc_chars);
}

float power_mgr_read_batt_v(void)
{
    int raw = adc1_get_raw(BATT_ADC_CHANNEL);
    uint32_t mv = esp_adc_cal_raw_to_voltage(raw, &adc_chars);
    // nếu dùng chia áp 1:2 => nhân 2
    return (float)mv * 2.0f / 1000.0f;
}
