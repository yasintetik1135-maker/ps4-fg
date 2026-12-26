#include <stdint.h>
#include <stddef.h>
#include "embedded_prx.h"

#define GOLDHEN_PLUGIN_PATH "/data/GoldHEN/plugins/ps4_fg.prx"

#define O_WRONLY 0x0001
#define O_CREAT  0x0200
#define O_TRUNC  0x0400

// FreeBSD / PS4 doğrudan syscall sarmalayıcıları
static inline long ps4_syscall3(long num, long a1, long a2, long a3) {
    long ret;
    __asm__ volatile (
        "syscall"
        : "=a"(ret)
        : "a"(num), "D"(a1), "S"(a2), "d"(a3)
        : "rcx", "r11", "memory"
    );
    return ret;
}

static inline int ps4_open(const char *path, int flags, int mode) {
    return (int)ps4_syscall3(5, (long)path, (long)flags, (long)mode);
}

static inline long ps4_write(int fd, const void *buf, size_t count) {
    return ps4_syscall3(4, (long)fd, (long)buf, (long)count);
}

static inline int ps4_close(int fd) {
    return (int)ps4_syscall3(6, (long)fd, 0, 0);
}

static inline void ps4_exit(int code) {
    ps4_syscall3(1, (long)code, 0, 0);
}

static int install_embedded_prx(void) {
    int fd = ps4_open(GOLDHEN_PLUGIN_PATH, O_WRONLY | O_CREAT | O_TRUNC, 0777);
    if (fd < 0) return -1;
    long written = ps4_write(fd, g_ps4_fg_prx_data, g_ps4_fg_prx_size);
    ps4_close(fd);
    return (written == (long)g_ps4_fg_prx_size) ? 0 : -2;
}

extern "C" void _start(void) {
    install_embedded_prx();
    ps4_exit(0);
}
