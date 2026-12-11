#pragma once
#include <cstdint>

// ==========================================
// OFFSET STRUKTUR 32-BIT (armeabi-v7a)
// Referensi: project 32-bit (Offsets32) — game yang sama dengan FF Max
// PENTING: di 32-bit InitBase butuh DOUBLE-DEREFERENCE:
//   slot1 = ReadPtr(il2cpp + InitBase); GameFacade = ReadPtr(slot1) (fallback slot1)
// ==========================================
namespace Offsets_FFMax32 {

    // ── INITBASE ──
    constexpr uintptr_t InitBase = 0xA342EFC;

    // ── MATCH ──
    constexpr uintptr_t CurrentMatch = 0x50;
    constexpr uintptr_t MatchStatus = 0x8C;
    constexpr uintptr_t LocalPlayer = 0x94;
    constexpr uintptr_t DictionaryEntities = 0x68;
    constexpr uintptr_t CurrentObserver = 0xB4;
    constexpr uintptr_t ObserverPlayer = 0x28;

    // ── PLAYER ──
    constexpr uintptr_t Player_IsDead = 0x50;
    constexpr uintptr_t Player_Name = 0x31C;
    constexpr uintptr_t Player_Data = 0x48;
    constexpr uintptr_t player_datav1 = 0x48;   // alias Player_Data
    constexpr uintptr_t Player_ShadowBase = 0x1A60;
    constexpr uintptr_t XPose = 0x78;
    constexpr uintptr_t IsClientBot = 0x324;
    constexpr uintptr_t PlayerID = 0x268;

    // ── AVATAR ──
    constexpr uintptr_t AvatarManager = 0x504;
    constexpr uintptr_t Avatar = 0xA8;
    constexpr uintptr_t Avatar_IsVisible = 0x95;
    constexpr uintptr_t Avatar_Data = 0x14;
    constexpr uintptr_t Avatar_Data_IsTeam = 0x59;

    // ── CAMERA ──
    constexpr uintptr_t FollowCamera = 0x494;
    constexpr uintptr_t Camera = 0x18;
    constexpr uintptr_t AimRotation = 0x12C4;
    constexpr uintptr_t MainCameraTransform = 0x28C;
    constexpr uintptr_t ViewMatrix = 0xE8;

    // ── WEAPON ──
    constexpr uintptr_t Weapon = 0x434;
    constexpr uintptr_t WeaponData = 0x58;
    constexpr uintptr_t WeaponName = 0x38;      // TBD: belum dikonfirmasi (cek validator)
    constexpr uintptr_t WeaponRecoil = 0xC;

    // ── SILENT AIM ──
    constexpr uintptr_t sAim1 = 0x58C;
    constexpr uintptr_t sAim2 = 0x9D0;
    constexpr uintptr_t sAim3 = 0x38;
    constexpr uintptr_t sAim4 = 0x2C;
    constexpr uintptr_t AimVisible = 0x740;     // TBD: belum dikonfirmasi (cek validator)
    constexpr uintptr_t LockedAimingCollider = 0x54;

    // ── TIMER/SPEED ──
    constexpr uintptr_t TimerPtr = 0x10;        // GameTimer
    constexpr uintptr_t Timer = 0x24;           // FixedDeltaTime

    // ── WEAPON INFO ──
    constexpr uintptr_t UnkPlayerWeaponInfoClass = 0x4A8;
    constexpr uintptr_t WeaponOnHand = 0x54;
    constexpr uintptr_t WeaponInfo = 0x64;
    constexpr uintptr_t WeaponID = 0x10;

