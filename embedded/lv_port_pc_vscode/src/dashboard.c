#include "lvgl/lvgl.h"
#include "dashboard.h"
#include "vehicle_data.h"
#include "navigation_data.h"

static lv_obj_t *vehicle_status_label;
static lv_obj_t *vehicle_message_label;

static lv_obj_t *navigation_direction_label;
static lv_obj_t *navigation_distance_label;


#define COLOR_BG       0x07111F
#define COLOR_PANEL    0x101F32
#define COLOR_CYAN     0x00D9FF
#define COLOR_WHITE    0xFFFFFF
#define COLOR_MUTED    0x8FA6BD
#define COLOR_GREEN    0x31D69A
#define COLOR_ORANGE   0xFFB547

static lv_obj_t *battery_bar;
static lv_obj_t *fuel_bar;

static lv_obj_t *battery_value;
static lv_obj_t *battery_voltage;
static lv_obj_t *fuel_value;
static lv_obj_t *fuel_range;

static lv_obj_t *create_panel(lv_obj_t *parent,
                              int x, int y, int width, int height)
{
    lv_obj_t *panel = lv_obj_create(parent);

    lv_obj_set_size(panel, width, height);
    lv_obj_set_pos(panel, x, y);

    lv_obj_set_style_bg_color(panel, lv_color_hex(COLOR_PANEL), 0);
    lv_obj_set_style_bg_opa(panel, LV_OPA_COVER, 0);
    lv_obj_set_style_border_width(panel, 1, 0);
    lv_obj_set_style_border_color(panel, lv_color_hex(0x263B52), 0);
    lv_obj_set_style_radius(panel, 16, 0);
    lv_obj_set_style_pad_all(panel, 16, 0);

    return panel;
}

static lv_obj_t *create_label(lv_obj_t *parent,
                              const char *text,
                              int x, int y,
                              int size,
                              uint32_t color)
{
    lv_obj_t *label = lv_label_create(parent);

    lv_label_set_text(label, text);
    lv_obj_set_pos(label, x, y);

    if(size == 24) {
        lv_obj_set_style_text_font(label, &lv_font_montserrat_24, 0);
    } else {
        lv_obj_set_style_text_font(label, &lv_font_montserrat_14, 0);
    }

    lv_obj_set_style_text_color(label, lv_color_hex(color), 0);

    return label;
}

