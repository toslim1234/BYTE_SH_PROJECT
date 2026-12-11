#pragma once
#include <cstdint>

namespace Offsets_FF {
    // ==========================================
    // Real Free Fire Original (Standard) Offsets 64-Bit
    // ==========================================
    // Extra
    
    constexpr uintptr_t InitBase = 0xA85D8D0;
    constexpr uintptr_t StaticClass = 0xb8; // Wajib 0xB8 untuk 64-bit (0x5c di tool pinder karena hardcoded)
    constexpr uintptr_t BaseGame = 0x0; 

    constexpr uintptr_t CurrentMatch = 0x90;
    constexpr uintptr_t MatchStatus = 0xcc;
    constexpr uintptr_t LocalPlayer = 0xd8;
    constexpr uintptr_t DictionaryEntities = 0xc0;

    //FOR SHOW ESP IF YOUR DEATH
    constexpr uintptr_t CurrentObserver = 0x100;
    constexpr uintptr_t ObserverPlayer = 0x30;

    constexpr uintptr_t Player_IsDead = 0x7c;
    constexpr uintptr_t Player_Name = 0x438;
    constexpr uintptr_t Player_Data = 0x90;
    constexpr uintptr_t player_datav1 = 0x44;
    constexpr uintptr_t Player_ShadowBase = 0x1fd8;
    constexpr uintptr_t XPose = 0x80;
    constexpr uintptr_t IsClientBot = 0x450;

    // AvatarManager was 0x38 in Pinder because it grabbed PrefabBackPackCtrl. The real one in Player is 0x710.
    constexpr uintptr_t AvatarManager = 0x710;
    constexpr uintptr_t Avatar = 0x128;
    constexpr uintptr_t Avatar_IsVisible = 0x101;
    constexpr uintptr_t Avatar_Data = 0x1c; 
    constexpr uintptr_t Avatar_Data_IsTeam = 0x81;

    constexpr uintptr_t FollowCamera = 0x630;
    constexpr uintptr_t Camera = 0x30; // Dari CameraControllerBase
    constexpr uintptr_t AimRotation = 0x5b4;
    constexpr uintptr_t MainCameraTransform = 0x390; // Dari class Player
    constexpr uintptr_t ViewMatrix = 0x98 + 0x24;

    constexpr uintptr_t Weapon = 0x5a0;
    constexpr uintptr_t WeaponData = 0x88;
    constexpr uintptr_t WeaponName = 0x38;
    constexpr uintptr_t WeaponRecoil = 0x20;

    constexpr uintptr_t sAim1 = 0xd78;
    constexpr uintptr_t sAim2 = 0x7d8;
    constexpr uintptr_t sAim3 = 0x4c;
    constexpr uintptr_t sAim4 = 0x40;
    constexpr uintptr_t AimVisible = 0x6d8;
    constexpr uintptr_t LockedAimingCollider = 0x98;

    constexpr uintptr_t TimerPtr = 0x20;
    constexpr uintptr_t Timer = 0x2c;

    // ==========================================
    // ESP WEAPON ICON OFFSETS (PC Project)
    // ==========================================
    constexpr uintptr_t UnkPlayerWeaponInfoClass = 0x3dc;
    constexpr uintptr_t WeaponOnHand = 0x4c;
    constexpr uintptr_t WeaponInfo = 0x5c;
    constexpr uintptr_t WeaponID = 0x8;

    // ==========================================
    // BONE OFFSETS (64-Bit from user)
    // ==========================================
    constexpr uintptr_t Bone_LeftWrist = 0x638;
    constexpr uintptr_t Bone_Head = 0x640;
    constexpr uintptr_t Bone_Spine = 0x650;
    constexpr uintptr_t Bone_Hip = 0x660;
    constexpr uintptr_t Bone_Root = 0x668;
    constexpr uintptr_t Bone_RightCalf = 0x670;
    constexpr uintptr_t Bone_LeftCalf = 0x678;
    constexpr uintptr_t Bone_RightFoot = 0x680;
    constexpr uintptr_t Bone_LeftFoot = 0x688;
    constexpr uintptr_t Bone_RightWrist = 0x690;
    constexpr uintptr_t Bone_LeftHand = 0x698;
    constexpr uintptr_t Bone_LeftShoulder = 0x6a8;
    constexpr uintptr_t Bone_RightShoulder = 0x6b0;
    constexpr uintptr_t Bone_RightWristJoint = 0x6b8;
    constexpr uintptr_t Bone_LeftWristJoint = 0x6c0;
    constexpr uintptr_t Bone_LeftElbow = 0x6c8;
    constexpr uintptr_t Bone_RightElbow = 0x6d0;
    constexpr uintptr_t Bone_Pelvis = 0x0;
    constexpr uintptr_t Bone_Chest = Bone_Spine;
    constexpr uintptr_t Bone_LeftHip = Bone_LeftCalf;
    constexpr uintptr_t Bone_RightHip = Bone_RightCalf;

    constexpr uintptr_t DeadState = Player_ShadowBase; // 0x1fd8
    constexpr uintptr_t KnockState = XPose; // 0x80
    constexpr uintptr_t IsKnocked_Flag = Player_IsDead; // 0x7c
    
    // ==========================================
    constexpr uintptr_t Transform_Component = 0x10;
    constexpr uintptr_t Transform_Matrix = 0x20;
    constexpr uintptr_t Transform_MatrixWrite = 0x80;

    constexpr uintptr_t Camera_Component = 0x30;
    constexpr uintptr_t Camera_IntPtr = 0x10;
    
    constexpr uintptr_t Il2CppString_Length = 0x10;
    constexpr uintptr_t Il2CppString_Chars = 0x14;
    
    // Minimap Teleport Offsets (64-bit, updated from user)
    constexpr uintptr_t UIInGameScene = 0x10; 
    constexpr uintptr_t BigMapCtrl = 0x3C0; 
    constexpr uintptr_t MapContentCtrl = 0x98; 
    constexpr uintptr_t LocalMapMarkController = 0xE8; 
    constexpr uintptr_t SelectedPos = 0xA0;

    // ── BIG HIT / BUFF DAMAGE ──
    static inline uintptr_t PlayerAttributes = 0x500;
    static inline uintptr_t BuffDamage       = 0xF8;
}
