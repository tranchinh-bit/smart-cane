#pragma once
#include <stdint.h>

// Loop timing
#define SC_SENSOR_TICK_MS            40      // 25 Hz
#define SC_FUSION_TICK_MS            40
#define SC_BATT_REPORT_INTERVAL_MS   10000   // 10s

// GPIO mapping (update theo PCB của bạn)
#define GPIO_SOS_BTN       5
#define GPIO_JSN_TRIG      18
#define GPIO_JSN_ECHO      19
#define GPIO_AUDIO_PWM     21
#define GPIO_DRV2605_EN    23

// I2C
#define I2C_PORT           I2C_NUM_0
#define I2C_SDA            8
#define I2C_SCL            9

// UART
#define GPS_UART_NUM       UART_NUM_1
#define GPS_TX_PIN         17
#define GPS_RX_PIN         16

#define MODEM_UART_NUM     UART_NUM_2
#define MODEM_TX_PIN       12
#define MODEM_RX_PIN       13

// Battery ADC
#define BATT_ADC_CHANNEL   ADC_CHANNEL_6  // ví dụ GPIO34

// Hazard types
typedef enum {
    HAZARD_NONE       = 0,
    HAZARD_STEP_DOWN  = 1,
    HAZARD_STEP_UP    = 2,
    HAZARD_OBST_FRONT = 3,
    HAZARD_OBST_SIDE  = 4
} sc_hazard_type_t;

// Navigation cue types
typedef enum {
    NAV_NONE        = 0,
    NAV_TURN_LEFT   = 1,
    NAV_TURN_RIGHT  = 2,
    NAV_GO_STRAIGHT = 3,
    NAV_STOP        = 4
} sc_nav_cue_t;

// Sensor snapshot struct
typedef struct {
    float tof_m;
    float ultra_m;
    float pitch_deg;
    float roll_deg;
    float yaw_deg;
    float batt_v;
} sc_sensor_snapshot_t;
