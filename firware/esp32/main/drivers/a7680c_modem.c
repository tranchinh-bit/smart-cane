#include "a7680c_modem.h"
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

static const char *TAG = "MODEM";
static uart_port_t s_uart;

static void send_cmd(const char *cmd, int delay_ms)
{
    uart_write_bytes(s_uart, cmd, strlen(cmd));
    uart_write_bytes(s_uart, "\r\n", 2);
    vTaskDelay(pdMS_TO_TICKS(delay_ms));
}

void a7680c_modem_init(uart_port_t uart_num, int tx_pin, int rx_pin)
{
    s_uart = uart_num;
    uart_config_t cfg = {
        .baud_rate = 115200,
        .data_bits = UART_DATA_8_BITS,
        .parity    = UART_PARITY_DISABLE,
        .stop_bits = UART_STOP_BITS_1,
        .flow_ctrl = UART_HW_FLOWCTRL_DISABLE,
    };
    uart_param_config(s_uart, &cfg);
    uart_set_pin(s_uart, tx_pin, rx_pin, UART_PIN_NO_CHANGE, UART_PIN_NO_CHANGE);
    uart_driver_install(s_uart, 4096, 0, 0, NULL, 0);

    send_cmd("AT", 500);
    send_cmd("ATE0", 500);
    send_cmd("AT+CMGF=1", 500); // text mode
    ESP_LOGI(TAG, "Modem init done");
}

bool a7680c_modem_send_sms(const char *number, const char *text)
{
    char cmd[64];
    snprintf(cmd, sizeof(cmd), "AT+CMGS=\"%s\"", number);
    send_cmd(cmd, 200);

    uart_write_bytes(s_uart, text, strlen(text));
    const char ctrlz = 0x1A;
    uart_write_bytes(s_uart, &ctrlz, 1);
    vTaskDelay(pdMS_TO_TICKS(5000));
    ESP_LOGI(TAG, "SMS sent to %s", number);
    return true;
}
