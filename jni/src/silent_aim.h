#pragma once
#include <cmath>
#include <atomic>
#include <thread>
#include <chrono>
#include <mutex>

// Shared state
static std::mutex        g_silentMtx;
static std::atomic<bool> g_silentKeepRunning{false};
static std::thread       g_silentThread;

static float             g_silentTX = 0.0f, g_silentTY = 0.0f, g_silentTZ = 0.0f;
static bool              g_silentHasTarget   = false;
static uintptr_t         g_silentLockedEnemy = 0;
static float             g_silentLockedDist  = 1e9f;
static uintptr_t         g_silentLocalPlayer = 0;

static inline bool SAIsInsideFOV(float sx, float sy, float cx, float cy, float r) {
    if (r <= 0.0f) return true;
    float dx = sx - cx, dy = sy - cy;
    return (dx*dx + dy*dy) <= (r*r);
}

static inline bool IsSilentDead(uintptr_t enemy) {
    if (enemy == 0 || enemy < 0x1000000) return true;
    uintptr_t hTF = ReadPtr(enemy + Offsets::Bone_Head);
    if (!hTF || hTF < 0x1000000) return true;
    Vector3 hw = GetNodePosition(hTF);
    return (hw.x == 0.0f && hw.y == 0.0f && hw.z == 0.0f);
}

static void SilentAimThread() {
    while (g_silentKeepRunning) {
        // Snapshot atomik — satu-satunya fix dari original
        // Tanpa ini: thread bisa baca tx dari frame lama + ty dari frame baru
        // Hasil: direction vector salah -> peluru 1-2 ngacak ke samping/belakang
        float     tx, ty, tz;
        uintptr_t localPlayer;
        bool      hasTarget;
        {
            std::lock_guard<std::mutex> lk(g_silentMtx);
            tx          = g_silentTX;
            ty          = g_silentTY;
            tz          = g_silentTZ;
            localPlayer = g_silentLocalPlayer;
            hasTarget   = g_silentHasTarget;
        }

        if (hasTarget && localPlayer > 0x1000000) {
            uintptr_t aimInfo = ReadPtr(localPlayer + Offsets::sAim1);
            if (aimInfo && aimInfo > 0x1000000) {
                // Baca posisi start dari aimInfo (sama persis dengan original)
                float sx = Memory::Read<float>(aimInfo + Offsets::sAim3);
                float sy = Memory::Read<float>(aimInfo + Offsets::sAim3 + 4);
                float sz = Memory::Read<float>(aimInfo + Offsets::sAim3 + 8);

                // Direction vector RAW — tidak dinormalisasi (sama dengan original)
                float dx = tx - sx;
                float dy = ty - sy;
                float dz = tz - sz;

                Memory::Write<float>(aimInfo + Offsets::sAim4,     dx);
                Memory::Write<float>(aimInfo + Offsets::sAim4 + 4, dy);
                Memory::Write<float>(aimInfo + Offsets::sAim4 + 8, dz);
            }
        }

        sched_yield();
    }
}

static void SilentAimStop() {
    g_silentKeepRunning = false;
    if (g_silentThread.joinable()) g_silentThread.join();
    std::lock_guard<std::mutex> lk(g_silentMtx);
    g_silentHasTarget   = false;
    g_silentLockedEnemy = 0;
    g_silentLockedDist  = 1e9f;
}
