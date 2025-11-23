#include "nav_cue.h"
#include "freertos/FreeRTOS.h"
#include "freertos/queue.h"
#include "app_config.h"

extern QueueHandle_t g_nav_queue;

void nav_cue_init(void) {}

void nav_cue_push(sc_nav_cue_t cue)
{
    if (g_nav_queue) {
        xQueueSend(g_nav_queue, &cue, 0);
    }
}
