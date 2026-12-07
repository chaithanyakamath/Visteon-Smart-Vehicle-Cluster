
#include "sensor_simulator.h"

static int battery_level = 82;
static int fuel_level = 64;

void sensor_simulator_init(void)
{
    battery_level = 82;
    fuel_level = 64;
}

vehicle_data_t sensor_simulator_read(void)
{
    vehicle_data_t data;

    battery_level--;

    if(battery_level < 20) {
        battery_level = 82;
    }

    fuel_level--;

    if(fuel_level < 15) {
        fuel_level = 64;
    }

    data.battery_percent = battery_level;
    data.fuel_percent = fuel_level;

    data.battery_voltage =
        11.0f + (battery_level * 0.018f);

    data.fuel_range_km = fuel_level * 5;

    return data;
}
