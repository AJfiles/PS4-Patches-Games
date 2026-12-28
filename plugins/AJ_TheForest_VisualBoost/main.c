#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include <string.h>
#include <stdio.h>
#include <orbis/libkernel.h>
#include <orbis/Sysmodule.h>
#include "GoldHEN.h"

int sceSysUtilSendSystemNotificationWithText(int messageType, const char *message);

__attribute__((used)) const char *g_pluginName = "AJ_TheForest_VisualBoost";
__attribute__((used)) const char *g_pluginDesc = "AJ | Per-effect Post-FX toggles (MotionBlur, SSAO, Bloom, DoF) controlled via XML for The Forest (CUSA12398)";
__attribute__((used)) const char *g_pluginAuth = "AJ";
__attribute__((used)) uint32_t g_pluginVersion = 0x00000200;

#define FLAG_ALL_RVA    0x01163c0ULL
#define FLAG_MB_RVA     0x012bb60ULL
#define FLAG_SSAO_RVA   0x01580d0ULL
#define FLAG_BLOOM_RVA  0x015af00ULL
#define FLAG_DOF_RVA    0x0189c20ULL

enum fx_cat {
    CAT_MB = 0,
    CAT_SSAO = 1,
    CAT_BLOOM = 2,
    CAT_DOF = 3,
};

struct postfx_patch {
    const char *name;
    enum fx_cat cat;
    uint64_t rva;
    uint8_t expect[6];
    uint8_t patch[3];
    uint32_t patch_len;
};

static const struct postfx_patch g_patches[] = {
    { "MotionBlur::get_active",        CAT_MB,    0x1ccd0f0, {0x55,0x48,0x89,0xe5,0x41,0x57}, {0x31,0xc0,0xc3}, 3 },
    { "AmbientOcclusion::get_active",  CAT_SSAO,  0x1f1e570, {0x55,0x48,0x89,0xe5,0x53,0x50}, {0x31,0xc0,0xc3}, 3 },
    { "AmplifyOcclusion::OnEnable",    CAT_SSAO,  0x1bc1690, {0x55,0x48,0x89,0xe5,0x41,0x56}, {0xc3,0x00,0x00}, 1 },
    { "AmplifyOcclusion::OnPreRender", CAT_SSAO,  0x1bc2760, {0x55,0x48,0x89,0xe5,0x41,0x57}, {0xc3,0x00,0x00}, 1 },
    { "Bloom::get_active",             CAT_BLOOM, 0x1f20700, {0x55,0x48,0x89,0xe5,0x53,0x50}, {0x31,0xc0,0xc3}, 3 },
    { "DepthOfField::get_active",      CAT_DOF,   0x1f2a0d0, {0x55,0x48,0x89,0xe5,0x53,0x50}, {0x31,0xc0,0xc3}, 3 },
    { "DoFDeprecated::CheckResources", CAT_DOF,   0x1fd3df0, {0x55,0x48,0x89,0xe5,0x41,0x57}, {0x31,0xc0,0xc3}, 3 },
};

static uint64_t find_module_base(const char *target_name) {
    OrbisKernelModule handles[128];
    size_t num = 0;
    if (sceKernelGetModuleList(handles, 128, &num) != 0)
        return 0;

    for (size_t i = 0; i < num; i++) {
        OrbisKernelModuleInfo info;
        memset(&info, 0, sizeof(info));
        info.size = sizeof(info);
        if (sceKernelGetModuleInfo(handles[i], &info) == 0) {
            if (strstr(info.name, target_name) != NULL && info.segmentCount > 0) {
                return (uint64_t)info.segmentInfo[0].address;
            }
        }
    }
    return 0;
}

static int read_mem(uint64_t addr, void *buf, uint64_t len) {
    struct proc_rw rw;
    rw.address = addr;
    rw.data = buf;
    rw.length = len;
    rw.write_flags = 0;
    return sys_sdk_proc_rw(&rw);
}

static int write_mem(uint64_t addr, const void *buf, uint64_t len) {
    struct proc_rw rw;
    rw.address = addr;
    rw.data = (void *)buf;
    rw.length = len;
    rw.write_flags = 1;
    return sys_sdk_proc_rw(&rw);
}

static uint8_t read_flag(uint64_t eboot_base, uint64_t rva) {
    uint8_t val = 0;
    if (read_mem(eboot_base + rva, &val, 1) != 0)
        return 0;
    return val;
}

static void *worker_thread(void *arg) {
    (void)arg;
    struct proc_info pi;
    memset(&pi, 0, sizeof(pi));
    if (sys_sdk_proc_info(&pi) != 0)
        return NULL;
    if (strncmp(pi.titleid, "CUSA12398", 9) != 0)
        return NULL;

    uint64_t prx_base = 0;
    for (int attempt = 0; attempt < 150; attempt++) {
        prx_base = find_module_base("Il2CppUserAssemblies.prx");
        if (prx_base != 0)
            break;
        sceKernelUsleep(200000);
    }
    if (prx_base == 0)
        return NULL;

    uint64_t eboot_base = find_module_base("eboot.bin");
    if (eboot_base == 0)
        eboot_base = pi.base_address;

    // Allow game_patch XML writes on eboot.bin to settle
    sceKernelUsleep(800000);

    bool all_on = (read_flag(eboot_base, FLAG_ALL_RVA) == 0x01);
    bool want[4];
    want[CAT_MB]    = all_on || (read_flag(eboot_base, FLAG_MB_RVA) == 0x01);
    want[CAT_SSAO]  = all_on || (read_flag(eboot_base, FLAG_SSAO_RVA) == 0x01);
    want[CAT_BLOOM] = all_on || (read_flag(eboot_base, FLAG_BLOOM_RVA) == 0x01);
    want[CAT_DOF]   = all_on || (read_flag(eboot_base, FLAG_DOF_RVA) == 0x01);

    int applied = 0;
    int selected = 0;
    int total = (int)(sizeof(g_patches) / sizeof(g_patches[0]));
    for (int i = 0; i < total; i++) {
        if (!want[g_patches[i].cat])
            continue;
        selected++;
        uint64_t addr = prx_base + g_patches[i].rva;
        uint8_t cur[6] = {0};
        if (read_mem(addr, cur, 6) == 0 && memcmp(cur, g_patches[i].expect, 6) == 0) {
            if (write_mem(addr, g_patches[i].patch, g_patches[i].patch_len) == 0) {
                applied++;
            }
        }
    }

    char msg[128];
    if (selected == 0) {
        snprintf(msg, sizeof(msg), "AJ | VisualBoost Ready (0 Post-FX selected in XML)");
    } else {
        snprintf(msg, sizeof(msg), "AJ | The Forest VisualBoost: %d/%d Post-FX OFF", applied, selected);
    }
    sceSysUtilSendSystemNotificationWithText(222, msg);
    return NULL;
}

int32_t module_start(size_t argc, const void *args) {
    (void)argc;
    (void)args;
    OrbisPthread thr;
    if (scePthreadCreate(&thr, NULL, worker_thread, NULL, "aj_tf_vboost") == 0) {
        scePthreadDetach(thr);
    }
    return 0;
}

int32_t module_stop(size_t argc, const void *args) {
    (void)argc;
    (void)args;
    return 0;
}
