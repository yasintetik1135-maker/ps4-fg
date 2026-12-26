#include <stdint.h>
#include <stddef.h>
#include <GoldHEN/Common.h>
#include <GoldHEN/GoldHEN.h>
#include <GoldHEN/Detour.h>

typedef int32_t (*sceVideoOutSubmitFlip_t)(int32_t handle, int32_t bufferIndex, uint32_t flipMode, int64_t flipArg);
static sceVideoOutSubmitFlip_t orig_sceVideoOutSubmitFlip = nullptr;
static Detour g_flipHook;

struct GameProfile {
    int enabled;       // 1 = aktif, 0 = kapalı
    int multiplier;    // 2x, 3x, 4x
    int flowScale;     // %10 - %100
};

// Varsayılan ayarlar (uygulama hiç açılmasa bile çalışır)
static GameProfile g_profile = { 1, 2, 35 };

static uint64_t g_frameCount = 0;
static uint32_t *g_prevFrame = nullptr;
static uint32_t *g_blendFrame = nullptr;
static size_t g_framePixels = 0;

// Basit 50/50 piksel harmanlama (CPU iskeleti)
static inline uint32_t blend_pixel_50_50(uint32_t a, uint32_t b) {
    return ((a & 0xFEFEFEFEu) >> 1) + ((b & 0xFEFEFEFEu) >> 1) + (a & b & 0x01010101u);
}

static void blend_frames_50_50(uint32_t *dst, const uint32_t *prev, const uint32_t *curr, size_t pixelCount) {
    for (size_t i = 0; i < pixelCount; i++) {
        dst[i] = blend_pixel_50_50(prev[i], curr[i]);
    }
}

int32_t hook_sceVideoOutSubmitFlip(int32_t handle, int32_t bufferIndex, uint32_t flipMode, int64_t flipArg) {
    g_frameCount++;

    if (g_profile.enabled && g_prevFrame != nullptr && g_blendFrame != nullptr && g_framePixels > 0) {
        blend_frames_50_50(g_blendFrame, g_prevFrame, g_prevFrame, g_framePixels);
    }

    return orig_sceVideoOutSubmitFlip(handle, bufferIndex, flipMode, flipArg);
}

extern "C" int32_t module_start(size_t argc, const void *argv) {
    if (!g_profile.enabled) {
        return 0;
    }

    int32_t libVideoOut = 0;
    int32_t ret = sys_dynlib_load_prx("libSceVideoOut.sprx", &libVideoOut);
    if (ret == 0 && libVideoOut > 0) {
        void *addr = nullptr;
        if (sys_dynlib_dlsym(libVideoOut, "sceVideoOutSubmitFlip", &addr) == 0 && addr != nullptr) {
            Detour_Construct(&g_flipHook, DetourMode_x64);
            orig_sceVideoOutSubmitFlip = (sceVideoOutSubmitFlip_t)Detour_DetourFunction(
                &g_flipHook,
                (uint64_t)addr,
                (void*)hook_sceVideoOutSubmitFlip
            );
        }
    }
    return 0;
}

extern "C" int32_t module_stop(size_t argc, const void *argv) {
    Detour_Destroy(&g_flipHook);
    return 0;
}
