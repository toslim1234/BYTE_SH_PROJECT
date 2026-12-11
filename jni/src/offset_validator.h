#pragma once
#include <cstdint>
#include <cstdio>
#include <cmath>
#include "offset.h"

// ─────────────────────────────────────────────────────────────────
// OFFSET VALIDATOR — uji SEMUA offset di runtime
// Mode otomatis mengikuti Is32Bit (deteksi ELF class di GetProses):
//   64-bit : OLD (nilai lama 64-bit)  vs  NEW (dump freefiremax 2026-12-04)
//   32-bit : OLD (nilai lama 64-bit)  vs  NEW (referensi struktur 32-bit)
// Hasil ditulis ke /sdcard/meulog.txt lewat WriteLog().
// Penanda:
//   [OK]    old & new sama-sama valid
//   [OLD!]  hanya nilai LAMA yang valid
//   [NEW!]  hanya nilai BARU yang valid  (angka lama harus diganti)
//   [FAIL]  dua-duanya tidak valid       (base salah / beda versi)
//   [SKIP]  base chain tidak ter-resolve (game belum siap)
//   (64bit) dibaca valid sebagai 64-bit  (pointer utuh)
//   (32bit) dibaca valid sebagai 32-bit  (bukan pointer / harus 32)
// ─────────────────────────────────────────────────────────────────

namespace OffsetsDump {
    // ── MATCH ──
    constexpr uintptr_t InitBase          = 0xAD68E18;
    constexpr uintptr_t StaticClass       = 0xb8;
    constexpr uintptr_t BaseGame          = 0x0;
    constexpr uintptr_t CurrentMatch      = 0x90;
    constexpr uintptr_t MatchStatus       = 0xcc;
    constexpr uintptr_t LocalPlayer       = 0xd8;
    constexpr uintptr_t DictionaryEntities= 0xc0;
    constexpr uintptr_t CurrentObserver   = 0x100;
    constexpr uintptr_t ObserverPlayer    = 0x30;
    // ── PLAYER ──
    constexpr uintptr_t Player_IsDead     = 0xB0;
    constexpr uintptr_t Player_Name       = 0x410;
    constexpr uintptr_t Player_Data       = 0x70;
    constexpr uintptr_t player_datav1     = 0x70;
    constexpr uintptr_t Player_ShadowBase = 0x24C0;
    constexpr uintptr_t XPose             = 0x0;
    constexpr uintptr_t IsClientBot       = 0x450;
    constexpr uintptr_t PlayerID          = 0x3B8;
    // ── AVATAR ──
    constexpr uintptr_t AvatarManager     = 0x780;
    constexpr uintptr_t Avatar            = 0x138;
    constexpr uintptr_t Avatar_IsVisible  = 0x101;
    constexpr uintptr_t Avatar_Data       = 0x28;
    constexpr uintptr_t Avatar_Data_IsTeam= 0x81;
    // ── CAMERA ──
    constexpr uintptr_t FollowCamera      = 0x698;
    constexpr uintptr_t Camera            = 0x30;
    constexpr uintptr_t AimRotation       = 0x5B4;
    constexpr uintptr_t MainCameraTransform=0x3F8;
    constexpr uintptr_t ViewMatrix        = 0x100;
    // ── WEAPON ──
    constexpr uintptr_t Weapon            = 0x610;
    constexpr uintptr_t WeaponData        = 0xA0;
    constexpr uintptr_t WeaponName        = 0x38;
    constexpr uintptr_t WeaponRecoil      = 0x20;
    // ── SILENT AIM ──
    constexpr uintptr_t sAim1             = 0xE60;
    constexpr uintptr_t sAim2             = 0x858;
    constexpr uintptr_t sAim3             = 0x4C;
    constexpr uintptr_t sAim4             = 0x40;
    constexpr uintptr_t AimVisible        = 0x748;
    constexpr uintptr_t LockedAimingCollider = 0x98;
    // ── WEAPON INFO ──
    constexpr uintptr_t UnkPlayerWeaponInfoClass = 0x3DC;
    constexpr uintptr_t WeaponOnHand      = 0x4C;
    constexpr uintptr_t WeaponInfo        = 0xAC;
    constexpr uintptr_t WeaponID          = 0x28;
    // ── BONES LIST ──
    constexpr uintptr_t Bone_Head         = 0x6A0;
    constexpr uintptr_t Bone_Neck         = 0x6B0;
    constexpr uintptr_t Bone_Hip          = 0x6A8;
    constexpr uintptr_t Bone_Pelvis       = 0x0;
    constexpr uintptr_t Bone_Root         = 0x6B8;
    constexpr uintptr_t Bone_LeftShoulder = 0x6A8;
    constexpr uintptr_t Bone_RightShoulder= 0x6B0;
    constexpr uintptr_t Bone_LeftElbow    = 0x6C8;
    constexpr uintptr_t Bone_RightElbow   = 0x6D0;
    constexpr uintptr_t Bone_LeftHand     = 0x698;
    constexpr uintptr_t Bone_RightHand    = 0x0;
    constexpr uintptr_t Bone_RightWrist   = 0x690;
    constexpr uintptr_t Bone_LeftWrist    = 0x638;
    constexpr uintptr_t Bone_LeftCalf     = 0x678;
    constexpr uintptr_t Bone_RightCalf    = 0x670;
    constexpr uintptr_t Bone_LeftFoot     = 0x6D0;
    constexpr uintptr_t Bone_RightFoot    = 0x6D8;
    constexpr uintptr_t Bone_LeftAnkle    = 0x6C0;
    constexpr uintptr_t Bone_RightAnkle   = 0x6C8;
    constexpr uintptr_t Bone_Spine        = 0x650;
    constexpr uintptr_t Bone_RightWristJoint = 0x6B8;
    constexpr uintptr_t Bone_LeftWristJoint  = 0x6C0;
    // ── BIG HIT ──
    constexpr uintptr_t PlayerAttributes  = 0x770;
    constexpr uintptr_t BuffDamage        = 0x178;
}

