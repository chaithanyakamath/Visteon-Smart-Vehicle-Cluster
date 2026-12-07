
#ifndef VEHICLE_DATA_H
#define VEHICLE_DATA_H

typedef struct {
    int battery_percent;
    int fuel_percent;
    float battery_voltage;
    int fuel_range_km;
} vehicle_data_t;

void vehicle_data_init(void);
void vehicle_data_set(const vehicle_data_t *data);
vehicle_data_t vehicle_data_get(void);

#endif
