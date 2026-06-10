#include "plugin_api.h"
#include <math.h>

static int complex_init(void) { return 0; }
static void complex_cleanup(void) { }

// Модуль комплексного числа виду (x + xi)
static double comp_modulus(double x) { 
    return sqrt(x * x + x * x); 
}

// Аргумент комплексного числа виду (x + 1i)
static double comp_argument(double x) { 
    return atan2(1.0, x); 
}

// Абсолютне значення дійсного числа
static double comp_abs(double x) { 
    return fabs(x); 
}

// Гіперболічний синус
static double comp_sinh(double x) { 
    return sinh(x); 
}

// Гіперболічний косинус
static double comp_cosh(double x) { 
    return cosh(x); 
}

static PluginInfo plugin = {
    .name = "Complex Numbers & Hyperbolics",
    .version = "1.0.0",
    .description = "Робота з комплексними та гіперболічними представленнями",
    .api_version = PLUGIN_API_VERSION,
    .init = complex_init,
    .cleanup = complex_cleanup,
    .num_functions = 5,
    .functions = {
        {"c_mod",  "Модуль комплексного числа (x + xi)",       comp_modulus},
        {"c_arg",  "Аргумент комплексного числа (x + 1i)",      comp_argument},
        {"c_abs",  "Абсолютне значення числа",                  comp_abs},
        {"c_sinh", "Гіперболічний синус sinh(x)",               comp_sinh},
        {"c_cosh", "Гіперболічний косинус cosh(x)",              comp_cosh}
    }
};

PluginInfo *get_plugin_info(void) { return &plugin; }