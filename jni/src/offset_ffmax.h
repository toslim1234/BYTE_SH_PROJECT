#pragma once
#include <cstdint>

namespace Offsets_FFMax {
// ── INITBASE ──
constexpr uintptr_t InitBase = 0xAD68E18;

// ── MATCH ──
constexpr uintptr_t CurrentMatch = 0x90;
constexpr uintptr_t MatchStatus = 0xCC;
constexpr uintptr_t LocalPlayer = 0xD8;
constexpr uintptr_t DictionaryEntities = 0xC0;
constexpr uintptr_t CurrentObserver = 0x100;
constexpr uintptr_t ObserverPlayer = 0x30;

// ── PLAYER ──
constexpr uintptr_t Player_IsDead = 0xB0;
constexpr uintptr_t Player_Name = 0x410;
constexpr uintptr_t Player_Data = 0x70;
constexpr uintptr_t player_datav1 = 0x70;
constexpr uintptr_t Player_ShadowBase = 0x24C0;
constexpr uintptr_t XPose = 0x0;
constexpr uintptr_t IsClientBot = 0x450;
constexpr uintptr_t PlayerID = 0x3B8;

// ── AVATAR ──
constexpr uintptr_t AvatarManager = 0x780;
constexpr uintptr_t Avatar = 0x138;
constexpr uintptr_t Avatar_IsVisible = 0x101;
constexpr uintptr_t Avatar_Data = 0x28;
constexpr uintptr_t Avatar_Data_IsTeam = 0x81;

// ── CAMERA ──
constexpr uintptr_t FollowCamera = 0x698;
constexpr uintptr_t Camera = 0x30;
constexpr uintptr_t AimRotation = 0x5B4;
constexpr uintptr_t MainCameraTransform = 0x3F8;
constexpr uintptr_t ViewMatrix = 0x100;

// ── WEAPON ──
constexpr uintptr_t Weapon = 0x610;
constexpr uintptr_t WeaponData = 0xA0;
constexpr uintptr_t WeaponName = 0x38;
constexpr uintptr_t WeaponRecoil = 0x20;

// ── SILENT AIM ──
constexpr uintptr_t sAim1 = 0xE60;
constexpr uintptr_t sAim2 = 0x858;
constexpr uintptr_t sAim3 = 0x4C;
constexpr uintptr_t sAim4 = 0x40;
constexpr uintptr_t AimVisible = 0x748;
constexpr uintptr_t LockedAimingCollider = 0x98;

// ── TIMER/SPEED ──
constexpr uintptr_t TimerPtr = 0x20;
constexpr uintptr_t Timer = 0x2C;

// ── WEAPON INFO ──
constexpr uintptr_t UnkPlayerWeaponInfoClass = 0x3DC;
constexpr uintptr_t WeaponOnHand = 0x4C;
constexpr uintptr_t WeaponInfo = 0xAC;
constexpr uintptr_t WeaponID = 0x28;

constexpr uintptr_t Bone_Head = 0x6A8;
constexpr uintptr_t Bone_Neck = 0x6B8;
constexpr uintptr_t Bone_Hip = 0x6B0;
constexpr uintptr_t Bone_Pelvis = 0x6C0;
constexpr uintptr_t Bone_Root = 0x6D0;
constexpr uintptr_t Bone_LeftShoulder = 0x710;
constexpr uintptr_t Bone_RightShoulder = 0x718;
constexpr uintptr_t Bone_LeftElbow = 0x738;
constexpr uintptr_t Bone_RightElbow = 0x730;
constexpr uintptr_t Bone_LeftHand = 0x728;
constexpr uintptr_t Bone_RightHand = 0x720;
constexpr uintptr_t Bone_RightWrist = 0x720;
constexpr uintptr_t Bone_LeftWrist = 0x728;
constexpr uintptr_t Bone_LeftCalf = 0x6D8;
constexpr uintptr_t Bone_RightCalf = 0x6D8;
constexpr uintptr_t Bone_LeftFoot = 0x6F0;
constexpr uintptr_t Bone_RightFoot = 0x6F8;
constexpr uintptr_t Bone_LeftAnkle = 0x6E0;
constexpr uintptr_t Bone_RightAnkle = 0x6E8;

// Alias tambahan (wajib di bawah daftar bone utama & pakai awalan Bone_)
constexpr uintptr_t Bone_Spine = Bone_Neck;
constexpr uintptr_t Bone_Chest = Bone_Spine;
constexpr uintptr_t Bone_RightWristJoint = Bone_RightWrist;
constexpr uintptr_t Bone_LeftWristJoint = Bone_LeftWrist;
constexpr uintptr_t Bone_LeftHip = Bone_LeftCalf;
constexpr uintptr_t Bone_RightHip = Bone_RightCalf;

