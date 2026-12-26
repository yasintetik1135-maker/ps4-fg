#include <stddef.h>
#include <stdint.h>

static int g_errno = 0;
int *__error(void) { return &g_errno; }

void *malloc(size_t size) { (void)size; return NULL; }

int memcmp(const void *s1, const void *s2, size_t n) {
    const unsigned char *a = (const unsigned char*)s1;
    const unsigned char *b = (const unsigned char*)s2;
    for (size_t i = 0; i < n; i++) {
        if (a[i] != b[i]) return a[i] - b[i];
    }
    return 0;
}

void *memcpy(void *dst, const void *src, size_t n) {
    unsigned char *d = (unsigned char*)dst;
    const unsigned char *s = (const unsigned char*)src;
    for (size_t i = 0; i < n; i++) d[i] = s[i];
    return dst;
}

void *memset(void *s, int c, size_t n) {
    unsigned char *p = (unsigned char*)s;
    for (size_t i = 0; i < n; i++) p[i] = (unsigned char)c;
    return s;
}

int32_t sceKernelMmap(void *addr, size_t len, int32_t prot, int32_t flags, int32_t fd, int64_t offset, void **res) {
    (void)addr; (void)len; (void)prot; (void)flags; (void)fd; (void)offset; (void)res;
    return 0;
}

int32_t sceKernelMprotect(const void *addr, size_t len, int32_t prot) {
    (void)addr; (void)len; (void)prot;
    return 0;
}

int32_t sceKernelMunmap(void *addr, size_t len) {
    (void)addr; (void)len;
    return 0;
}
