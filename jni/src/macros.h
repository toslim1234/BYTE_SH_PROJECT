#ifndef ZYGISK_IMGUI_MODMENU_LOG_H
#define ZYGISK_IMGUI_MODMENU_LOG_H

#include "obfuscate.h"
#include <stdio.h>

//#define FREE_MOD

#define LOG_TAG "Askan"

// ── LOG MACROS DISABLED (release/public build) ─────────────────────────────
// Original definitions kept as comments for reference.
// All LOGD/LOGW/LOGE/LOGI replaced with no-ops below.
#ifdef _BUILD_EXECUTABLE
// #define LOGD(...) fprintf(stdout, "%s","S|D: "); fprintf(stdout, __VA_ARGS__); fprintf(stdout, "%s","\\n")
// #define LOGW(...) fprintf(stdout, "%s","S|W: "); fprintf(stdout, __VA_ARGS__); fprintf(stdout, "%s","\\n")
// #define LOGE(...) fprintf(stdout, "%s","S|E: "); fprintf(stdout, __VA_ARGS__); fprintf(stdout, "%s","\\n")
// #define LOGI(...) fprintf(stdout, "%s","S|I: "); fprintf(stdout, __VA_ARGS__); fprintf(stdout, "%s","\\n")
#else
#include <android/log.h>
// #define LOGD(...) AddConsole(env, __VA_ARGS__)
// #define LOGW(...) AddConsole(env, __VA_ARGS__)
// #define LOGE(...) AddConsole(env, __VA_ARGS__)
// #define LOGI(...) AddConsole(env, __VA_ARGS__)
#endif
// No-op replacements — zero output, no log files, safe for public release
#define LOGD(...) ((void)0)
#define LOGW(...) ((void)0)
#define LOGE(...) ((void)0)
#define LOGI(...) ((void)0)
// ── END LOG DISABLE ─────────────────────────────────────────────────────────

#define O(str) OBFUSCATE(str)
#define SO(str) std::string(OBFUSCATE(str))

#define DefHook(RET, NAME, ARGS)                                            \
  RET(*o_##NAME) ARGS;                                                          \
  RET NAME ARGS

#if defined(__arm__)
#define CAST_FUNC(ret, args, void_ptr) reinterpret_cast<ret(*) args>(void_ptr)
#elif defined(__aarch64__)
#define CAST_FUNC(ret, args, void_ptr) reinterpret_cast<ret(*) args>(void_ptr)
#elif defined(__i386__) || defined(__x86_64__)
#define CAST_FUNC(ret, args, void_ptr) reinterpret_cast<ret(*) args>(void_ptr)
#endif

#if defined(__arm__)
#define HEX_NOP "00F020E31EFF2FE1"
#define HEX_RET_TRUE "0100A0E31EFF2FE1"
#define HEX_RET_FALSE "0000A0E31EFF2FE1"
#elif defined(__aarch64__)
#define HEX_NOP "1F2003D5C0035FD6"
#define HEX_RET_TRUE "200080D2C0035FD6"
#define HEX_RET_FALSE "000080D2C0035FD6"
#elif defined(__i386__)
#define HEX_NOP "90C3"
#define HEX_RET_TRUE "B801000000C3"
#define HEX_RET_FALSE "B800000000C3"
#elif defined(__x86_64__)
#define HEX_NOP "90C3"
#define HEX_RET_TRUE "48C7C001000000C3"
#define HEX_RET_FALSE "48C7C000000000C3"
#endif

#define RETURN_IF_NULL(a) if (a == nullptr) return;
#define CONTINUE_IF_NULL(a) if (a == nullptr) return;


#endif //ZYGISK_IMGUI_MODMENU_LOG_H