          /*/ ── BONES LIST ──
    constexpr uintptr_t Bone_Head = 0x6A8;
    constexpr uintptr_t Bone_Root = 0x6D0;
    constexpr uintptr_t Bone_LeftWrist = 0x728;
    constexpr uintptr_t Bone_Spine = 0x6B8;
    constexpr uintptr_t Bone_Hip = 0x6B0;
    constexpr uintptr_t Bone_Chest = 0x6B8;         // alias Spine (punggung/dada atas)
    constexpr uintptr_t Bone_Neck = 0x6A8;          // alias Head
    constexpr uintptr_t Bone_RightCalf = 0x6D8;
    constexpr uintptr_t Bone_LeftCalf = 0x6D8;
    constexpr uintptr_t Bone_RightFoot = 0x6F8;
    constexpr uintptr_t Bone_LeftFoot = 0x6F0;
    constexpr uintptr_t Bone_RightWrist = 0x720;
    constexpr uintptr_t Bone_LeftHand = 0x700;
    constexpr uintptr_t Bone_LeftSholder = 0x710;
    constexpr uintptr_t Bone_RightSholder = 0x718;
    constexpr uintptr_t Bone_RightWristJoint = 0x720; // fallback = RightWrist
    constexpr uintptr_t Bone_LeftWristJoint = 0x728;  // fallback = LeftWrist
    constexpr uintptr_t Bone_LeftElbow = 0x738;
    constexpr uintptr_t Bone_RightElbow = 0x730;
    constexpr uintptr_t Bone_Pelvis = 0x0;
    constexpr uintptr_t Bone_LeftShoulder = 0x710;
    constexpr uintptr_t Bone_RightShoulder = 0x718;
    constexpr uintptr_t Bone_LeftHip = 0x6D8;       // fallback = LeftCalf (paha kiri)
    constexpr uintptr_t Bone_RightHip = 0x6D8;      // fallback = RightCalf (paha kanan) */



    constexpr uintptr_t DeadState = Player_ShadowBase;
    constexpr uintptr_t KnockState = 0x80;
    constexpr uintptr_t IsKnocked_Flag = Player_IsDead;

    // ── TRANSFORM CHAIN ──
    constexpr uintptr_t Transform_Component = 0x10;
    constexpr uintptr_t Transform_Matrix = 0x38;
    constexpr uintptr_t Transform_MatrixWrite = 0x90;

    // ── CAMERA INTERNAL ──
    constexpr uintptr_t Camera_Component = 0x30;
    constexpr uintptr_t Camera_IntPtr = 0x10;

    // ── IL2CPP STRING 64-BIT ──
    constexpr uintptr_t Il2CppString_Length = 0x10;
    constexpr uintptr_t Il2CppString_Chars = 0x14;

    // ── MINIMAP TELEPORT ──
    constexpr uintptr_t UIInGameScene = 0x10;
    constexpr uintptr_t BigMapCtrl = 0x3C0;
    constexpr uintptr_t MapContentCtrl = 0x98;
    constexpr uintptr_t LocalMapMarkController = 0xE8;
    constexpr uintptr_t SelectedPos = 0xA0;

    // ── FOOTBALL ──
    constexpr uintptr_t Football = 0x1998;
    constexpr uintptr_t Football_HitTrigger = 0x19A0;
    constexpr uintptr_t Football_HitVelocity = 0x19A8;
    constexpr uintptr_t RUDP_C2S_GB_GP_Football_Hit = 1661;

    // ── STATIC ──
    constexpr uintptr_t StaticClass = 0xb8;
    constexpr uintptr_t BaseGame = 0x0;

    // ── BIG HIT / BUFF DAMAGE ──
    static inline uintptr_t PlayerAttributes = 0x770;
    static inline uintptr_t BuffDamage       = 0x178;
}





