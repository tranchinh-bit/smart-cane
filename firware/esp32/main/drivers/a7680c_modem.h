#pragma once
#include "driver/uart.h"
#include <stdbool.h>

void a7680c_modem_init(uart_port_t uart_num, int tx_pin, int rx_pin);
bool a7680c_modem_send_sms(const char *number, const char *text);
