#include <stdio.h>
#include <string.h>
#include "navigation_data.h"

static const navigation_data_t navigation_steps[] = {
    {"TURN LEFT", 100},
    {"TURN RIGHT", 250},
    {"STRAIGHT", 500},
    {"DESTINATION REACHED", 0}
};

static char current_instruction[32];
static int current_distance = 0;

static int current_step = 0;
static int update_counter = 0;

void navigation_data_init(void)
{
    current_step = 0;
    update_counter = 0;

    snprintf(current_instruction, sizeof(current_instruction),
             "%s", navigation_steps[0].instruction);

    current_distance = navigation_steps[0].distance_m;
}

void navigation_data_update(void)
{
    update_counter++;

    if(update_counter >= 5)
    {
        update_counter = 0;
        current_step++;

        if(current_step >= 4)
        {
            current_step = 0;
        }

        snprintf(current_instruction, sizeof(current_instruction),
                 "%s", navigation_steps[current_step].instruction);

        current_distance = navigation_steps[current_step].distance_m;
    }
}

void navigation_data_set(const char *instruction, int distance_m)
{
    if(instruction == NULL || distance_m < 0)
    {
        return;
    }

    snprintf(current_instruction, sizeof(current_instruction),
             "%s", instruction);

    current_distance = distance_m;
}

navigation_data_t navigation_data_get(void)
{
    navigation_data_t data;

    data.instruction = current_instruction;
    data.distance_m = current_distance;

    return data;
}