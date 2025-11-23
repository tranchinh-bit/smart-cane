#include "ui_feedback.h"
#include "drivers/drv2605l_haptic.h"
#include "drivers/audio_out.h"

void ui_feedback_init(void) {}

void ui_feedback_on_sensor(const sc_sensor_snapshot_t *snap, const sc_hazard_t *hazard)
{
    (void)snap;
    (void)hazard;
    // Future: implement subtle battery warnings etc.
}

void ui_feedback_on_hazard(const sc_hazard_t *hazard)
{
    switch (hazard->type) {
    case HAZARD_OBST_FRONT:
        drv2605l_play_pattern(1);
        audio_out_beep(2200, 100);
        break;
    case HAZARD_STEP_DOWN:
        drv2605l_play_pattern(2);
        audio_out_beep(1500, 200);
        vTaskDelay(pdMS_TO_TICKS(50));
        audio_out_beep(1500, 200);
        break;
    case HAZARD_STEP_UP:
        drv2605l_play_pattern(3);
        audio_out_beep(2500, 300);
        break;
    default:
        break;
    }
}

void ui_feedback_on_nav_cue(sc_nav_cue_t cue)
{
    switch (cue) {
    case NAV_TURN_LEFT:
        drv2605l_play_pattern(10);
        audio_out_beep(1800, 100);
        break;
    case NAV_TURN_RIGHT:
        drv2605l_play_pattern(11);
        audio_out_beep(2000, 100);
        break;
    case NAV_GO_STRAIGHT:
        drv2605l_play_pattern(12);
        break;
    case NAV_STOP:
        drv2605l_play_pattern(13);
        audio_out_beep(1000, 400);
        break;
    default:
        break;
    }
}
