#pragma once
#include "core/hazard_detect.h"
#include "app_config.h"

void ble_svc_init(void);
void ble_svc_notify_hazard(const sc_hazard_t *hazard);
