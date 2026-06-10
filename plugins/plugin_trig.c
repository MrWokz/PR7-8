#include "plugin_api.h"
#include <math.h>

// Визначимо M_PI, якщо його немає в math.h
#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

static int trig_init(void) { return 0; }
static void trig_cleanup(void) { }

static double my_sin(double x) { return sin(x); }
static double my_cos(double x) { return cos(x); }
static double my_tan(double x) { return tan(x); }
static double deg_to_rad(double deg) { return deg * M_PI / 180.0; }
static double rad_to_deg(double rad) { return rad * 180.0 / M_PI; }

static PluginInfo plugin = {
    .name = "Trigonometry",
    .version = "1.0.0",
    .description = "Тригонометричні функції та конвертація кутів",
    .api_version = PLUGIN_API_VERSION,
    .init = trig_init,
    .cleanup = trig_cleanup,
    .num_functions = 5,
    .functions = {
        {"sin",        "Синус (радіани)",                my_sin},
        {"cos",        "Косинус (радіани)",               my_cos},
        {"tan",        "Тангенс (радіани)",               my_tan},
        {"deg_to_rad", "Градуси -> радіани",            deg_to_rad},
        {"rad_to_deg", "Радіани -> градуси",            rad_to_deg}
    }
};

PluginInfo *get_plugin_info(void) { return &plugin; }