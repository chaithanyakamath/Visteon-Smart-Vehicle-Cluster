#ifndef NAVIGATION_DATA_H
#define NAVIGATION_DATA_H

typedef struct {
    const char *instruction;
    int distance_m;
} navigation_data_t;

void navigation_data_init(void);
void navigation_data_update(void);
navigation_data_t navigation_data_get(void);

/* Accept navigation data from an external source */
void navigation_data_set(const char *instruction, int distance_m);

#endif