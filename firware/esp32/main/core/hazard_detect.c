#include "hazard_detect.h"
#include <math.h>

void hazard_detect_init(void) {}

void hazard_detect_run(const sc_sensor_snapshot_t *s, sc_hazard_t *out)
{
    out->type = HAZARD_NONE;
    out->distance_m = 0.0f;

    float d = s->tof_m > 0 ? s->tof_m : s->ultra_m;

    if (d > 0 && d < 0.6f) {
        out->type = HAZARD_OBST_FRONT;
        out->distance_m = d;
        return;
    }

    // Very rough step down detection: pitch giảm đột ngột + khoảng cách tăng nhanh
    if (s->pitch_deg < -15.0f && d > 0.8f) {
        out->type = HAZARD_STEP_DOWN;
        out->distance_m = d;
        return;
    }

    if (s->pitch_deg > 15.0f && d < 0.4f) {
        out->type = HAZARD_STEP_UP;
        out->distance_m = d;
        return;
    }
}
