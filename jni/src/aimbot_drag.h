#pragma once
#include <chrono>
#include <cmath>

#define AL_SWITCH_THRESHOLD 25.0f
#define AD_MAX_ENEMIES      100

struct AimDragEnemy {
    uintptr_t addr;
    float     dist;
    float     screenX;
    float     screenY;
};

static AimDragEnemy  g_adEnemies[AD_MAX_ENEMIES];
static int           g_adEnemyCount  = 0;
static uintptr_t     g_adLockedEnemy = 0;
static float         g_adLockedDist  = 1e9f;
static uintptr_t     g_adLastTarget  = 0;
static bool          g_adTimerRunning = false;
static std::chrono::steady_clock::time_point g_adTimerStart;

static long AD_Jitter() {
    static uint64_t seed = 987654321ULL;
    seed = seed * 6364136223846793005ULL + 1442695040888963407ULL;
    return (long)((seed >> 33) % 40); // 0–39ms
}

static void AimbotDragReset() {
    g_adLockedEnemy  = 0;
    g_adLockedDist   = 1e9f;
    g_adLastTarget   = 0;
    g_adTimerRunning = false;
}

static inline void AimbotDragBeginFrame() {
    g_adEnemyCount = 0;
}

static inline void AimbotDragAddEnemy(uintptr_t addr, float dist, float screenX, float screenY) {
    if (g_adEnemyCount < AD_MAX_ENEMIES) {
        g_adEnemies[g_adEnemyCount].addr    = addr;
        g_adEnemies[g_adEnemyCount].dist    = dist;
        g_adEnemies[g_adEnemyCount].screenX = screenX;
        g_adEnemies[g_adEnemyCount].screenY = screenY;
        g_adEnemyCount++;
    }
}

static void AimbotDragUpdate(bool enabled, bool ignoreKnock) {
    if (!enabled) { AimbotDragReset(); return; }
    if (g_adEnemyCount == 0) { AimbotDragReset(); return; }

    // ── Scan semua enemy, cari yang paling dekat ke crosshair ──
    float     bestSD    = 1e9f;
    uintptr_t bestEnemy = 0;

    for (int i = 0; i < g_adEnemyCount; i++) {
        uintptr_t enemy = g_adEnemies[i].addr;
        if (!enemy) continue;

        // Skip knocked
        if (ignoreKnock) {
            bool isKnocked = Memory::Read<bool>(enemy + Offsets::IsKnocked_Flag);
            if (isKnocked) continue;
        }

        float sd = sqrtf(g_adEnemies[i].screenX * g_adEnemies[i].screenX +
                         g_adEnemies[i].screenY * g_adEnemies[i].screenY);
        // screenX/Y sudah relatif dari center (head_sx - px, head_sy - py) — hitung jarak ke center
        // Gunakan langsung nilai screen coords yang sudah disimpan
        if (sd < bestSD) { bestSD = sd; bestEnemy = enemy; }
    }

    // ── SMART STICKY: pertahankan locked jika enemy baru tidak 25px lebih dekat ──
    if (g_adLockedEnemy != 0 && bestEnemy != 0 &&
        bestEnemy != g_adLockedEnemy &&
        bestSD >= g_adLockedDist - AL_SWITCH_THRESHOLD)
    {
        // Cek apakah locked masih valid (ada di list)
        for (int i = 0; i < g_adEnemyCount; i++) {
            if (g_adEnemies[i].addr == g_adLockedEnemy) {
                bool isKnockedNow = ignoreKnock && Memory::Read<bool>(g_adLockedEnemy + Offsets::IsKnocked_Flag);
                if (!isKnockedNow) {
                    bestEnemy = g_adLockedEnemy;
                    bestSD    = sqrtf(g_adEnemies[i].screenX * g_adEnemies[i].screenX +
                                      g_adEnemies[i].screenY * g_adEnemies[i].screenY);
                }
                break;
            }
        }
    }

    if (!bestEnemy) { AimbotDragReset(); return; }

    g_adLockedEnemy = bestEnemy;
    g_adLockedDist  = bestSD;
    g_adLastTarget  = bestEnemy;

    // ── Baca headCollider dari AimVisible (FFMax = 0x740) ──
    uintptr_t headCollider = Memory::ReadPtr(bestEnemy + Offsets::AimVisible);
    if (!headCollider) return;

    // ── Timer drag: reset jika target berubah ──
    static uintptr_t prevEnemy = 0;
    if (bestEnemy != prevEnemy) {
        prevEnemy        = bestEnemy;
        g_adTimerStart   = std::chrono::steady_clock::now();
        g_adTimerRunning = true;
        return; // tunggu delay pertama
    }

    if (!g_adTimerRunning) {
        g_adTimerStart   = std::chrono::steady_clock::now();
        g_adTimerRunning = true;
        return;
    }

    long elapsed  = std::chrono::duration_cast<std::chrono::milliseconds>(
                        std::chrono::steady_clock::now() - g_adTimerStart).count();
    long required = 80L + AD_Jitter(); // 80-119ms natural drag

    if (elapsed >= required) {
        // ── TULIS KE 0x80 (sesuai original, bukan 0x98) ──
        // Guard: jika 0x7C = true (knocked state), jangan write
        uintptr_t curVal    = Memory::ReadPtr(bestEnemy + 0x80);
        bool      isKnocked = Memory::Read<bool>(bestEnemy + 0x7C);
        if (curVal != headCollider && !isKnocked) {
            Memory::Write<uintptr_t>(bestEnemy + 0x80, headCollider);
        }
        g_adTimerStart   = std::chrono::steady_clock::now();
        g_adTimerRunning = true;
    }
}
