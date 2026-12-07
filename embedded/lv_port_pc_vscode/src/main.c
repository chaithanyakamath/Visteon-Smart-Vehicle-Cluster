/**
 * LVGL Vehicle Dashboard Simulator
 */

#include "lvgl/lvgl.h"
#include "hal.h"
#include "dashboard.h"

#ifdef _WIN32
#include <windows.h>
static void msleep(uint32_t ms) { Sleep(ms); }
#else
#include <unistd.h>
static void msleep(uint32_t ms) { usleep(ms * 1000); }
#endif

int main(void)
{
    lv_init();

    hal_init(800, 480);

    lv_lock();

    dashboard_create();

    lv_unlock();

    while(1) {
        uint32_t idle_ms = lv_timer_handler();

        if(idle_ms == LV_NO_TIMER_READY) {
            idle_ms = LV_DEF_REFR_PERIOD;
        }

        msleep(idle_ms);
    }

    return 0;
}