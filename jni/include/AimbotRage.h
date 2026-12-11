#pragma once
#include <cmath>
#include <thread>
#include <mutex>
#include <atomic>
#include "Memory/Memory.h"

// =============================================================================
// AimbotRage.h  —  AIMBOT RAGE v4  (Final)
// =============================================================================
// Pendekatan: SAMA PERSIS dengan Silent Aim yang sudah terbukti bekerja.
//   • Target selection via FOV (W2S axis-swap identik main.cpp)
//   • sAim4 redirect untuk peluru (seperti silent_aim.h)
//   • AimRotation write untuk kamera (seperti EXTERNALKIW aimbotrage.h)
//   • Collider 0x80 lock (seperti aimbot_drag.h)
//   • Worker thread dengan sched_yield (identik SilentAimThread)
//
// TRIGGER: Aktif selama checkbox ON + ada musuh di FOV.
//   sAim4 ditulis TERUS lewat worker (bukan hanya saat shoot).
//   Ini karena: Silent Aim pun bekerja tanpa mendeteksi shoot event.
//
// W2S: axis-swap Y↔Z (identik BoneW2S di main.cpp):
//   bX = bone.x   bZ = bone.y(Up)   bY = bone.z(Fwd)
//   depth = m[3]*bX + m[7]*bZ + m[11]*bY + m[15]
//   sx = cx + (m[0]*bX + m[4]*bZ + m[8]*bY + m[12]) / depth * cx
//   sy = cy - (m[1]*bX + m[5]*bZ + m[9]*bY + m[13]) / depth * cy
// =============================================================================

// ── Shared state (antar main thread & worker thread) ──
static std::mutex            g_rageMtx;
static std::atomic<bool>     g_rageKeepRunning { false };
static std::thread           g_rageThread;

static float     g_rageTX = 0, g_rageTY = 0, g_rageTZ = 0;
static bool      g_rageHasTarget   = false;
static uintptr_t g_rageLocalPlayer = 0;
static Quaternion g_rageLook = { 0, 0, 0, 1 };

// ─────────────────────────────────────────────────────────
// Worker thread — identik SilentAimThread di silent_aim.h
// Menulis sAim4 + AimRotation + collider terus-menerus
// ─────────────────────────────────────────────────────────
static void RageAimThread() {
    while (g_rageKeepRunning) {
        float     tx, ty, tz;
        uintptr_t lp;
        bool      has;
        Quaternion look;
        {
            std::lock_guard<std::mutex> lk(g_rageMtx);
            tx   = g_rageTX;
            ty   = g_rageTY;
            tz   = g_rageTZ;
            lp   = g_rageLocalPlayer;
            has  = g_rageHasTarget;
            look = g_rageLook;
        }

        if (has && lp > 0x1000000) {
            // ── A. sAim4 redirect (peluru → target) ──
            uintptr_t ai = ReadPtr(lp + Offsets::sAim1);
            if (ai > 0x1000000) {
                float ox = Memory::Read<float>(ai + Offsets::sAim3);
                float oy = Memory::Read<float>(ai + Offsets::sAim3 + 4);
                float oz = Memory::Read<float>(ai + Offsets::sAim3 + 8);
                if (ox != 0.0f || oy != 0.0f || oz != 0.0f) {
                    Memory::Write<float>(ai + Offsets::sAim4,     tx - ox);
                    Memory::Write<float>(ai + Offsets::sAim4 + 4, ty - oy);
                    Memory::Write<float>(ai + Offsets::sAim4 + 8, tz - oz);
                }
            }

            // ── B. AimRotation (putar kamera) ──
            Memory::Write<Quaternion>(lp + Offsets::AimRotation, look);
        }

        sched_yield();
    }
}

static void RageAimStop() {
    g_rageKeepRunning = false;
    if (g_rageThread.joinable()) g_rageThread.join();
    std::lock_guard<std::mutex> lk(g_rageMtx);
    g_rageHasTarget   = false;
    g_rageLocalPlayer = 0;
}

