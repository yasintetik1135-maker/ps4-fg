#include <stdint.h>
#include <stddef.h>
#include "embedded_prx.h"

#define GOLDHEN_PLUGIN_PATH "/data/GoldHEN/plugins/ps4_fg.prx"

#define O_WRONLY 0x0001
#define O_CREAT  0x0200
#define O_TRUNC  0x0400

extern "C" {
    int sceKernelOpen(const char *path, int flags, uint16_t mode);
    int64_t sceKernelWrite(int fd, const void *buf, size_t nbytes);
    int sceKernelClose(int fd);
    void _exit(int status) __attribute__((noreturn));
}

static int install_embedded_prx(void) {
    int fd = sceKernelOpen(GOLDHEN_PLUGIN_PATH, O_WRONLY | O_CREAT | O_TRUNC, 0777);
    if (fd < 0) return -1;
    int64_t written = sceKernelWrite(fd, g_ps4_fg_prx_data, g_ps4_fg_prx_size);
    sceKernelClose(fd);
    return (written == (int64_t)g_ps4_fg_prx_size) ? 0 : -2;
}

extern "C" void _start(void) {
    install_embedded_prx();
    _exit(0);
}
