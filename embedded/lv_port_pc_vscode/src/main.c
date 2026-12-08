
/**
 * LVGL Vehicle Dashboard Simulator
 */

#include "lvgl/lvgl.h"
#include "hal.h"
#include "dashboard.h"
#include "vehicle_data.h"
#include "sensor_simulator.h"
#include "navigation_data.h"

#ifdef _WIN32
#include <windows.h>
static void msleep(uint32_t ms) { Sleep(ms); }
#else
#include <unistd.h>
static void msleep(uint32_t ms) { usleep(ms * 1000); }
#endif

static void vehicle_update_timer(lv_timer_t *timer)
{
    (void)timer;

    vehicle_data_t new_data = sensor_simulator_read();

    vehicle_data_set(&new_data);

    dashboard_update();
}

int main(void)
{
    lv_init();

    hal_init(800, 480);

    vehicle_data_init();
    sensor_simulator_init();
    navigation_data_init();

    lv_lock();

    dashboard_create();

    /* Refresh simulated vehicle data every second. */
    lv_timer_create(vehicle_update_timer, 1000, NULL);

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