static lv_obj_t *create_gauge(lv_obj_t *parent,
                              int x, int y,
                              int width,
                              uint32_t color,
                              int initial_value)
{
    lv_obj_t *bar = lv_bar_create(parent);

    lv_obj_set_size(bar, width, 14);
    lv_obj_set_pos(bar, x, y);

    lv_bar_set_range(bar, 0, 100);
    lv_bar_set_value(bar, initial_value, LV_ANIM_OFF);

    lv_obj_set_style_bg_color(bar, lv_color_hex(0x263B52),
                              LV_PART_MAIN);
    lv_obj_set_style_bg_opa(bar, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_radius(bar, 7, LV_PART_MAIN);

    lv_obj_set_style_bg_color(bar, lv_color_hex(color),
                              LV_PART_INDICATOR);
    lv_obj_set_style_bg_opa(bar, LV_OPA_COVER, LV_PART_INDICATOR);
    lv_obj_set_style_radius(bar, 7, LV_PART_INDICATOR);

    return bar;
}

void dashboard_update(void)
{
    vehicle_data_t data = vehicle_data_get();
        /* Vehicle warning system */
    if (data.battery_percent < 30 && data.fuel_percent < 20)
    {
        lv_label_set_text(vehicle_status_label, "WARNING");
        lv_label_set_text(vehicle_message_label, "Check battery and fuel");

        lv_obj_set_style_text_color(
            vehicle_status_label, lv_color_hex(0xFF3333), 0
        );
    }
    else if (data.battery_percent < 30)
    {
        lv_label_set_text(vehicle_status_label, "LOW BATTERY");
        lv_label_set_text(vehicle_message_label, "Check battery level");

        lv_obj_set_style_text_color(
            vehicle_status_label, lv_color_hex(0xFF3333), 0
        );
    }
    else if (data.fuel_percent < 20)
    {
        lv_label_set_text(vehicle_status_label, "LOW FUEL");
        lv_label_set_text(vehicle_message_label, "Refuel soon");

        lv_obj_set_style_text_color(
            vehicle_status_label, lv_color_hex(0xFFAA00), 0
        );
    }
    else
    {
        lv_label_set_text(vehicle_status_label, "SYSTEM NORMAL");
        lv_label_set_text(vehicle_message_label, "All systems operational");

        lv_obj_set_style_text_color(
            vehicle_status_label, lv_color_hex(0x00DD88), 0
        );
    }

    lv_bar_set_value(battery_bar, data.battery_percent, LV_ANIM_ON);
    lv_bar_set_value(fuel_bar, data.fuel_percent, LV_ANIM_ON);

    lv_label_set_text_fmt(battery_value, "%d%%",
                          data.battery_percent);

    lv_label_set_text_fmt(battery_voltage, "Voltage: %.1f V",
                          data.battery_voltage);

    lv_label_set_text_fmt(fuel_value, "%d%%",
                          data.fuel_percent);

    lv_label_set_text_fmt(fuel_range, "Range: %d km",
                          data.fuel_range_km);


/* Get navigation data from navigation module */
navigation_data_update();

navigation_data_t nav = navigation_data_get();

lv_label_set_text(
    navigation_direction_label,
    nav.instruction
);

lv_label_set_text_fmt(
    navigation_distance_label,
    "%d m",
    nav.distance_m
);
}

void dashboard_create(void)
{
    lv_obj_t *screen = lv_screen_active();

    lv_obj_clean(screen);

    lv_obj_set_style_bg_color(screen, lv_color_hex(COLOR_BG), 0);
    lv_obj_set_style_bg_opa(screen, LV_OPA_COVER, 0);

    /* Header */
    create_label(screen, "DRIVE SYNC", 25, 18, 24, COLOR_CYAN);
    create_label(screen, "SMART CONNECTED VEHICLE CLUSTER",
                 25, 52, 14, COLOR_MUTED);
    create_label(screen, "BLE: CONNECTED",
                 625, 25, 14, COLOR_GREEN);

    /* Battery panel */
    lv_obj_t *battery = create_panel(screen, 25, 95, 230, 145);

    create_label(battery, "BATTERY", 15, 12, 14, COLOR_MUTED);

    battery_value = create_label(battery, "82%",
                                 15, 42, 24, COLOR_GREEN);

    battery_bar = create_gauge(battery, 15, 82, 165,
                               COLOR_GREEN, 82);

    battery_voltage = create_label(battery, "Voltage: 12.5 V",
                                   15, 105, 14, COLOR_WHITE);

    /* Fuel panel */
    lv_obj_t *fuel = create_panel(screen, 275, 95, 230, 145);

    create_label(fuel, "FUEL LEVEL", 15, 12, 14, COLOR_MUTED);

    fuel_value = create_label(fuel, "64%",
                              15, 42, 24, COLOR_ORANGE);

    fuel_bar = create_gauge(fuel, 15, 82, 165,
                            COLOR_ORANGE, 64);

    fuel_range = create_label(fuel, "Range: 320 km",
                              15, 105, 14, COLOR_WHITE);

    /* Vehicle status panel */
    lv_obj_t *vehicle = create_panel(screen, 525, 95, 250, 145);

    create_label(vehicle, "VEHICLE STATUS", 15, 12, 14, COLOR_MUTED);

    vehicle_status_label = create_label(
        vehicle, "SYSTEM NORMAL", 15, 48, 24, COLOR_GREEN
    );

    vehicle_message_label = create_label(
        vehicle, "All systems operational", 15, 92, 14, COLOR_WHITE
    );

    /* Navigation panel */
    lv_obj_t *navigation = create_panel(screen, 25, 265, 750, 155);

    create_label(navigation, "NAVIGATION", 18, 12, 14, COLOR_MUTED);
    navigation_direction_label = create_label(
    navigation, "TURN LEFT", 15, 48, 24, COLOR_WHITE
);

    navigation_distance_label = create_label(
        navigation, "100 m", 15, 92, 20, COLOR_CYAN
    );

    create_label(navigation, "Navigation data is simulated",
                 450, 55, 14, COLOR_MUTED);

    /* Footer */
    create_label(screen, "VEHICLE CONNECTIVITY: ACTIVE",
                 25, 445, 14, COLOR_GREEN);

    create_label(screen, "SIMULATION MODE",
                 630, 445, 14, COLOR_MUTED);

    dashboard_update();
}
