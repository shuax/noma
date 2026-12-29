/* Minimal host interface. These targets link without a C runtime. */
#include <stdint.h>
#include <stddef.h>

static void vm_main(int count, char **args);
static _Noreturn void die(const char *msg);
static void *alloc(size_t n);
static void release(void *p);

void *memcpy(void *dst, const void *src, size_t n) {
    unsigned char *d = dst;
    const unsigned char *s = src;
    for (size_t i = 0; i < n; i++) d[i] = s[i];
    return dst;
}
void *memset(void *dst, int value, size_t n) {
    unsigned char *d = dst;
    for (size_t i = 0; i < n; i++) d[i] = (unsigned char)value;
    return dst;
}
static int different(const void *a, const void *b, size_t n) {
    const unsigned char *x = a, *y = b;
    for (size_t i = 0; i < n; i++) if (x[i] != y[i]) return 1;
    return 0;
}
static size_t length(const char *s) {
    size_t n = 0;
    while (s[n]) n++;
    return n;
}

#if defined(_WIN32)
typedef void *File;
typedef unsigned short Wide;
typedef unsigned long Dword;
#define WIN(ret) __declspec(dllimport) ret __stdcall
WIN(void) ExitProcess(unsigned);
WIN(void *) VirtualAlloc(void *, size_t, Dword, Dword);
WIN(Wide *) GetCommandLineW(void);
WIN(Wide **) CommandLineToArgvW(const Wide *, int *);
WIN(int) MultiByteToWideChar(unsigned, Dword, const char *, int, Wide *, int);
WIN(int) WideCharToMultiByte(unsigned, Dword, const Wide *, int, char *, int, const char *, int *);
WIN(File) GetStdHandle(Dword);
WIN(int) GetConsoleMode(File, Dword *);
WIN(int) WriteConsoleW(File, const Wide *, Dword, Dword *, void *);
WIN(File) CreateFileW(const Wide *, Dword, Dword, void *, Dword, Dword, File);
WIN(int) GetFileSizeEx(File, int64_t *);
WIN(int) ReadFile(File, void *, Dword, Dword *, void *);
WIN(int) WriteFile(File, const void *, Dword, Dword *, void *);
WIN(int) CloseHandle(File);

static _Noreturn void quit(int status) {
    ExitProcess(status);
    __builtin_unreachable();
}
static void *pages(size_t n) { return VirtualAlloc(NULL, n, 0x3000, 4); }
static File standard(int fd) { return GetStdHandle((Dword)(-10 - fd)); }
static File open_file(const char *path, int writing, int executable) {
    (void)executable;
    int n = MultiByteToWideChar(65001, 8, path, -1, NULL, 0);
    if (n <= 0) die("invalid UTF-8 path");
    Wide *w = alloc((size_t)n * sizeof *w);
    MultiByteToWideChar(65001, 0, path, -1, w, n);
    File f = CreateFileW(w, writing ? 0x40000000 : 0x80000000, 1, NULL, writing ? 2 : 3, 128, NULL);
    release(w);
    if (f == (File)(intptr_t)-1) die(writing ? "cannot open output" : "cannot open input");
    return f;
}
static int64_t file_size(File f) {
    int64_t n;
    return GetFileSizeEx(f, &n) ? n : -1;
}
static int transfer(File f, void *data, unsigned size, int writing) {
    Dword n;
    int ok = writing ? WriteFile(f, data, size, &n, NULL) : ReadFile(f, data, size, &n, NULL);
    return ok ? (int)n : -1;
}
static void close_file(File f) { if (!CloseHandle(f)) die("cannot close file"); }

void entry(void) {
    int count = 0;
    Wide **wide = CommandLineToArgvW(GetCommandLineW(), &count);
    if (!wide) quit(1);
    char **args = alloc((count + 1) * sizeof *args);
    for (int i = 0; i < count; i++) {
        int len = WideCharToMultiByte(65001, 0, wide[i], -1, NULL, 0, NULL, NULL);
        if (!len) die("invalid command line");
        args[i] = alloc(len);
        WideCharToMultiByte(65001, 0, wide[i], -1, args[i], len, NULL, NULL);
    }
    vm_main(count, args);
    quit(0);
}

#elif defined(__wasm__)
/* WASI Preview 1. The first preopened directory (fd 3) is the project root. */
typedef int File;
typedef struct { void *base; uint32_t size; } Vector;
#define WASI(name) __attribute__((import_module("wasi_snapshot_preview1"), import_name(#name)))
WASI(proc_exit) void wasi_exit(int);
WASI(args_sizes_get) int args_sizes(uint32_t *, uint32_t *);
WASI(args_get) int args_get(char **, char *);
WASI(fd_read) int fd_read(File, Vector *, int, uint32_t *);
WASI(fd_write) int fd_write(File, Vector *, int, uint32_t *);
WASI(fd_seek) int fd_seek(File, int64_t, int, uint64_t *);
WASI(fd_close) int fd_close(File);
WASI(path_open) int path_open(File, int, const char *, unsigned, int, uint64_t, uint64_t, int, File *);
static _Noreturn void quit(int status) {
    wasi_exit(status);
    __builtin_unreachable();
}
static void *pages(size_t n) {
    size_t base = __builtin_wasm_memory_grow(0, (n + 65535) >> 16);
    return base == (size_t)-1 ? NULL : (void *)(base << 16);
}
static File standard(int fd) { return fd; }
static File open_file(const char *name, int writing, int executable) {
    (void)executable;
    File f;
    /* Create and truncate on write. Input handles require read and seek. */
    if (path_open(3, 1, name, length(name), writing ? 9 : 0, writing ? 64 : 6, 0, 0, &f))
        die(writing ? "cannot open output" : "cannot open input");
    return f;
}
static int64_t file_size(File f) {
    uint64_t n, offset;
    if (fd_seek(f, 0, 2, &n) || fd_seek(f, 0, 0, &offset)) return -1;
    return (int64_t)n;
}
static int transfer(File f, void *data, unsigned size, int writing) {
    Vector v = {data, size};
    uint32_t n = 0;
    int err = writing ? fd_write(f, &v, 1, &n) : fd_read(f, &v, 1, &n);
    return err ? -1 : (int)n;
}
static void close_file(File f) { if (fd_close(f)) die("cannot close file"); }
void _start(void) {
    uint32_t n, len;
    if (args_sizes(&n, &len) || n > 65535) quit(1);
    char **args = alloc((n + 1) * sizeof *args);
    if (args_get(args, alloc(len))) quit(1);
    vm_main((int)n, args);
}

