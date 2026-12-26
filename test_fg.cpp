#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <time.h>

static inline uint32_t blend_pixel_50_50(uint32_t a, uint32_t b) {
    return ((a & 0xFEFEFEFEu) >> 1) + ((b & 0xFEFEFEFEu) >> 1) + (a & b & 0x01010101u);
}

static void blend_frames_50_50(uint32_t *dst, const uint32_t *prev, const uint32_t *curr, size_t pixelCount) {
    for (size_t i = 0; i < pixelCount; i++) {
        dst[i] = blend_pixel_50_50(prev[i], curr[i]);
    }
}

int main() {
    const int width = 1920, height = 1080;
    const size_t pixels = (size_t)width * height;

    uint32_t *prev = (uint32_t*)malloc(pixels * 4);
    uint32_t *curr = (uint32_t*)malloc(pixels * 4);
    uint32_t *dst  = (uint32_t*)malloc(pixels * 4);

    // Örnek piksel değerleri doldur
    for (size_t i = 0; i < pixels; i++) {
        prev[i] = 0xFF204080u;
        curr[i] = 0xFF6080C0u;
    }

    struct timespec t1, t2;
    clock_gettime(CLOCK_MONOTONIC, &t1);
    for (int f = 0; f < 60; f++) {
        blend_frames_50_50(dst, prev, curr, pixels);
    }
    clock_gettime(CLOCK_MONOTONIC, &t2);

    double elapsed_ms = (t2.tv_sec - t1.tv_sec) * 1000.0 + (t2.tv_nsec - t1.tv_nsec) / 1e6;
    printf("60 adet 1080p kare harmanlandi!\n");
    printf("Toplam sure: %.2f ms (Kare basi: %.2f ms)\n", elapsed_ms, elapsed_ms / 60.0);
    printf("Ornek cikti pikseli: 0x%08X (Beklenen: 0xFF4060A0)\n", dst[0]);

    free(prev); free(curr); free(dst);
    return 0;
}