    // ── BONES 32-BIT ──
    constexpr uintptr_t Bone_Head = 0x49C;
    constexpr uintptr_t Bone_Neck = 0x4A4;          // alias Spine
    constexpr uintptr_t Bone_Hip = 0x4A0;
    constexpr uintptr_t Bone_Pelvis = 0x0;
    constexpr uintptr_t Bone_Root = 0x4B0;
    constexpr uintptr_t Bone_Chest = 0x4A4;         // alias Spine
    constexpr uintptr_t Bone_LeftShoulder = 0x4D0;
    constexpr uintptr_t Bone_RightShoulder = 0x4D4;
    constexpr uintptr_t Bone_LeftElbow = 0x4E4;
    constexpr uintptr_t Bone_RightElbow = 0x4E0;
    constexpr uintptr_t Bone_LeftHand = 0x4C4;
    constexpr uintptr_t Bone_RightHand = 0x498;
    constexpr uintptr_t Bone_RightWrist = 0x4D8;
    constexpr uintptr_t Bone_LeftWrist = 0x4DC;
    constexpr uintptr_t Bone_LeftCalf = 0x4B4;
    constexpr uintptr_t Bone_RightCalf = 0x4B0;
    constexpr uintptr_t Bone_LeftFoot = 0x4C0;
    constexpr uintptr_t Bone_RightFoot = 0x4C4;
    constexpr uintptr_t Bone_LeftAnkle = 0x4B8;
    constexpr uintptr_t Bone_RightAnkle = 0x4BC;
    constexpr uintptr_t Bone_Spine = 0x4A4;
    constexpr uintptr_t Bone_RightWristJoint = 0x4D8;  // alias RightWrist
    constexpr uintptr_t Bone_LeftWristJoint = 0x4DC;   // alias LeftWrist
    constexpr uintptr_t Bone_LeftHip = 0x4B4;          // fallback = LeftCalf
    constexpr uintptr_t Bone_RightHip = 0x4B0;         // fallback = RightCalf

    constexpr uintptr_t DeadState = Player_ShadowBase;
    constexpr uintptr_t KnockState = 0x80;             // TBD: belum dikonfirmasi (cek validator)
    constexpr uintptr_t IsKnocked_Flag = Player_IsDead;

    // ── TRANSFORM CHAIN 32-BIT ──
    constexpr uintptr_t Transform_Component = 0x8;
    constexpr uintptr_t Transform_Index = 0x24;
    constexpr uintptr_t Transform_Matrix = 0x20;
    constexpr uintptr_t Transform_MatrixList = 0x18;
    constexpr uintptr_t Transform_MatrixIndices = 0x1C;
    constexpr uintptr_t Transform_MatrixWrite = 0x60;

    // ── CAMERA INTERNAL 32-BIT ──
    constexpr uintptr_t Camera_Component = 0x18;   // = Camera
    constexpr uintptr_t Camera_IntPtr = 0x8;

    // ── IL2CPP STRING 32-BIT ──
    constexpr uintptr_t Il2CppString_Length = 0x8;
    constexpr uintptr_t Il2CppString_Chars = 0xC;

    // ── MINIMAP TELEPORT 32-BIT ──
    constexpr uintptr_t UIInGameScene = 0x8;       // BaseGame_UIScene
    constexpr uintptr_t BigMapCtrl = 0x218;
    constexpr uintptr_t MapContentCtrl = 0x54;
    constexpr uintptr_t LocalMapMarkController = 0x90;
    constexpr uintptr_t SelectedPos = 0x58;

    // ── FOOTBALL ── (TBD: belum ada data 32-bit, pakai nilai 64-bit sementara)
    constexpr uintptr_t Football = 0x1998;
    constexpr uintptr_t Football_HitTrigger = 0x19A0;
    constexpr uintptr_t Football_HitVelocity = 0x19A8;
    constexpr uintptr_t RUDP_C2S_GB_GP_Football_Hit = 1661;

    // ── STATIC ──
    constexpr uintptr_t StaticClass = 0x5C;
    constexpr uintptr_t BaseGame = 0x0;

    // ── BIG HIT / BUFF DAMAGE ──
    static inline uintptr_t PlayerAttributes = 0x500;
    static inline uintptr_t BuffDamage = 0x178;   // TBD: belum dikonfirmasi (cek validator)

    // ── LAYOUT DICTIONARY 32-BIT ──
    constexpr uintptr_t Dict_Entries = 0xC;
    constexpr uintptr_t Dict_Count = 0x10;
    constexpr uintptr_t Dict_ArrayData = 0x10;
    constexpr uintptr_t Dict_EntryStride = 0x10;
    constexpr uintptr_t Dict_EntryValue = 0xC;

    // ── HP CHAIN 32-BIT ──
    constexpr uintptr_t PlayerData_PoolObj = 0x8;
    constexpr uintptr_t PlayerData_Pool = 0x10;
    constexpr uintptr_t Pool_Health = 0x10;
}
