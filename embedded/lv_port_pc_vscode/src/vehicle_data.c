
#include "vehicle_data.h"
#include <stddef.h>

static vehicle_data_t current_data;

void vehicle_data_init(void)
{
    current_data.battery_percent = 82;
    current_data.fuel_percent = 64;
    current_data.battery_voltage = 12.6f;
    current_data.fuel_range_km = 320;
}

void vehicle_data_set(const vehicle_data_t *data)
{
    if(data != NULL) {
        current_data = *data;
    }
}

vehicle_data_t vehicle_data_get(void)
{
    return current_data;
}
