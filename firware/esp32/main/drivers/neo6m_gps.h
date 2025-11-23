#pragma once
#include "driver/uart.h"
#include <stdbool.h>

typedef struct {
    bool valid;
    double lat;
    double lon;
} gps_fix_t;

void neo6m_gps_init(uart_port_t uart_num, int tx_pin, int rx_pin);
void neo6m_gps_get_fix(gps_fix_t *fix);