namespace OffsetsDump32 {
    // ── STRUKTUR 32-BIT (referensi project 32-bit, game yang sama) ──
    // Catatan: InitBase butuh DOUBLE-DEREFERENCE di 32-bit
    constexpr uintptr_t InitBase          = 0xA342EFC;
    constexpr uintptr_t StaticClass       = 0x5C;
    constexpr uintptr_t BaseGame          = 0x0;
    constexpr uintptr_t CurrentMatch      = 0x50;
    constexpr uintptr_t MatchStatus       = 0x8C;
    constexpr uintptr_t LocalPlayer       = 0x94;
    constexpr uintptr_t DictionaryEntities= 0x68;
    constexpr uintptr_t CurrentObserver   = 0xB4;
    constexpr uintptr_t ObserverPlayer    = 0x28;
    // ── PLAYER ──
    constexpr uintptr_t Player_IsDead     = 0x50;
    constexpr uintptr_t Player_Name       = 0x31C;
    constexpr uintptr_t Player_Data       = 0x48;
    constexpr uintptr_t player_datav1     = 0x48;
    constexpr uintptr_t Player_ShadowBase = 0x1A60;
    constexpr uintptr_t XPose             = 0x78;
    constexpr uintptr_t IsClientBot       = 0x324;
    constexpr uintptr_t PlayerID          = 0x268;
    // ── AVATAR ──
    constexpr uintptr_t AvatarManager     = 0x504;
    constexpr uintptr_t Avatar            = 0xA8;
    constexpr uintptr_t Avatar_IsVisible  = 0x95;
    constexpr uintptr_t Avatar_Data       = 0x14;
    constexpr uintptr_t Avatar_Data_IsTeam= 0x59;
    // ── CAMERA ──
    constexpr uintptr_t FollowCamera      = 0x494;
    constexpr uintptr_t Camera            = 0x18;
    constexpr uintptr_t AimRotation       = 0x12C4;
    constexpr uintptr_t MainCameraTransform=0x28C;
    constexpr uintptr_t ViewMatrix        = 0xE8;
    // ── WEAPON ──
    constexpr uintptr_t Weapon            = 0x434;
    constexpr uintptr_t WeaponData        = 0x58;
    constexpr uintptr_t WeaponName        = 0x38;   // TBD: belum dikonfirmasi
    constexpr uintptr_t WeaponRecoil      = 0xC;
    // ── SILENT AIM ──
    constexpr uintptr_t sAim1             = 0x58C;
    constexpr uintptr_t sAim2             = 0x9D0;
    constexpr uintptr_t sAim3             = 0x38;
    constexpr uintptr_t sAim4             = 0x2C;
    constexpr uintptr_t AimVisible        = 0x0;    // TBD: belum dikonfirmasi
    constexpr uintptr_t LockedAimingCollider = 0x54;
    // ── WEAPON INFO ──
    constexpr uintptr_t UnkPlayerWeaponInfoClass = 0x4A8;
    constexpr uintptr_t WeaponOnHand      = 0x54;
    constexpr uintptr_t WeaponInfo        = 0x64;
    constexpr uintptr_t WeaponID          = 0x10;
    // ── BONES LIST 32-BIT ──
    constexpr uintptr_t Bone_Head         = 0x49C;
    constexpr uintptr_t Bone_Neck         = 0x4A4;
    constexpr uintptr_t Bone_Hip          = 0x4A0;
    constexpr uintptr_t Bone_Pelvis       = 0x0;
    constexpr uintptr_t Bone_Root         = 0x4B0;
    constexpr uintptr_t Bone_LeftShoulder = 0x4D0;
    constexpr uintptr_t Bone_RightShoulder= 0x4D4;
    constexpr uintptr_t Bone_LeftElbow    = 0x4E4;
    constexpr uintptr_t Bone_RightElbow   = 0x4E0;
    constexpr uintptr_t Bone_LeftHand     = 0x4C4;
    constexpr uintptr_t Bone_RightHand    = 0x498;
    constexpr uintptr_t Bone_RightWrist   = 0x4D8;
    constexpr uintptr_t Bone_LeftWrist    = 0x4DC;
    constexpr uintptr_t Bone_LeftCalf     = 0x4B4;
    constexpr uintptr_t Bone_RightCalf    = 0x4B0;
    constexpr uintptr_t Bone_LeftFoot     = 0x4C0;
    constexpr uintptr_t Bone_RightFoot    = 0x4C4;
    constexpr uintptr_t Bone_LeftAnkle    = 0x4B8;
    constexpr uintptr_t Bone_RightAnkle   = 0x4BC;
    constexpr uintptr_t Bone_Spine        = 0x4A4;
    constexpr uintptr_t Bone_RightWristJoint = 0x4D8;
    constexpr uintptr_t Bone_LeftWristJoint  = 0x4DC;
    // ── BIG HIT ──
    constexpr uintptr_t PlayerAttributes  = 0x500;
    constexpr uintptr_t BuffDamage        = 0x0;    // TBD: belum dikonfirmasi
    // ── STRING/TRANSFORM 32-BIT ──
    constexpr uintptr_t Il2CppString_Length = 0x8;
    constexpr uintptr_t Il2CppString_Chars  = 0xC;
    constexpr uintptr_t Transform_Component = 0x8;
    constexpr uintptr_t Camera_IntPtr       = 0x8;
}

