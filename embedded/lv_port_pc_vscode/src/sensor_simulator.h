
#ifndef SENSOR_SIMULATOR_H
#define SENSOR_SIMULATOR_H

#include "vehicle_data.h"

void sensor_simulator_init(void);
vehicle_data_t sensor_simulator_read(void);

#endif
