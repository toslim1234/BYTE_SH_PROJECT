#pragma once
#include <cmath>
#include <atomic>
#include <thread>
#include <chrono>
#include <mutex>
#include "Memory/Memory.h"

// =============================================================================
// Silent360.h — SILENT AIM 360° (Full 360°, Tanpa Tergantung FOV)
// =============================================================================
// FITUR:
//   - Tidak peduli posisi musuh di depan, samping, atau di belakang (360°)!
//   - Menyeleksi musuh terdekat berdasarkan jarak dunia 3D (Distance).
//   - Menulis langsung ke arah peluru (Offsets::sAim4) via background worker.
//   - Kamera sama sekali tidak bergerak, peluru langsung mengenai kepala musuh.
// =============================================================================

namespace Silent360 {
    static std::mutex        s_mtx;
    static std::atomic<bool> s_running{false};
    static std::thread       s_thread;

    static float     s_targetX = 0.0f, s_targetY = 0.0f, s_targetZ = 0.0f;
    static bool      s_hasTarget   = false;
    static uintptr_t s_lockedEnemy = 0;
    static float     s_closestDist = 1e9f;
    static uintptr_t s_localPlayer = 0;

    // Dipanggil tiap awal frame untuk reset seleksi
    inline void BeginFrame(uintptr_t localPlayer) {
        std::lock_guard<std::mutex> lk(s_mtx);
        s_localPlayer = localPlayer;
        s_closestDist = 1e9f;
        s_hasTarget   = false;
    }

    // Dipanggil untuk setiap musuh di entity loop (BEKERJA DI SEMUA SUDUT 360°)
    inline void ConsiderEnemy(uintptr_t enemyAddr, float dist, const Vector3& headPos, bool isKnocked, bool ignoreKnock, float maxDist) {
        if (!enemyAddr || enemyAddr < 0x1000000) return;
        if (dist > maxDist) return;
        if (ignoreKnock && isKnocked) return;
        if (headPos.x == 0.0f && headPos.y == 0.0f && headPos.z == 0.0f) return;

        std::lock_guard<std::mutex> lk(s_mtx);
        // Pilih musuh terdekat di dunia 3D (tanpa batasan FOV)
        if (dist < s_closestDist) {
            s_closestDist = dist;
            s_lockedEnemy = enemyAddr;
            s_targetX     = headPos.x;
            s_targetY     = headPos.y;
            s_targetZ     = headPos.z;
            s_hasTarget   = true;
        }
    }

    // Thread redirect arah peluru
    static void WorkerThread() {
        while (s_running.load()) {
            float     tx, ty, tz;
            uintptr_t lp;
            bool      hasTgt;
            {
                std::lock_guard<std::mutex> lk(s_mtx);
                tx     = s_targetX;
                ty     = s_targetY;
                tz     = s_targetZ;
                lp     = s_localPlayer;
                hasTgt = s_hasTarget;
            }

            if (hasTgt && lp > 0x1000000) {
                uintptr_t aimInfo = Memory::ReadPtr(lp + Offsets::sAim1);
                if (aimInfo && aimInfo > 0x1000000) {
                    float sx = Memory::Read<float>(aimInfo + Offsets::sAim3);
                    float sy = Memory::Read<float>(aimInfo + Offsets::sAim3 + 4);
                    float sz = Memory::Read<float>(aimInfo + Offsets::sAim3 + 8);

                    // Arah peluru langsung mengarah ke kepala target 360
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

    // Manajemen thread
    inline void UpdateRunning(bool enabled, uintptr_t localPlayer) {
        if (enabled && localPlayer > 0x1000000) {
            if (!s_running.load()) {
                s_running.store(true);
                if (s_thread.joinable()) s_thread.join();
                s_thread = std::thread(WorkerThread);
            }
        } else {
            if (s_running.load()) {
                s_running.store(false);
                if (s_thread.joinable()) s_thread.join();
                std::lock_guard<std::mutex> lk(s_mtx);
                s_hasTarget = false;
                s_lockedEnemy = 0;
            }
        }
    }

    inline void Stop() {
        s_running.store(false);
        if (s_thread.joinable()) s_thread.join();
        std::lock_guard<std::mutex> lk(s_mtx);
        s_hasTarget = false;
        s_lockedEnemy = 0;
    }
}
