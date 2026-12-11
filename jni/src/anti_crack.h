#pragma once
#ifndef ANTI_CRACK_H
#define ANTI_CRACK_H

// obfuscate.h included via macros.h in main.cpp — do NOT include again (causes redefinition)
// #include "obfuscate.h"

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <unistd.h>
#include <fcntl.h>
#include <pthread.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <sys/syscall.h>
#include <dirent.h>
#include <signal.h>
#include <time.h>
#include <atomic>

// ─────────────────────────────────────────────────────────────────────────────
// ATTRIBUTES
// ─────────────────────────────────────────────────────────────────────────────
#define AC_HIDDEN    __attribute__((visibility("hidden")))
#define AC_INLINE    __attribute__((always_inline)) inline
#define AC_NOINLINE  __attribute__((noinline))

// ─────────────────────────────────────────────────────────────────────────────
// STRING ENCRYPTION — compile-time XOR via OBFUSCATE() from obfuscate.h
// ─────────────────────────────────────────────────────────────────────────────
#define _S(s)  (OBFUSCATE(s))

// ─────────────────────────────────────────────────────────────────────────────
// JUNK CODE — confuse static analysis / disassemblers
// ─────────────────────────────────────────────────────────────────────────────
#define AC_JUNK() \
    do { \
        volatile int _j1 = (int)(uintptr_t)&_j1 ^ 0xDEADBEEF; \
        volatile int _j2 = _j1 * 0x1337 + __LINE__; \
        (void)_j2; \
    } while(0)

#define AC_FAKE_BRANCH() \
    do { \
        volatile bool _nv = false; \
        if (__builtin_expect(_nv, 0)) { __asm__ volatile(""); } \
    } while(0)


static std::atomic<int>  g_ac_detect_count{0};
static std::atomic<bool> g_ac_triggered{false};

// How many consecutive detections before we kill (reduces false positives)
#define AC_KILL_THRESHOLD  3

AC_NOINLINE AC_HIDDEN static void AC_Die() {
    g_ac_triggered.store(true);
    volatile char _trash[256];
    memset((void*)_trash, 0xFF, sizeof(_trash));
    raise(SIGKILL);
    _exit(1);
}

// AC_Suspect() — increment counter; kill only after threshold
AC_INLINE AC_HIDDEN static void AC_Suspect() {
    int count = g_ac_detect_count.fetch_add(1) + 1;
    if (count >= AC_KILL_THRESHOLD) {
        AC_Die();
    }
}


AC_NOINLINE AC_HIDDEN static bool AC_IsTraced() {
    AC_JUNK();

    int fd = open(_S("/proc/self/status"), O_RDONLY);
    if (fd < 0) return false;

    char buf[512] = {};
    ssize_t n = read(fd, buf, sizeof(buf) - 1);
    close(fd);
    if (n <= 0) return false;

    const char* p = strstr(buf, _S("TracerPid:"));
    if (!p) return false;
    p += 10;
    while (*p == ' ' || *p == '\t') p++;
    long tracer_pid = atol(p);

    AC_FAKE_BRANCH();
    // PID 0 = not traced. PID 1 = init/zygote (expected on Android) = OK
    return (tracer_pid > 1);
}


AC_NOINLINE AC_HIDDEN static bool AC_ScanMaps() {
    AC_JUNK();

    int fd = open(_S("/proc/self/maps"), O_RDONLY);
    if (fd < 0) return false;

    char buf[4096] = {};
    bool found = false;
    ssize_t n;

    while ((n = read(fd, buf, sizeof(buf) - 1)) > 0) {
        buf[n] = 0;
        // Only check unambiguous dumper/hook library names
        if (strstr(buf, _S("frida-agent"))     ||
            strstr(buf, _S("frida-gadget"))    ||
            strstr(buf, _S("gum-js-loop"))     ||
            strstr(buf, _S("xposed"))          ||
            strstr(buf, _S("substrate"))       ||
            strstr(buf, _S("gameguardian"))    ||
            strstr(buf, _S("libgg.so"))        ||
            strstr(buf, _S("il2cppdumper"))    ||
            strstr(buf, _S("zygisk_lsposed"))) {
            found = true;
            break;
        }
        memset(buf, 0, sizeof(buf));
    }
    close(fd);

    AC_FAKE_BRANCH();
    return found;
}

AC_NOINLINE AC_HIDDEN static bool AC_ScanFD() {
    AC_JUNK();

    DIR* dir = opendir(_S("/proc/self/fd"));
    if (!dir) return false;

    bool found = false;
    struct dirent* ent;
    char link_buf[256];

    while ((ent = readdir(dir)) != nullptr) {
        if (ent->d_name[0] == '.') continue;

        // Build "/proc/self/fd/<name>" without snprintf+obfuscated format
        char path[80] = "/proc/self/fd/";
        strncat(path, ent->d_name, sizeof(path) - 15);

        ssize_t len = readlink(path, link_buf, sizeof(link_buf) - 1);
        if (len <= 0) continue;
        link_buf[len] = 0;

        if (strstr(link_buf, _S("frida"))       ||
            strstr(link_buf, _S("gameguard"))   ||
            strstr(link_buf, _S("il2cppdump"))) {
            found = true;
            break;
        }
    }
    closedir(dir);

    AC_FAKE_BRANCH();
    return found;
}

