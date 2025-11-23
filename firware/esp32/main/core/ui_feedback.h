#pragma once
#include "hazard_detect.h"
#include "app_config.h"
#include "nav_cue.h"

void ui_feedback_init(void);
void ui_feedback_on_sensor(const sc_sensor_snapshot_t *snap, const sc_hazard_t *hazard);
void ui_feedback_on_hazard(const sc_hazard_t *hazard);
void ui_feedback_on_nav_cue(sc_nav_cue_t cue);