namespace OffsetVal {

enum BaseKind {
    BK_IL2CPP, BK_GAMEFACADE, BK_STATIC, BK_CURRENTGAME, BK_MATCH,
    BK_OBSERVER, BK_PLAYER, BK_LOCALPLAYER, BK_AVATARMGR, BK_AVATAR,
    BK_AVATARDATA, BK_CAMFOLLOW, BK_CAMERA, BK_CAMERABASE, BK_WEAPON,
    BK_WEAPONDATA, BK_AIMINFO, BK_SHADOW, BK_UNKWEAPON, BK_ATTR
};

enum ValKind {
    VK_PTR, VK_PTR_NULL, VK_BOOL, VK_INT, VK_FLOAT,
    VK_FLOAT3, VK_FLOAT4, VK_MATRIX, VK_CONST
};

struct Entry {
    const char* name;
    int         base;
    int         kind;
    uintptr_t   oldV;      // nilai lama 64-bit (yang dipakai kernel sebelumnya)
    uintptr_t   newV;      // nilai NEW 64-bit (dump 2026-12-04)
    bool        inDump;
    uintptr_t   newV32;    // nilai NEW 32-bit (referensi struktur 32-bit)
    bool        inDump32;
};

static const Entry kEntries[] = {
    {"InitBase",               BK_IL2CPP,     VK_PTR,      Offsets::InitBase,                OffsetsDump::InitBase,           true,  OffsetsDump32::InitBase,            true},
    {"StaticClass",            BK_GAMEFACADE, VK_PTR,      0xb8,                              OffsetsDump::StaticClass,        true,  OffsetsDump32::StaticClass,         true},
    {"BaseGame",               BK_STATIC,     VK_PTR,      0x0,                               OffsetsDump::BaseGame,           true,  OffsetsDump32::BaseGame,            true},
    {"CurrentMatch",           BK_CURRENTGAME,VK_PTR,      0x90,                              OffsetsDump::CurrentMatch,       true,  OffsetsDump32::CurrentMatch,        true},
    {"MatchStatus",            BK_MATCH,      VK_INT,      0xcc,                              OffsetsDump::MatchStatus,        true,  OffsetsDump32::MatchStatus,         true},
    {"LocalPlayer",            BK_MATCH,      VK_PTR,      0xd8,                              OffsetsDump::LocalPlayer,        true,  OffsetsDump32::LocalPlayer,         true},
    {"DictionaryEntities",     BK_CURRENTGAME,VK_PTR,      0xc0,                              OffsetsDump::DictionaryEntities, true,  OffsetsDump32::DictionaryEntities,  true},
    {"CurrentObserver",        BK_CURRENTGAME,VK_PTR,      0x100,                             OffsetsDump::CurrentObserver,    true,  OffsetsDump32::CurrentObserver,     true},
    {"ObserverPlayer",         BK_OBSERVER,   VK_PTR,      0x30,                              OffsetsDump::ObserverPlayer,     true,  OffsetsDump32::ObserverPlayer,      true},
    {"Player_IsDead",          BK_PLAYER,     VK_BOOL,     0xB0,                              OffsetsDump::Player_IsDead,      true,  OffsetsDump32::Player_IsDead,       true},
    {"Player_Name",            BK_PLAYER,     VK_PTR,      0x408,                             OffsetsDump::Player_Name,        true,  OffsetsDump32::Player_Name,         true},
    {"Player_Data",            BK_PLAYER,     VK_PTR,      0xBC,                              OffsetsDump::Player_Data,        true,  OffsetsDump32::Player_Data,         true},
    {"player_datav1",          BK_PLAYER,     VK_PTR,      0x44,                              OffsetsDump::player_datav1,      true,  OffsetsDump32::player_datav1,       true},
    {"Player_ShadowBase",      BK_PLAYER,     VK_PTR,      0x2290,                            OffsetsDump::Player_ShadowBase,  true,  OffsetsDump32::Player_ShadowBase,   true},
    {"KnockState",             BK_SHADOW,     VK_BOOL,     0x80,                              0x80,                            true,  0x0,                               false},
    {"XPose",                  BK_PLAYER,     VK_CONST,    0x0,                               OffsetsDump::XPose,              true,  OffsetsDump32::XPose,               true},
    {"IsClientBot",            BK_PLAYER,     VK_BOOL,     0x450,                             OffsetsDump::IsClientBot,        true,  OffsetsDump32::IsClientBot,         true},
    {"PlayerID",               BK_PLAYER,     VK_INT,      0x3B8,                             OffsetsDump::PlayerID,           true,  OffsetsDump32::PlayerID,            true},
    {"AvatarManager",          BK_PLAYER,     VK_PTR,      0x778,                             OffsetsDump::AvatarManager,      true,  OffsetsDump32::AvatarManager,       true},
    {"Avatar",                 BK_AVATARMGR,  VK_PTR,      0x138,                             OffsetsDump::Avatar,             true,  OffsetsDump32::Avatar,              true},
    {"Avatar_IsVisible",       BK_AVATAR,     VK_BOOL,     0x74,                              OffsetsDump::Avatar_IsVisible,   true,  OffsetsDump32::Avatar_IsVisible,    true},
    {"Avatar_Data",            BK_AVATAR,     VK_PTR,      0x10,                              OffsetsDump::Avatar_Data,        true,  OffsetsDump32::Avatar_Data,         true},
    {"Avatar_Data_IsTeam",     BK_AVATARDATA, VK_BOOL,     0x81,                              OffsetsDump::Avatar_Data_IsTeam, true,  OffsetsDump32::Avatar_Data_IsTeam,  true},
    {"FollowCamera",           BK_PLAYER,     VK_PTR,      0x698,                             OffsetsDump::FollowCamera,       true,  OffsetsDump32::FollowCamera,        true},
    {"Camera",                 BK_CAMFOLLOW,  VK_PTR,      0x30,                              OffsetsDump::Camera,             true,  OffsetsDump32::Camera,              true},
    {"Camera_IntPtr",          BK_CAMERA,     VK_PTR,      0x10,                              0x10,                            true,  OffsetsDump32::Camera_IntPtr,        true},
    {"ViewMatrix",             BK_CAMERABASE, VK_MATRIX,   0x100,                             OffsetsDump::ViewMatrix,         true,  OffsetsDump32::ViewMatrix,          true},
    {"AimRotation",            BK_LOCALPLAYER,VK_FLOAT4,   0x5b4,                             OffsetsDump::AimRotation,        true,  OffsetsDump32::AimRotation,         true},
    {"MainCameraTransform",    BK_PLAYER,     VK_PTR,      0x3F0,                             OffsetsDump::MainCameraTransform,true, OffsetsDump32::MainCameraTransform, true},
    {"Weapon",                 BK_PLAYER,     VK_PTR,      0x608,                             OffsetsDump::Weapon,             true,  OffsetsDump32::Weapon,              true},
    {"WeaponData",             BK_WEAPON,     VK_PTR,      0xA0,                              OffsetsDump::WeaponData,         true,  OffsetsDump32::WeaponData,          true},
    {"WeaponName",             BK_WEAPONDATA, VK_PTR,      0x38,                              OffsetsDump::WeaponName,         true,  0x0,                               false},
    {"WeaponRecoil",           BK_WEAPON,     VK_FLOAT,    0x20,                              OffsetsDump::WeaponRecoil,       true,  OffsetsDump32::WeaponRecoil,        true},
    {"sAim1",                  BK_LOCALPLAYER,VK_PTR,      0xE58,                             OffsetsDump::sAim1,              true,  OffsetsDump32::sAim1,               true},
    {"sAim2",                  BK_LOCALPLAYER,VK_PTR_NULL, 0x850,                             OffsetsDump::sAim2,              true,  OffsetsDump32::sAim2,               true},
    {"sAim3",                  BK_AIMINFO,    VK_FLOAT3,   0x4c,                              OffsetsDump::sAim3,              true,  OffsetsDump32::sAim3,               true},
    {"sAim4",                  BK_AIMINFO,    VK_FLOAT3,   0x40,                              OffsetsDump::sAim4,              true,  OffsetsDump32::sAim4,               true},
    {"AimVisible",             BK_PLAYER,     VK_PTR_NULL, 0x740,                             OffsetsDump::AimVisible,         true,  0x0,                               false},
    {"LockedAimingCollider",   BK_PLAYER,     VK_PTR_NULL, 0x98,                              OffsetsDump::LockedAimingCollider,true, OffsetsDump32::LockedAimingCollider,true},
    {"UnkPlayerWeaponInfoClass",BK_PLAYER,    VK_PTR,      0x3dc,                             OffsetsDump::UnkPlayerWeaponInfoClass, true, OffsetsDump32::UnkPlayerWeaponInfoClass, true},
    {"WeaponOnHand",           BK_UNKWEAPON,  VK_PTR,      0x4c,                              OffsetsDump::WeaponOnHand,       true,  OffsetsDump32::WeaponOnHand,        true},
    {"WeaponInfo",             BK_UNKWEAPON,  VK_PTR,      0xAC,                              OffsetsDump::WeaponInfo,         true,  OffsetsDump32::WeaponInfo,          true},
    {"WeaponID",               BK_UNKWEAPON,  VK_INT,      0x28,                              OffsetsDump::WeaponID,           true,  OffsetsDump32::WeaponID,            true},
    {"PlayerAttributes",       BK_PLAYER,     VK_PTR,      0x770,                             OffsetsDump::PlayerAttributes,   true,  OffsetsDump32::PlayerAttributes,    true},
    {"BuffDamage",             BK_ATTR,       VK_FLOAT,    0x178,                             OffsetsDump::BuffDamage,         true,  0x0,                               false},
    // ── BONES LIST ──
    {"Bone_Head",              BK_PLAYER,     VK_PTR,      0x6A8,                             OffsetsDump::Bone_Head,          true,  OffsetsDump32::Bone_Head,           true},
    {"Bone_Neck",              BK_PLAYER,     VK_PTR,      0x6A8,                             OffsetsDump::Bone_Neck,          true,  OffsetsDump32::Bone_Neck,           true},
    {"Bone_Spine",             BK_PLAYER,     VK_PTR,      0x6B8,                             OffsetsDump::Bone_Spine,         true,  OffsetsDump32::Bone_Spine,          true},
    {"Bone_Hip",               BK_PLAYER,     VK_PTR,      0x6B0,                             OffsetsDump::Bone_Hip,           true,  OffsetsDump32::Bone_Hip,            true},
    {"Bone_Root",              BK_PLAYER,     VK_PTR,      0x6D0,                             OffsetsDump::Bone_Root,          true,  OffsetsDump32::Bone_Root,           true},
    {"Bone_RightCalf",         BK_PLAYER,     VK_PTR,      0x6D8,                             OffsetsDump::Bone_RightCalf,     true,  OffsetsDump32::Bone_RightCalf,      true},
    {"Bone_LeftCalf",          BK_PLAYER,     VK_PTR,      0x6D8,                             OffsetsDump::Bone_LeftCalf,      true,  OffsetsDump32::Bone_LeftCalf,       true},
    {"Bone_RightFoot",         BK_PLAYER,     VK_PTR,      0x6F8,                             OffsetsDump::Bone_RightFoot,     true,  OffsetsDump32::Bone_RightFoot,      true},
    {"Bone_LeftFoot",          BK_PLAYER,     VK_PTR,      0x6F0,                             OffsetsDump::Bone_LeftFoot,      true,  OffsetsDump32::Bone_LeftFoot,       true},
    {"Bone_RightWrist",        BK_PLAYER,     VK_PTR,      0x720,                             OffsetsDump::Bone_RightWrist,    true,  OffsetsDump32::Bone_RightWrist,     true},
    {"Bone_LeftWrist",         BK_PLAYER,     VK_PTR,      0x728,                             OffsetsDump::Bone_LeftWrist,     true,  OffsetsDump32::Bone_LeftWrist,      true},
    {"Bone_LeftHand",          BK_PLAYER,     VK_PTR,      0x700,                             OffsetsDump::Bone_LeftHand,      true,  OffsetsDump32::Bone_LeftHand,       true},
    {"Bone_RightHand",         BK_PLAYER,     VK_PTR,      0x700,                             OffsetsDump::Bone_RightHand,     true,  OffsetsDump32::Bone_RightHand,      true},
    {"Bone_LeftShoulder",      BK_PLAYER,     VK_PTR,      0x710,                             OffsetsDump::Bone_LeftShoulder,  true,  OffsetsDump32::Bone_LeftShoulder,   true},
    {"Bone_RightShoulder",     BK_PLAYER,     VK_PTR,      0x718,                             OffsetsDump::Bone_RightShoulder, true,  OffsetsDump32::Bone_RightShoulder,  true},
    {"Bone_RightWristJoint",   BK_PLAYER,     VK_PTR,      0x720,                             OffsetsDump::Bone_RightWristJoint,true, OffsetsDump32::Bone_RightWristJoint,true},
    {"Bone_LeftWristJoint",    BK_PLAYER,     VK_PTR,      0x728,                             OffsetsDump::Bone_LeftWristJoint,true, OffsetsDump32::Bone_LeftWristJoint, true},
    {"Bone_LeftElbow",         BK_PLAYER,     VK_PTR,      0x738,                             OffsetsDump::Bone_LeftElbow,     true,  OffsetsDump32::Bone_LeftElbow,      true},
    {"Bone_RightElbow",        BK_PLAYER,     VK_PTR,      0x730,                             OffsetsDump::Bone_RightElbow,    true,  OffsetsDump32::Bone_RightElbow,     true},
    {"Bone_Pelvis",            BK_PLAYER,     VK_CONST,    0x0,                               OffsetsDump::Bone_Pelvis,        true,  OffsetsDump32::Bone_Pelvis,         true},
    {"Bone_Chest",             BK_PLAYER,     VK_PTR,      0x6B8,                             OffsetsDump::Bone_Spine,         true,  OffsetsDump32::Bone_Spine,          true},
    {"Bone_LeftHip",           BK_PLAYER,     VK_PTR,      0x6D8,                             0x0,                             false, OffsetsDump32::Bone_LeftCalf,       true}, // fallback = LeftCalf
    {"Bone_RightHip",          BK_PLAYER,     VK_PTR,      0x6D8,                             0x0,                             false, OffsetsDump32::Bone_RightCalf,      true}, // fallback = RightCalf
};

struct BasePair { uintptr_t oldB; uintptr_t newB; };

static inline BasePair ResolveBase(int kind, bool is32,
                                   uintptr_t il2cpp, uintptr_t gameFacade, uintptr_t staticGF,
                                   uintptr_t currentGame, uintptr_t currentMatch,
                                   uintptr_t localPlayer, uintptr_t enemy,
                                   uintptr_t observer, uintptr_t avatarMgrO, uintptr_t avatarMgrN,
                                   uintptr_t avatarO, uintptr_t avatarN,
                                   uintptr_t avatarDataO, uintptr_t avatarDataN,
                                   uintptr_t camFollowO, uintptr_t camFollowN,
                                   uintptr_t camO, uintptr_t camN,
                                   uintptr_t camBaseO, uintptr_t camBaseN,
                                   uintptr_t weaponO, uintptr_t weaponN,
                                   uintptr_t weaponDataO, uintptr_t weaponDataN,
                                   uintptr_t aimInfoO, uintptr_t aimInfoN,
                                   uintptr_t shadowO, uintptr_t shadowN,
                                   uintptr_t unkWeaponO, uintptr_t unkWeaponN,
                                   uintptr_t attrO, uintptr_t attrN)
{
    BasePair p{0, 0};
    // Chain versi NEW di-resolve penuh dari il2cpp + InitBase
    // (dump 64-bit ATAU referensi 32-bit, sesuai mode)
    uintptr_t initB = is32 ? OffsetsDump32::InitBase : OffsetsDump::InitBase;
    uintptr_t gfN   = Memory::ReadPtr(il2cpp + initB);
    if (is32 && gfN > 0x1000000) {
        // 32-bit: InitBase butuh double-dereference
        uintptr_t inner = Memory::ReadPtr(gfN);
        if (inner > 0x1000000) gfN = inner;
    }
    uintptr_t statB  = is32 ? OffsetsDump32::StaticClass    : OffsetsDump::StaticClass;
    uintptr_t baseB  = is32 ? OffsetsDump32::BaseGame       : OffsetsDump::BaseGame;
    uintptr_t matchB = is32 ? OffsetsDump32::CurrentMatch   : OffsetsDump::CurrentMatch;
    uintptr_t obsB   = is32 ? OffsetsDump32::CurrentObserver: OffsetsDump::CurrentObserver;
    uintptr_t statN  = gfN > 0x1000000 ? Memory::ReadPtr(gfN + statB) : 0;
    uintptr_t cgN    = statN > 0x1000000 ? Memory::ReadPtr(statN + baseB) : 0;
    uintptr_t matchN = cgN > 0x1000000 ? Memory::ReadPtr(cgN + matchB) : 0;
    uintptr_t obsN   = cgN > 0x1000000 ? Memory::ReadPtr(cgN + obsB) : 0;
    switch (kind) {
        case BK_IL2CPP:      p = {il2cpp, il2cpp}; break;
        case BK_GAMEFACADE:  p = {gameFacade, gfN}; break;
        case BK_STATIC:      p = {staticGF, statN}; break;
        case BK_CURRENTGAME: p = {currentGame, cgN}; break;
        case BK_MATCH:       p = {currentMatch, matchN}; break;
        case BK_OBSERVER:    p = {observer, obsN}; break;
        case BK_PLAYER:      p = {enemy, enemy}; break;
        case BK_LOCALPLAYER: p = {localPlayer, localPlayer}; break;
        case BK_AVATARMGR:   p = {avatarMgrO, avatarMgrN}; break;
        case BK_AVATAR:      p = {avatarO, avatarN}; break;
        case BK_AVATARDATA:  p = {avatarDataO, avatarDataN}; break;
        case BK_CAMFOLLOW:   p = {camFollowO, camFollowN}; break;
        case BK_CAMERA:      p = {camO, camN}; break;
        case BK_CAMERABASE:  p = {camBaseO, camBaseN}; break;
        case BK_WEAPON:      p = {weaponO, weaponN}; break;
        case BK_WEAPONDATA:  p = {weaponDataO, weaponDataN}; break;
        case BK_AIMINFO:     p = {aimInfoO, aimInfoN}; break;
        case BK_SHADOW:      p = {shadowO, shadowN}; break;
        case BK_UNKWEAPON:   p = {unkWeaponO, unkWeaponN}; break;
        case BK_ATTR:        p = {attrO, attrN}; break;
        default: break;
    }
    return p;
}

struct TestRes { bool ok; uint64_t u64; uint32_t u32; float f[4]; };

static inline TestRes TestValue(uintptr_t addr, int kind) {
    TestRes r{}; r.ok = false;
    if (addr < 0x1000000) return r;
    // Di proses 32-bit pointer 4 byte: jangan baca 8 byte (bisa nyerobot field sebelah)
    uint32_t u32 = (uint32_t)Memory::Read<uint32_t>(addr);
    uint64_t u64 = Is32Bit ? (uint64_t)u32 : (uint64_t)Memory::Read<uint64_t>(addr);
    r.u64 = u64; r.u32 = u32;
    switch (kind) {
        case VK_PTR:       r.ok = (u64 > 0x1000000ULL); break;
        case VK_PTR_NULL:  r.ok = (u64 == 0 || u64 > 0x1000000ULL); break;
        case VK_BOOL:      r.ok = (u32 <= 1); break;
        case VK_INT:       r.ok = true; break;
        case VK_FLOAT: {
            float f = Memory::Read<float>(addr);
            r.f[0] = f;
            r.ok = std::isfinite(f) && std::fabs(f) < 1e12f;
            break;
        }
        case VK_FLOAT3: {
            float f0 = Memory::Read<float>(addr), f1 = Memory::Read<float>(addr + 4), f2 = Memory::Read<float>(addr + 8);
            r.f[0] = f0; r.f[1] = f1; r.f[2] = f2;
            r.ok = std::isfinite(f0) && std::isfinite(f1) && std::isfinite(f2) &&
                   std::fabs(f0) < 1e9f && std::fabs(f1) < 1e9f && std::fabs(f2) < 1e9f;
            break;
        }
        case VK_FLOAT4: {
            float f0 = Memory::Read<float>(addr), f1 = Memory::Read<float>(addr + 4),
                  f2 = Memory::Read<float>(addr + 8), f3 = Memory::Read<float>(addr + 12);
            r.f[0] = f0; r.f[1] = f1; r.f[2] = f2; r.f[3] = f3;
            r.ok = std::isfinite(f0) && std::isfinite(f1) && std::isfinite(f2) && std::isfinite(f3);
            break;
        }
        case VK_MATRIX: {
            float m[16];
            if (Memory::ProcessRead(addr, m, sizeof(m), Memory::g_pid) != 0) { r.ok = false; break; }
            bool all = true;
            for (int i = 0; i < 16; i++) all = all && std::isfinite(m[i]);
            r.f[0] = m[0]; r.f[1] = m[15];
            r.ok = all;
            break;
        }
        case VK_CONST: r.ok = true; break;
        default: break;
    }
    return r;
}

static inline void LogEntry(const Entry& e, BasePair bp, bool is32,
                            int& okC, int& oldC, int& newC, int& failC, int& skipC) {
    if (bp.oldB == 0) {
        WriteLog("[SKIP] %-22s base chain kosong (game belum siap)", e.name);
        skipC++;
        return;
    }
    // Kolom NEW mengikuti ABI: dump 64-bit ATAU referensi 32-bit
    uintptr_t nv  = is32 ? e.newV32 : e.newV;
    bool      inD = is32 ? e.inDump32 : e.inDump;
    bool sameVal  = (e.oldV == nv);
    bool sameBase = (bp.oldB == bp.newB);
    bool doNew    = inD && !(sameVal && sameBase);
    TestRes o = TestValue(bp.oldB + e.oldV, e.kind);
    TestRes n{};
    if (doNew) n = TestValue(bp.newB + nv, e.kind);

    char dO[96], dN[96];
    auto desc = [&](char* out, const TestRes& r, int kind) {
        switch (kind) {
            case VK_PTR: case VK_PTR_NULL: {
                const char* tag = (r.u64 == 0) ? "null" : (r.u64 != r.u32 ? "64bit" : "32bit");
                snprintf(out, 96, "u64=0x%llX u32=0x%X (%s|%s)", (unsigned long long)r.u64, r.u32,
                         r.ok ? "OK" : "FAIL", tag);
                break;
            }
            case VK_BOOL:
                snprintf(out, 96, "val=%u (%s)", r.u32, r.ok ? "OK" : "FAIL");
                break;
            case VK_INT:
                snprintf(out, 96, "u64=%llu u32=%u (INFO)", (unsigned long long)r.u64, r.u32);
                break;
            case VK_FLOAT:
                snprintf(out, 96, "f=%.3f (%s)", r.f[0], r.ok ? "OK" : "FAIL");
                break;
            case VK_FLOAT3:
                snprintf(out, 96, "f=%.1f,%.1f,%.1f (%s)", r.f[0], r.f[1], r.f[2], r.ok ? "OK" : "FAIL");
                break;
            case VK_FLOAT4:
                snprintf(out, 96, "q=%.2f,%.2f,%.2f,%.2f (%s)", r.f[0], r.f[1], r.f[2], r.f[3], r.ok ? "OK" : "FAIL");
                break;
            case VK_MATRIX:
                snprintf(out, 96, "m0=%.2f m15=%.2f (%s)", r.f[0], r.f[1], r.ok ? "OK" : "FAIL");
                break;
            case VK_CONST:
                snprintf(out, 96, "CONST 0 (%s)", "INFO");
                break;
            default:
                snprintf(out, 96, "?");
                break;
        }
    };
    desc(dO, o, e.kind);
    if (doNew) desc(dN, n, e.kind);

    const char* status;
    if (e.kind == VK_CONST || e.kind == VK_INT) {
        status = "INFO";
    } else if (o.ok && ((sameVal && sameBase) || n.ok)) {
        status = "OK  ";
        okC++;
    } else if (o.ok && !n.ok) {
        status = "OLD!";
        oldC++;
    } else if (!o.ok && n.ok) {
        status = "NEW!";
        newC++;
    } else {
        status = "FAIL";
        failC++;
    }

    if (sameVal && sameBase) {
        WriteLog("[%s] %-22s OLD=0x%lX %s", status, e.name, (unsigned long)e.oldV, dO);
    } else if (!inD) {
        WriteLog("[%s] %-22s OLD=0x%lX %s | NEW: tidak ada di dump %s",
                 status, e.name, (unsigned long)e.oldV, dO, is32 ? "32-bit" : "64-bit");
    } else {
        WriteLog("[%s] %-22s OLD=0x%lX %s | NEW=0x%lX %s", status, e.name,
                 (unsigned long)e.oldV, dO, (unsigned long)nv, dN);
    }
}

static inline void RunOffsetValidation(
    uintptr_t il2cpp, uintptr_t gameFacade, uintptr_t staticGF,
    uintptr_t currentGame, uintptr_t currentMatch,
    uintptr_t localPlayer, uintptr_t enemy)
{
    bool is32 = Is32Bit;
    WriteLog("========================================================");
    WriteLog("===== OFFSET VALIDATION (MODE: %s) =====", is32 ? "32-BIT" : "64-BIT");
    if (is32) {
        WriteLog("Kolom NEW = referensi struktur 32-bit | Kolom OLD = angka lama 64-bit");
        WriteLog("(OLD yang FAIL + NEW yang OK = angka itu harus diganti ke nilai 32-bit)");
    } else {
        WriteLog("Kolom NEW = dump freefiremax 2026-12-04 | Kolom OLD = angka lama kernel");
    }
    WriteLog("il2cpp=0x%llX gameFacade=0x%llX static=0x%llX", (unsigned long long)il2cpp,
             (unsigned long long)gameFacade, (unsigned long long)staticGF);
    WriteLog("currentGame=0x%llX currentMatch=0x%llX", (unsigned long long)currentGame,
             (unsigned long long)currentMatch);
    WriteLog("localPlayer=0x%llX enemy=0x%llX", (unsigned long long)localPlayer,
             (unsigned long long)enemy);

    // Helper: pilih nilai dump 64-bit ATAU referensi 32-bit sesuai mode
    #define N32(x) (is32 ? OffsetsDump32::x : OffsetsDump::x)

    uintptr_t observer   = Memory::ReadPtr(currentGame + (is32 ? OffsetsDump32::CurrentObserver : 0x100));
    uintptr_t avatarMgrO = Memory::ReadPtr(enemy + 0x778);
    uintptr_t avatarMgrN = Memory::ReadPtr(enemy + N32(AvatarManager));
    uintptr_t avatarO    = avatarMgrO > 0x1000000 ? Memory::ReadPtr(avatarMgrO + 0x138) : 0;
    uintptr_t avatarN    = avatarMgrN > 0x1000000 ? Memory::ReadPtr(avatarMgrN + N32(Avatar)) : 0;
    uintptr_t avatarDataO= avatarO > 0x1000000 ? Memory::ReadPtr(avatarO + 0x10) : 0;
    uintptr_t avatarDataN= avatarN > 0x1000000 ? Memory::ReadPtr(avatarN + N32(Avatar_Data)) : 0;
    uintptr_t camFollowO = Memory::ReadPtr(localPlayer + 0x698);
    uintptr_t camFollowN = Memory::ReadPtr(localPlayer + N32(FollowCamera));
    uintptr_t camO       = camFollowO > 0x1000000 ? Memory::ReadPtr(camFollowO + 0x30) : 0;
    uintptr_t camN       = camFollowN > 0x1000000 ? Memory::ReadPtr(camFollowN + N32(Camera)) : 0;
    uintptr_t camBaseO   = camO > 0x1000000 ? Memory::ReadPtr(camO + 0x10) : 0;
    uintptr_t camBaseN   = camN > 0x1000000 ? Memory::ReadPtr(camN + (is32 ? OffsetsDump32::Camera_IntPtr : 0x10)) : 0;
    uintptr_t weaponO    = Memory::ReadPtr(enemy + 0x608);
    uintptr_t weaponN    = Memory::ReadPtr(enemy + N32(Weapon));
    uintptr_t weaponDataO= weaponO > 0x1000000 ? Memory::ReadPtr(weaponO + 0xA0) : 0;
    uintptr_t weaponDataN= weaponN > 0x1000000 ? Memory::ReadPtr(weaponN + N32(WeaponData)) : 0;
    uintptr_t aimInfoO   = Memory::ReadPtr(localPlayer + 0xE58);
    uintptr_t aimInfoN   = Memory::ReadPtr(localPlayer + N32(sAim1));
    uintptr_t shadowO    = Memory::ReadPtr(enemy + 0x2290);
    uintptr_t shadowN    = Memory::ReadPtr(enemy + N32(Player_ShadowBase));
    uintptr_t unkWeaponO = Memory::ReadPtr(enemy + 0x3DC);
    uintptr_t unkWeaponN = Memory::ReadPtr(enemy + N32(UnkPlayerWeaponInfoClass));
    uintptr_t attrO      = Memory::ReadPtr(enemy + 0x770);
    uintptr_t attrN      = Memory::ReadPtr(enemy + N32(PlayerAttributes));

    int okC = 0, oldC = 0, newC = 0, failC = 0, skipC = 0;

    for (const Entry& e : kEntries) {
        BasePair bp = ResolveBase(e.base, is32, il2cpp, gameFacade, staticGF,
                                  currentGame, currentMatch, localPlayer, enemy,
                                  observer, avatarMgrO, avatarMgrN,
                                  avatarO, avatarN, avatarDataO, avatarDataN,
                                  camFollowO, camFollowN, camO, camN,
                                  camBaseO, camBaseN, weaponO, weaponN,
                                  weaponDataO, weaponDataN, aimInfoO, aimInfoN,
                                  shadowO, shadowN, unkWeaponO, unkWeaponN,
                                  attrO, attrN);
        LogEntry(e, bp, is32, okC, oldC, newC, failC, skipC);
    }

    #undef N32

    // ── Il2CppString (Player_Name) ── (layout 64: len 0x10/chars 0x14 | 32: len 0x8/chars 0xC)
    uintptr_t strO   = Memory::ReadPtr(enemy + 0x408);
    uintptr_t strN   = Memory::ReadPtr(enemy + (is32 ? OffsetsDump32::Player_Name : OffsetsDump::Player_Name));
    uintptr_t lenOff = is32 ? (uintptr_t)OffsetsDump32::Il2CppString_Length : 0x10;
    uintptr_t chrOff = is32 ? (uintptr_t)OffsetsDump32::Il2CppString_Chars  : 0x14;
    uint32_t lenO  = strO > 0x1000000 ? Memory::Read<uint32_t>(strO + 0x10) : 0;
    uint32_t lenN  = strN > 0x1000000 ? Memory::Read<uint32_t>(strN + lenOff) : 0;
    WriteLog("[%s] Il2CppString        OLD=str=0x%llX len=%u | NEW=str=0x%llX len=%u",
             ((lenO > 0 && lenO < 200) || (lenN > 0 && lenN < 200)) ? "OK  " : "FAIL",
             (unsigned long long)strO, lenO,
             (unsigned long long)strN, lenN);
    WriteLog("[INFO] Il2CppString layout: OLD len@0x10 chars@0x14 | NEW len@0x%lX chars@0x%lX",
             (unsigned long)lenOff, (unsigned long)chrOff);

    // ── Transform chain dari Bone_Head ── (komponen 64: 0x10 | 32: 0x8)
    uintptr_t boneO = Memory::ReadPtr(enemy + 0x6A8);
    uintptr_t boneN = Memory::ReadPtr(enemy + (is32 ? OffsetsDump32::Bone_Head : OffsetsDump::Bone_Head));
    uintptr_t trO   = boneO > 0x1000000 ? Memory::ReadPtr(boneO + 0x10) : 0;
    uintptr_t trN   = boneN > 0x1000000 ? Memory::ReadPtr(boneN + (is32 ? OffsetsDump32::Transform_Component : 0x10)) : 0;
    WriteLog("[%s] Transform (bone+comp) OLD=0x%llX -> 0x%llX | NEW=0x%llX -> 0x%llX",
             (trN > 0x1000000) ? "OK  " : "FAIL",
             (unsigned long long)boneO, (unsigned long long)trO,
             (unsigned long long)boneN, (unsigned long long)trN);

    // ── Offset tanpa base di chain ──
    WriteLog("[INFO] TimerPtr/Timer (64: 0x20/0x2C | 32: 0x10/0x24): base TimerService tidak ada di chain, cek manual");
    WriteLog("[INFO] Football/RUDP: base tidak ada di chain (fitur lain), cek manual");

    WriteLog("===== RINGKASAN (%s): TOTAL=%d | OK=%d | OLD benar=%d | NEW benar=%d | FAIL=%d | SKIP=%d =====",
             is32 ? "32-BIT" : "64-BIT",
             (int)(sizeof(kEntries) / sizeof(kEntries[0])), okC, oldC, newC, failC, skipC);
    WriteLog("========================================================");
}

} // namespace OffsetVal
