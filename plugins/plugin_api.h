#ifndef PLUGIN_API_H
#define PLUGIN_API_H

#define PLUGIN_API_VERSION 1

typedef struct {
    const char *name;
    const char *version;
    const char *description;
    int api_version;
    int (*init)(void);
    void (*cleanup)(void);
    int num_functions;
    struct {
        const char *name;
        const char *description;
        double (*func)(double);
    } functions[];
} PluginInfo;

typedef PluginInfo *(*GetPluginInfoFunc)(void);

#endif