#elif defined(__arm__) && defined(__linux__)
typedef int File;
static long linux_call(long id, long a, long b, long c, long d, long e, long f) {
    register long r0 __asm__("r0") = a;
    register long r1 __asm__("r1") = b;
    register long r2 __asm__("r2") = c;
    register long r3 __asm__("r3") = d;
    register long r4 __asm__("r4") = e;
    register long r5 __asm__("r5") = f;
    register long r7 __asm__("r7") = id;
    __asm__ volatile("svc 0" : "+r"(r0) : "r"(r1), "r"(r2), "r"(r3), "r"(r4), "r"(r5), "r"(r7) : "memory", "cc");
    return r0;
}
static _Noreturn void quit(int status) {
    linux_call(1, status, 0, 0, 0, 0, 0);
    __builtin_unreachable();
}
static void *pages(size_t n) {
    long p = linux_call(192, 0, n, 3, 0x22, -1, 0);
    return (unsigned long)p >= (unsigned long)-4095 ? NULL : (void *)p;
}
static File standard(int fd) { return fd; }
static File open_file(const char *path, int writing, int executable) {
    int fd = linux_call(5, (long)path, writing ? 577 : 0, executable ? 0755 : 0644, 0, 0, 0);
    if (fd < 0) die(writing ? "cannot open output" : "cannot open input");
    return fd;
}
static int64_t file_size(File f) {
    long n = linux_call(19, f, 0, 2, 0, 0, 0);
    if (linux_call(19, f, 0, 0, 0, 0, 0) != 0) return -1;
    return n;
}
static int transfer(File f, void *data, unsigned size, int writing) {
    int n;
    do { n = linux_call(writing ? 4 : 3, f, (long)data, size, 0, 0, 0); } while (n == -4);
    return n;
}
static void close_file(File f) { if (linux_call(6, f, 0, 0, 0, 0, 0)) die("cannot close file"); }
__attribute__((used)) static void launch(int argc, char **argv) {
    vm_main(argc, argv);
    quit(0);
}
__attribute__((naked)) void _start(void) {
    __asm__ volatile("ldr r0, [sp]\nadd r1, sp, #4\nb launch");
}
#else
#error Unsupported Noma host
#endif

/* Reuse blocks by size class. Small allocations share 64 KiB pages. */
typedef union Block Block;
union Block { uint64_t align; Block *next; size_t bin; };
static Block *bins[25];
static void *alloc(size_t n) {
    size_t k = 0, capacity = 16;
    while (capacity < n) {
        capacity *= 2;
        if (++k == 25) quit(1);
    }
    if (!bins[k]) {
        size_t stride = capacity + sizeof(Block);
        size_t total = stride >= 65536 ? stride : 65536;
        unsigned char *page = pages(total);
        if (!page) quit(1);
        for (size_t off = 0; off + stride <= total; off += stride) {
            Block *block = (Block *)(page + off);
            block->next = bins[k];
            bins[k] = block;
        }
    }
    Block *b = bins[k];
    bins[k] = b->next;
    b->bin = k;
    return memset(b + 1, 0, n);
}
static void release(void *p) {
    if (!p) return;
    Block *b = (Block *)p - 1;
    size_t k = b->bin;
    b->next = bins[k];
    bins[k] = b;
}

static void transfer_all(File f, void *data, unsigned n, int writing) {
    unsigned char *s = data;
    while (n) {
        int done = transfer(f, s, n, writing);
        if (done <= 0 || (unsigned)done > n) quit(1);
        s += done;
        n -= (unsigned)done;
    }
}
static void output(int fd, const void *s, unsigned len) {
    File f = standard(fd);
#ifdef _WIN32
    Dword mode;
    if (len && GetConsoleMode(f, &mode)) {
        int n = MultiByteToWideChar(65001, 0, s, len, NULL, 0);
        Wide *w = alloc((size_t)n * sizeof *w);
        MultiByteToWideChar(65001, 0, s, len, w, n);
        Dword wrote;
        if (!WriteConsoleW(f, w, n, &wrote, NULL)) quit(1);
        release(w);
        return;
    }
#endif
    transfer_all(f, (void *)s, len, 1);
}
static _Noreturn void die(const char *msg) {
    output(2, "noma: ", 6);
    output(2, msg, (unsigned)length(msg));
    output(2, "\n", 1);
    quit(1);
}

/* 32-bit targets have no native 64-bit divide instruction. */
static uint64_t quotient(uint64_t n, uint64_t d, uint64_t *rem) {
#if __SIZEOF_POINTER__ == 4 && !defined(__wasm__)
    uint64_t q = 0, r = 0;
    for (unsigned i = 0; i < 64; i++) {
        r = (r << 1) | (n >> 63);
        n <<= 1;
        q <<= 1;
        if (r >= d) { r -= d; q++; }
    }
    *rem = r;
    return q;
#else
    *rem = n % d;
    return n / d;
#endif
}
