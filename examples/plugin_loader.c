#include <stdio.h>
#include <stdlib.h>
#include <dlfcn.h>
#include <dirent.h>
#include <string.h>
#include "plugin_api.h"

#define MAX_PLUGINS 16

typedef struct {
    void *handle;
    PluginInfo *info;
} LoadedPlugin;

LoadedPlugin plugins[MAX_PLUGINS];
int num_loaded = 0;

int load_plugin(const char *path) {
    void *handle = dlopen(path, RTLD_LAZY);
    if (!handle) {
        fprintf(stderr, "dlopen(%s): %s\n", path, dlerror());
        return -1;
    }

    GetPluginInfoFunc get_info = (GetPluginInfoFunc)dlsym(handle, "get_plugin_info");
    if (!get_info) {
        fprintf(stderr, "dlsym: %s\n", dlerror());
        dlclose(handle);
        return -1;
    }

    PluginInfo *info = get_info();
    if (info->api_version != PLUGIN_API_VERSION) {
        fprintf(stderr, "Несумісна версія API: %d (очікувалось %d)\n",
                info->api_version, PLUGIN_API_VERSION);
        dlclose(handle);
        return -1;
    }

    info->init();
    plugins[num_loaded].handle = handle;
    plugins[num_loaded].info = info;
    num_loaded++;

    printf("Завантажено плагін: %s v%s — %s (%d функцій)\n",
           info->name, info->version, info->description, info->num_functions);
    return 0;
}

void load_all_plugins(const char *dir) {
    DIR *d = opendir(dir);
    if (!d) { perror("opendir"); return; }
    struct dirent *entry;
    while ((entry = readdir(d)) != NULL) {
        if (strstr(entry->d_name, "plugin_") && strstr(entry->d_name, ".so")) {
            char path[512];
            snprintf(path, sizeof(path), "%s/%s", dir, entry->d_name);
            load_plugin(path);
        }
    }
    closedir(d);
}

void list_functions(void) {
    printf("\nДоступні функції:\n");
    for (int p = 0; p < num_loaded; p++) {
        printf("  [%s]\n", plugins[p].info->name);
        for (int f = 0; f < plugins[p].info->num_functions; f++) {
            printf("    %s — %s\n",
                   plugins[p].info->functions[f].name,
                   plugins[p].info->functions[f].description);
        }
    }
}

double call_function(const char *name, double arg) {
    for (int p = 0; p < num_loaded; p++) {
        for (int f = 0; f < plugins[p].info->num_functions; f++) {
            if (strcmp(plugins[p].info->functions[f].name, name) == 0) {
                return plugins[p].info->functions[f].func(arg);
            }
        }
    }
    fprintf(stderr, "Функція '%s' не знайдена\n", name);
    return 0.0;
}

void unload_all_plugins(void) {
    for (int i = 0; i < num_loaded; i++) {
        plugins[i].info->cleanup();
        dlclose(plugins[i].handle);
    }
    num_loaded = 0;
}

int main(int argc, char *argv[]) {
    const char *plugin_dir = (argc > 1) ? argv[1] : "./build";
    printf("Сканування директорії плагінів: %s\n\n", plugin_dir);
    load_all_plugins(plugin_dir);

    if (num_loaded == 0) {
        printf("Плагіни не знайдено в %s. Спочатку скомпілюйте їх за допомогою Makefile.\n", plugin_dir);
        return 1;
    }

    list_functions();

    printf("\nВведіть 'назва_функції значення' (наприклад, sin 0.5) або 'quit':\n");
    char func_name[64];
    double value;
    while (printf("> "), scanf("%63s", func_name) == 1) {
        if (strcmp(func_name, "quit") == 0) break;
        if (scanf("%lf", &value) != 1) { 
            printf("Невірний формат введення. Треба: назва число\n"); 
            // Очищення буфера вводу в разі помилки
            while (getchar() != '\n');
            continue; 
        }
        double result = call_function(func_name, value);
        printf("  %s(%g) = %g\n", func_name, value, result);
    }

    unload_all_plugins();
    printf("Усі плагіни вивантажено. Бувай!\n");
    return 0;
}