#include "neo6m_gps.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_log.h"
#include <string.h>
#include <stdlib.h>

static const char *TAG = "GPS";
static uart_port_t s_uart = UART_NUM_1;

static void gps_task(void *arg);
static gps_fix_t s_last_fix;

void neo6m_gps_init(uart_port_t uart_num, int tx_pin, int rx_pin)
{
    s_uart = uart_num;
    uart_config_t cfg = {
        .baud_rate = 9600,
        .data_bits = UART_DATA_8_BITS,
        .parity    = UART_PARITY_DISABLE,
        .stop_bits = UART_STOP_BITS_1,
        .flow_ctrl = UART_HW_FLOWCTRL_DISABLE,
    };
    uart_param_config(s_uart, &cfg);
    uart_set_pin(s_uart, tx_pin, rx_pin, UART_PIN_NO_CHANGE, UART_PIN_NO_CHANGE);
    uart_driver_install(s_uart, 2048, 0, 0, NULL, 0);

    xTaskCreate(gps_task, "gps_task", 4096, NULL, 4, NULL);
}

static double nmea_to_deg(const char *val, const char *dir)
{
    if (!val || !dir || !*val) return 0.0;
    double v = atof(val);
    int deg = (int)(v / 100);
    double min = v - deg * 100;
    double d = deg + min / 60.0;
    if (*dir == 'S' || *dir == 'W') d = -d;
    return d;
}

static void parse_nmea(char *line)
{
    if (strncmp(line, "$GPRMC", 6) != 0 && strncmp(line, "$GNRMC", 6) != 0)
        return;

    // $GPRMC,hhmmss,A,lat,N,lon,E,...
    char *tok;
    int idx = 0;
    char *saveptr;
    char *lat = NULL, *lat_dir = NULL, *lon = NULL, *lon_dir = NULL;
    char status = 'V';

    for (tok = strtok_r(line, ",", &saveptr);
         tok;
         tok = strtok_r(NULL, ",", &saveptr), idx++)
    {
        switch (idx) {
        case 2: status = tok[0]; break;
        case 3: lat = tok; break;
        case 4: lat_dir = tok; break;
        case 5: lon = tok; break;
        case 6: lon_dir = tok; break;
        default: break;
        }
    }

    if (status != 'A') {
        s_last_fix.valid = false;
        return;
    }

    s_last_fix.valid = true;
    s_last_fix.lat = nmea_to_deg(lat, lat_dir);
    s_last_fix.lon = nmea_to_deg(lon, lon_dir);
}

static void gps_task(void *arg)
{
    uint8_t buf[256];
    char line[256];
    size_t pos = 0;

    while (1) {
        int len = uart_read_bytes(s_uart, buf, sizeof(buf), pdMS_TO_TICKS(500));
        if (len > 0) {
            for (int i = 0; i < len; ++i) {
                char c = buf[i];
                if (c == '\n') {
                    line[pos] = 0;
                    parse_nmea(line);
                    pos = 0;
                } else if (pos < sizeof(line) - 1) {
                    line[pos++] = c;
                }
            }
        }
    }
}

void neo6m_gps_get_fix(gps_fix_t *fix)
{
    if (!fix) return;
    *fix = s_last_fix;
}