AC_NOINLINE AC_HIDDEN static bool AC_TimingCheck() {
    AC_JUNK();
    struct timespec t1, t2;
    clock_gettime(CLOCK_MONOTONIC, &t1);

    volatile long sum = 0;
    for (int i = 0; i < 50000; i++) sum += i;
    (void)sum;

    clock_gettime(CLOCK_MONOTONIC, &t2);
    long elapsed_ms = (long)((t2.tv_sec  - t1.tv_sec)  * 1000LL +
                             (t2.tv_nsec - t1.tv_nsec) / 1000000LL);
    AC_FAKE_BRANCH();
    return elapsed_ms > 2000; // 2 seconds — only fires under heavy breakpointing
}

AC_INLINE AC_HIDDEN static void AC_ProtectPage(void* addr, size_t size, bool lock) {
    uintptr_t page_start = (uintptr_t)addr & ~(uintptr_t)(4095);
    size_t    page_size  = size + ((uintptr_t)addr - page_start);
    int       prot       = lock ? PROT_NONE : (PROT_READ | PROT_WRITE);
    mprotect((void*)page_start, page_size, prot);
}

#define AC_PROTECT_VAR(var, size)   AC_ProtectPage((void*)&(var), (size), true)
#define AC_UNPROTECT_VAR(var, size) AC_ProtectPage((void*)&(var), (size), false)

AC_INLINE AC_HIDDEN static void AC_BurnString(char* str, size_t len) {
    volatile char* p = (volatile char*)str;
    for (size_t i = 0; i < len; i++) p[i] = (char)(0xE4 + (i & 0x0F));
}


AC_INLINE AC_HIDDEN static uint32_t AC_CRC32(const uint8_t* data, size_t len) {
    uint32_t crc = 0xFFFFFFFF;
    for (size_t i = 0; i < len; i++) {
        crc ^= data[i];
        for (int j = 0; j < 8; j++)
            crc = (crc & 1) ? ((crc >> 1) ^ 0xEDB88320u) : (crc >> 1);
    }
    return crc ^ 0xFFFFFFFF;
}

struct AC_FuncGuard {
    const void* func_ptr  = nullptr;
    size_t      func_size = 64;
    uint32_t    baseline  = 0;

    AC_HIDDEN void Record(const void* fn, size_t sz = 64) {
        func_ptr  = fn;
        func_size = sz;
        baseline  = AC_CRC32((const uint8_t*)fn, sz);
    }
    AC_HIDDEN bool Tampered() const {
        if (!func_ptr) return false;
        return AC_CRC32((const uint8_t*)func_ptr, func_size) != baseline;
    }
};

AC_NOINLINE AC_HIDDEN static void* AC_WatcherThread(void* /*arg*/) {
    // Staggered start: 2–4 seconds after launch
    usleep(2000000 + (int)(((uintptr_t)&g_ac_triggered) & 0x1FFFFF));

    int tick = 0;
    while (!g_ac_triggered.load()) {
        AC_JUNK();

        // Check TracerPid every tick
        if (AC_IsTraced())
            AC_Suspect();
        else
            g_ac_detect_count.store(0); // reset counter on clean tick

        // Scan maps every 2 ticks (more frequent)
        if ((tick % 2) == 0) {
            if (AC_ScanMaps()) AC_Suspect();
        }

        // Scan FD every 3 ticks
        if ((tick % 3) == 0) {
            if (AC_ScanFD()) AC_Suspect();
        }

        // Timing check every 8 ticks
        if ((tick % 8) == 0) {
            if (AC_TimingCheck()) AC_Suspect();
        }

        // Extra: check for suspicious /proc/self/exe rename (anti-rename)
        if ((tick % 6) == 0) {
            char exe_path[256] = {};
            ssize_t len = readlink("/proc/self/exe", exe_path, sizeof(exe_path)-1);
            if (len > 0) {
                exe_path[len] = 0;
                // If the binary was renamed to known dumper names -> suspect
                if (strstr(exe_path, _S("dump"))     ||
                    strstr(exe_path, _S("crack"))     ||
                    strstr(exe_path, _S("patch"))     ||
                    strstr(exe_path, _S("inject"))) {
                    AC_Suspect();
                }
            }
        }

        tick++;
        // Random sleep 3–5 seconds (tighter interval for better coverage)
        usleep(3000000 + (int)(((uintptr_t)&tick + tick) & 0x1FFFFF));
    }
    return nullptr;
}

AC_NOINLINE AC_HIDDEN static void AC_Init() {
    AC_JUNK();

    // Light startup scan — only check for unambiguous tools
    // Do NOT hard-kill at startup (too risky for false positives)
    if (AC_ScanMaps()) {
        // Increment but don't kill yet — watcher will confirm
        g_ac_detect_count.fetch_add(1);
    }
    AC_JUNK();

    // Spawn background watcher with disguised thread name
    pthread_t watcher;
    pthread_attr_t attr;
    pthread_attr_init(&attr);
    pthread_attr_setdetachstate(&attr, PTHREAD_CREATE_DETACHED);
    pthread_create(&watcher, &attr, AC_WatcherThread, nullptr);
    // Disguised as a generic async manager in /proc/self/task
    pthread_setname_np(watcher, "AsynCmgr");
    pthread_attr_destroy(&attr);

    AC_FAKE_BRANCH();
}

// ─────────────────────────────────────────────────────────────────────────────
// 10. OBFUSCATED SLEEP HELPER
// ─────────────────────────────────────────────────────────────────────────────
AC_INLINE AC_HIDDEN static void AC_Sleep(int ms) {
    AC_JUNK();
    volatile int d = ms ^ 0x5A5A;
    usleep((unsigned int)(d ^ 0x5A5A) * 1000u);
    AC_FAKE_BRANCH();
}

#endif // ANTI_CRACK_H