// ─────────────────────────────────────────────────────────
// W2S lokal — axis-swap identik BoneW2S main.cpp
// ─────────────────────────────────────────────────────────
static inline bool RageW2S(Vector3 p, const float* m,
                            float sw, float sh,
                            float& outX, float& outY) {
    float bX = p.x, bZ = p.y, bY = p.z;
    float d = m[3]*bX + m[7]*bZ + m[11]*bY + m[15];
    if (d < 0.001f) return false;
    float cx = sw * 0.5f, cy = sh * 0.5f;
    outX = cx + (m[0]*bX + m[4]*bZ + m[8]*bY + m[12]) / d * cx;
    outY = cy - (m[1]*bX + m[5]*bZ + m[9]*bY + m[13]) / d * cy;
    return true;
}

// ─────────────────────────────────────────────────────────
// UpdateRage — dipanggil setiap frame setelah entity loop
// ─────────────────────────────────────────────────────────
static void UpdateRage(
    bool         enabled,
    bool         ignoreKnock,
    float        fovRadius,
    float        maxDist,
    const float* matrix,
    float        screenW,
    float        screenH,
    uintptr_t*   enemyList,
    float*       enemyDists,
    int          enemyCount,
    uintptr_t    localPlayer,
    int          smooth,
    uintptr_t    followCamPtr
)
{
    // ── Thread management (identik pola silent aim) ──
    if (enabled && localPlayer > 0x1000000) {
        if (!g_rageKeepRunning) {
            g_rageKeepRunning = true;
            if (g_rageThread.joinable()) g_rageThread.join();
            g_rageThread = std::thread(RageAimThread);
        }
    } else {
        RageAimStop();
        return;
    }

    if (!matrix || enemyCount <= 0) {
        std::lock_guard<std::mutex> lk(g_rageMtx);
        g_rageHasTarget = false;
        return;
    }

    if (smooth < 0) smooth = 0;
    if (smooth > 100) smooth = 100;

    float cx = screenW * 0.5f;
    float cy = screenH * 0.5f;

    // ── Cari target terbaik dalam FOV ──
    static uintptr_t s_rageLocked = 0;

    // Sticky: cek apakah target lama masih valid
    bool stickyOK = false;
    Vector3 stickyTgt(0,0,0);
    if (s_rageLocked) {
        for (int i = 0; i < enemyCount; i++) {
            if (enemyList[i] != s_rageLocked) continue;
            if (enemyDists[i] > maxDist) { s_rageLocked = 0; break; }
            bool dead = Memory::Read<bool>(s_rageLocked + 0xB0) ||
                        Memory::Read<bool>(s_rageLocked + 0x7C);
            if (dead) { s_rageLocked = 0; break; }
            bool kn = Memory::Read<bool>(s_rageLocked + Offsets::IsKnocked_Flag);
            if (ignoreKnock && kn) { s_rageLocked = 0; break; }
            uintptr_t hTF = Memory::ReadPtr(s_rageLocked + Offsets::Bone_Head);
            if (hTF < 0x1000000) { s_rageLocked = 0; break; }
            Vector3 hp = GetNodePosition(hTF);
            if (hp.x==0 && hp.y==0 && hp.z==0) { s_rageLocked = 0; break; }
            if (smooth > 0) {
                uintptr_t sTF = Memory::ReadPtr(s_rageLocked + Offsets::Bone_Hip);
                Vector3 sp = (sTF > 0x1000000) ? GetNodePosition(sTF)
                                                : Vector3(hp.x, hp.y-0.4f, hp.z);
                float r = 1.0f - (smooth / 100.0f * 0.45f);
                stickyTgt = Vector3(sp.x+(hp.x-sp.x)*r,
                                    sp.y+(hp.y-sp.y)*r,
                                    sp.z+(hp.z-sp.z)*r);
            } else {
                stickyTgt = hp;
            }
            stickyOK = true;
            break;
        }
    }

    uintptr_t bestEnemy = stickyOK ? s_rageLocked : 0;
    Vector3   bestTgt   = stickyTgt;
    float     bestSD    = stickyOK ? 0.0f
                        : (fovRadius > 0.0f ? fovRadius : 1e9f);

    if (!stickyOK) {
        for (int i = 0; i < enemyCount; i++) {
            uintptr_t en = enemyList[i];
            if (!en) continue;
            if (enemyDists[i] > maxDist) continue;
            bool dead = Memory::Read<bool>(en + 0xB0) ||
                        Memory::Read<bool>(en + 0x7C);
            if (dead) continue;
            bool kn = Memory::Read<bool>(en + Offsets::IsKnocked_Flag);
            if (ignoreKnock && kn) continue;
            uintptr_t hTF = Memory::ReadPtr(en + Offsets::Bone_Head);
            if (hTF < 0x1000000) continue;
            Vector3 hp = GetNodePosition(hTF);
            if (hp.x==0 && hp.y==0 && hp.z==0) continue;

            Vector3 tgt;
            if (smooth > 0) {
                uintptr_t sTF = Memory::ReadPtr(en + Offsets::Bone_Hip);
                Vector3 sp = (sTF > 0x1000000) ? GetNodePosition(sTF)
                                                : Vector3(hp.x, hp.y-0.4f, hp.z);
                float r = 1.0f - (smooth / 100.0f * 0.45f);
                tgt = Vector3(sp.x+(hp.x-sp.x)*r,
                              sp.y+(hp.y-sp.y)*r,
                              sp.z+(hp.z-sp.z)*r);
            } else {
                tgt = hp;
            }

            float sx, sy;
            if (!RageW2S(tgt, matrix, screenW, screenH, sx, sy)) continue;
            if (sx < 1 || sy < 1 || sx > screenW || sy > screenH) continue;
            float sd = sqrtf((sx-cx)*(sx-cx) + (sy-cy)*(sy-cy));
            if (fovRadius > 0.0f && sd > fovRadius) continue;
            if (sd < bestSD) { bestSD = sd; bestEnemy = en; bestTgt = tgt; }
        }
    }

    if (!bestEnemy) {
        s_rageLocked = 0;
        std::lock_guard<std::mutex> lk(g_rageMtx);
        g_rageHasTarget = false;
        return;
    }
    s_rageLocked = bestEnemy;

    // ── Camera position (metode EXTERNALKIW) ──
    Vector3 camPos(0,0,0);
    if (followCamPtr > 0x1000000) {
        uintptr_t camObj = ReadPtr(followCamPtr + Offsets::Camera);
        if (camObj > 0x1000000) {
            Vector3 p = GetNodePosition(camObj);
            if (!(p.x==0 && p.y==0 && p.z==0)) camPos = p;
        }
    }
    if (camPos.x==0 && camPos.y==0 && camPos.z==0) {
        uintptr_t hTF = ReadPtr(localPlayer + Offsets::Bone_Head);
        if (hTF > 0x1000000) camPos = GetNodePosition(hTF);
    }

    // ── LookRotation ──
    Vector3 fwd(bestTgt.x-camPos.x, bestTgt.y-camPos.y, bestTgt.z-camPos.z);
    Quaternion q = Quaternion::LookRotation(fwd, Vector3(0,1,0));

    if (smooth > 0) {
        std::lock_guard<std::mutex> lk(g_rageMtx);
        float step = 1.0f / (1.0f + smooth * 0.10f);
        q = Quaternion::Slerp(g_rageLook, q, step);
    }

    // ── Tulis ke shared state ──
    {
        std::lock_guard<std::mutex> lk(g_rageMtx);
        g_rageLook        = q;
        g_rageTX          = bestTgt.x;
        g_rageTY          = bestTgt.y;
        g_rageTZ          = bestTgt.z;
        g_rageLocalPlayer = localPlayer;
        g_rageHasTarget   = true;
    }

    // ── Collider lock 0x80 (terbukti di aimbot_drag.h) ──
    uintptr_t hc = Memory::ReadPtr(bestEnemy + Offsets::AimVisible);
    if (hc > 0x1000000) {
        bool kn  = Memory::Read<bool>(bestEnemy + 0x7C);
        uintptr_t cur = Memory::ReadPtr(bestEnemy + 0x80);
        if (!kn && cur != hc)
            Memory::Write<uintptr_t>(bestEnemy + 0x80, hc);
    }
}
