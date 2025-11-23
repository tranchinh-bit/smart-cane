#pragma once
#include "app_config.h"

void nav_cue_init(void);
// gọi từ BLE layer khi app gửi cue
void nav_cue_push(sc_nav_cue_t cue);
