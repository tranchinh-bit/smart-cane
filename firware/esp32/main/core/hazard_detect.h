#pragma once
#include "app_config.h"

typedef struct {
    sc_hazard_type_t type;
    float distance_m;
} sc_hazard_t;

void hazard_detect_init(void);
void hazard_detect_run(const sc_sensor_snapshot_t *snap, sc_hazard_t *out);
