
#include "lvgl/lvgl.h"
#include "dashboard.h"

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

static int battery_level = 82;
static int fuel_level = 64;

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

/* Runs every second and updates simulated vehicle values. */
static void update_vehicle_data(lv_timer_t *timer)
{
    (void)timer;

    battery_level--;

    if(battery_level < 20) {
        battery_level = 82;
    }

    fuel_level--;

    if(fuel_level < 15) {
        fuel_level = 64;
    }

    int voltage = 11 + (battery_level * 18) / 100;
    int range = fuel_level * 5;

    lv_bar_set_value(battery_bar, battery_level, LV_ANIM_ON);
    lv_bar_set_value(fuel_bar, fuel_level, LV_ANIM_ON);

    lv_label_set_text_fmt(battery_value, "%d%%", battery_level);
    lv_label_set_text_fmt(battery_voltage, "Voltage: %d.%d V",
                          voltage, battery_level % 10);

    lv_label_set_text_fmt(fuel_value, "%d%%", fuel_level);
    lv_label_set_text_fmt(fuel_range, "Range: %d km", range);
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
                               COLOR_GREEN, battery_level);

    battery_voltage = create_label(battery, "Voltage: 12.6 V",
                                   15, 105, 14, COLOR_WHITE);

    /* Fuel panel */
    lv_obj_t *fuel = create_panel(screen, 275, 95, 230, 145);

    create_label(fuel, "FUEL LEVEL", 15, 12, 14, COLOR_MUTED);

    fuel_value = create_label(fuel, "64%",
                              15, 42, 24, COLOR_ORANGE);

    fuel_bar = create_gauge(fuel, 15, 82, 165,
                            COLOR_ORANGE, fuel_level);

    fuel_range = create_label(fuel, "Range: 320 km",
                              15, 105, 14, COLOR_WHITE);

    /* Vehicle status panel */
    lv_obj_t *vehicle = create_panel(screen, 525, 95, 250, 145);

    create_label(vehicle, "VEHICLE STATUS", 15, 12, 14, COLOR_MUTED);
    create_label(vehicle, "SYSTEM NORMAL", 15, 48, 24, COLOR_GREEN);
    create_label(vehicle, "All systems operational",
                 15, 92, 14, COLOR_WHITE);

    /* Navigation panel */
    lv_obj_t *navigation = create_panel(screen, 25, 265, 750, 155);

    create_label(navigation, "NAVIGATION", 18, 12, 14, COLOR_MUTED);
    create_label(navigation, "TURN LEFT", 18, 48, 24, COLOR_CYAN);
    create_label(navigation, "100 m", 18, 88, 24, COLOR_WHITE);

    create_label(navigation, "Navigation data is simulated",
                 450, 55, 14, COLOR_MUTED);

    /* Footer */
    create_label(screen, "VEHICLE CONNECTIVITY: ACTIVE",
                 25, 445, 14, COLOR_GREEN);

    create_label(screen, "SIMULATION MODE",
                 630, 445, 14, COLOR_MUTED);

    /* Update values every 1000 milliseconds. */
    lv_timer_create(update_vehicle_data, 1000, NULL);
}
