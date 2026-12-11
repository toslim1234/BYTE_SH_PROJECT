#pragma once
#include "offset_ffmax.h"
#include "offset_ffmax32.h"
#include "offset_ff.h"
#include <string>

inline bool Is32Bit = false;

namespace Offsets {
    // Dynamic offsets initialized at startup depending on the detected game
    inline uintptr_t InitBase = Offsets_FFMax::InitBase;
    inline uintptr_t StaticClass = Offsets_FFMax::StaticClass;
    inline uintptr_t BaseGame = Offsets_FFMax::BaseGame;

    inline uintptr_t CurrentMatch = Offsets_FFMax::CurrentMatch;
    inline uintptr_t MatchStatus = Offsets_FFMax::MatchStatus;
    inline uintptr_t LocalPlayer = Offsets_FFMax::LocalPlayer;
    inline uintptr_t DictionaryEntities = Offsets_FFMax::DictionaryEntities;

    inline uintptr_t CurrentObserver = Offsets_FFMax::CurrentObserver;
    inline uintptr_t ObserverPlayer = Offsets_FFMax::ObserverPlayer;

    inline uintptr_t Player_IsDead = Offsets_FFMax::Player_IsDead;
    inline uintptr_t Player_Name = Offsets_FFMax::Player_Name;
    inline uintptr_t Player_Data = Offsets_FFMax::Player_Data;
    inline uintptr_t player_datav1 = Offsets_FFMax::player_datav1;
    inline uintptr_t Player_ShadowBase = Offsets_FFMax::Player_ShadowBase;
    inline uintptr_t XPose = Offsets_FFMax::XPose;

    inline uintptr_t AvatarManager = Offsets_FFMax::AvatarManager;
    inline uintptr_t Avatar = Offsets_FFMax::Avatar;
    inline uintptr_t Avatar_IsVisible = Offsets_FFMax::Avatar_IsVisible;
    inline uintptr_t Avatar_Data = Offsets_FFMax::Avatar_Data; 
    inline uintptr_t Avatar_Data_IsTeam = Offsets_FFMax::Avatar_Data_IsTeam;

    inline uintptr_t FollowCamera = Offsets_FFMax::FollowCamera;
    inline uintptr_t Camera = Offsets_FFMax::Camera; 
    inline uintptr_t AimRotation = Offsets_FFMax::AimRotation;
    inline uintptr_t MainCameraTransform = Offsets_FFMax::MainCameraTransform; 
    inline uintptr_t ViewMatrix = Offsets_FFMax::ViewMatrix;

    inline uintptr_t Weapon = Offsets_FFMax::Weapon;
    inline uintptr_t WeaponData = Offsets_FFMax::WeaponData;
    inline uintptr_t WeaponName = Offsets_FFMax::WeaponName;
    inline uintptr_t WeaponRecoil = Offsets_FFMax::WeaponRecoil;

    inline uintptr_t sAim1 = Offsets_FFMax::sAim1;
    inline uintptr_t sAim2 = Offsets_FFMax::sAim2;
    inline uintptr_t sAim3 = Offsets_FFMax::sAim3;
    inline uintptr_t sAim4 = Offsets_FFMax::sAim4;
    inline uintptr_t AimVisible = Offsets_FFMax::AimVisible;
    inline uintptr_t LockedAimingCollider = Offsets_FFMax::LockedAimingCollider;

    inline uintptr_t TimerPtr = Offsets_FFMax::TimerPtr; 
    inline uintptr_t Timer = Offsets_FFMax::Timer; 

    inline uintptr_t UnkPlayerWeaponInfoClass = Offsets_FFMax::UnkPlayerWeaponInfoClass;
    inline uintptr_t WeaponOnHand = Offsets_FFMax::WeaponOnHand;
    inline uintptr_t WeaponInfo = Offsets_FFMax::WeaponInfo;
    inline uintptr_t WeaponID = Offsets_FFMax::WeaponID;

    inline uintptr_t Bone_LeftWrist = Offsets_FFMax::Bone_LeftWrist;
    inline uintptr_t Bone_Head = Offsets_FFMax::Bone_Head;
    inline uintptr_t Bone_Spine = Offsets_FFMax::Bone_Spine;
    inline uintptr_t Bone_Hip = Offsets_FFMax::Bone_Hip;
    inline uintptr_t Bone_Root = Offsets_FFMax::Bone_Root;
    inline uintptr_t Bone_RightCalf = Offsets_FFMax::Bone_RightCalf;
    inline uintptr_t Bone_LeftCalf = Offsets_FFMax::Bone_LeftCalf;
    inline uintptr_t Bone_RightFoot = Offsets_FFMax::Bone_RightFoot;
    inline uintptr_t Bone_LeftFoot = Offsets_FFMax::Bone_LeftFoot;
    inline uintptr_t Bone_RightWrist = Offsets_FFMax::Bone_RightWrist;
    inline uintptr_t Bone_LeftHand = Offsets_FFMax::Bone_LeftHand;
    inline uintptr_t Bone_LeftShoulder = Offsets_FFMax::Bone_LeftShoulder;
    inline uintptr_t Bone_RightShoulder = Offsets_FFMax::Bone_RightShoulder;
    inline uintptr_t Bone_RightWristJoint = Offsets_FFMax::Bone_RightWristJoint;
    inline uintptr_t Bone_LeftWristJoint = Offsets_FFMax::Bone_LeftWristJoint;
    inline uintptr_t Bone_LeftElbow = Offsets_FFMax::Bone_LeftElbow;
    inline uintptr_t Bone_RightElbow = Offsets_FFMax::Bone_RightElbow;
    inline uintptr_t Bone_Pelvis = Offsets_FFMax::Bone_Pelvis;
    inline uintptr_t Bone_Chest = Offsets_FFMax::Bone_Chest;
    inline uintptr_t Bone_LeftHip = Offsets_FFMax::Bone_LeftHip;
    inline uintptr_t Bone_RightHip = Offsets_FFMax::Bone_RightHip;

    inline uintptr_t DeadState = Offsets_FFMax::DeadState;
    inline uintptr_t KnockState = Offsets_FFMax::KnockState;
    inline uintptr_t IsKnocked_Flag = Offsets_FFMax::IsKnocked_Flag;
    
    inline uintptr_t Transform_Component = Offsets_FFMax::Transform_Component;
    inline uintptr_t Transform_Matrix = Offsets_FFMax::Transform_Matrix;
    inline uintptr_t Transform_MatrixWrite = Offsets_FFMax::Transform_MatrixWrite;

    inline uintptr_t Camera_Component = Offsets_FFMax::Camera_Component;
    inline uintptr_t Camera_IntPtr = Offsets_FFMax::Camera_IntPtr;
    
    inline uintptr_t Il2CppString_Length = Offsets_FFMax::Il2CppString_Length;
    inline uintptr_t Il2CppString_Chars = Offsets_FFMax::Il2CppString_Chars;
    
    inline uintptr_t UIInGameScene = Offsets_FFMax::UIInGameScene;
    inline uintptr_t BigMapCtrl = Offsets_FFMax::BigMapCtrl;
    inline uintptr_t MapContentCtrl = Offsets_FFMax::MapContentCtrl;
    inline uintptr_t LocalMapMarkController = Offsets_FFMax::LocalMapMarkController;
    inline uintptr_t SelectedPos = Offsets_FFMax::SelectedPos;

    // ── BIG HIT / BUFF DAMAGE ──
    inline uintptr_t PlayerAttributes = Offsets_FFMax::PlayerAttributes;
    inline uintptr_t BuffDamage       = Offsets_FFMax::BuffDamage;

    // ── STRUKTUR ABI / LAYOUT (nilai 64-bit default; diubah otomatis di mode 32-bit) ──
    inline bool InitBaseDoubleDeref = false;   // 32-bit: InitBase butuh double-dereference
    inline uintptr_t IsClientBot = Offsets_FFMax::IsClientBot;
    inline uintptr_t Transform_Index = 0x40;
    inline uintptr_t Transform_MatrixList = 0x18;
    inline uintptr_t Transform_MatrixIndices = 0x20;
    inline uintptr_t Dict_Entries = 0x18;
    inline uintptr_t Dict_Count = 0x20;
    inline uintptr_t Dict_ArrayData = 0x20;
    inline uintptr_t Dict_EntryStride = 0x18;
    inline uintptr_t Dict_EntryValue = 0x10;
    inline uintptr_t PlayerData_PoolObj = 0x10;
    inline uintptr_t PlayerData_Pool = 0x20;
    inline uintptr_t Pool_Health = 0x18;

    // FUNGSI INTI: Pilih offset secara dinamis berdasarkan package name
    inline void SetupGameOffsets(const std::string& packageName) {
        if (Is32Bit) {
            // ── MODE 32-BIT (armeabi-v7a): angka disesuaikan struktur 32-bit ──
            // Sumber: project referensi 32-bit (game yang sama dengan FF Max).
            // Catatan: di 32-bit InitBase butuh double-dereference (InitBaseDoubleDeref).
            InitBaseDoubleDeref = true;
            InitBase = Offsets_FFMax32::InitBase;
            StaticClass = Offsets_FFMax32::StaticClass;
            BaseGame = Offsets_FFMax32::BaseGame;
            CurrentMatch = Offsets_FFMax32::CurrentMatch;
            MatchStatus = Offsets_FFMax32::MatchStatus;
            LocalPlayer = Offsets_FFMax32::LocalPlayer;
            DictionaryEntities = Offsets_FFMax32::DictionaryEntities;
            CurrentObserver = Offsets_FFMax32::CurrentObserver;
            ObserverPlayer = Offsets_FFMax32::ObserverPlayer;
            Player_IsDead = Offsets_FFMax32::Player_IsDead;
            Player_Name = Offsets_FFMax32::Player_Name;
            Player_Data = Offsets_FFMax32::Player_Data;
            player_datav1 = Offsets_FFMax32::player_datav1;
            Player_ShadowBase = Offsets_FFMax32::Player_ShadowBase;
            XPose = Offsets_FFMax32::XPose;
            IsClientBot = Offsets_FFMax32::IsClientBot;
            AvatarManager = Offsets_FFMax32::AvatarManager;
            Avatar = Offsets_FFMax32::Avatar;
            Avatar_IsVisible = Offsets_FFMax32::Avatar_IsVisible;
            Avatar_Data = Offsets_FFMax32::Avatar_Data;
            Avatar_Data_IsTeam = Offsets_FFMax32::Avatar_Data_IsTeam;
            FollowCamera = Offsets_FFMax32::FollowCamera;
            Camera = Offsets_FFMax32::Camera;
            AimRotation = Offsets_FFMax32::AimRotation;
            MainCameraTransform = Offsets_FFMax32::MainCameraTransform;
            ViewMatrix = Offsets_FFMax32::ViewMatrix;
            Weapon = Offsets_FFMax32::Weapon;
            WeaponData = Offsets_FFMax32::WeaponData;
            WeaponName = Offsets_FFMax32::WeaponName;
            WeaponRecoil = Offsets_FFMax32::WeaponRecoil;
            sAim1 = Offsets_FFMax32::sAim1;
            sAim2 = Offsets_FFMax32::sAim2;
            sAim3 = Offsets_FFMax32::sAim3;
            sAim4 = Offsets_FFMax32::sAim4;
            AimVisible = Offsets_FFMax32::AimVisible;
            LockedAimingCollider = Offsets_FFMax32::LockedAimingCollider;
            TimerPtr = Offsets_FFMax32::TimerPtr;
            Timer = Offsets_FFMax32::Timer;
            UnkPlayerWeaponInfoClass = Offsets_FFMax32::UnkPlayerWeaponInfoClass;
            WeaponOnHand = Offsets_FFMax32::WeaponOnHand;
            WeaponInfo = Offsets_FFMax32::WeaponInfo;
            WeaponID = Offsets_FFMax32::WeaponID;
            Bone_LeftWrist = Offsets_FFMax32::Bone_LeftWrist;
            Bone_Head = Offsets_FFMax32::Bone_Head;
            Bone_Spine = Offsets_FFMax32::Bone_Spine;
            Bone_Hip = Offsets_FFMax32::Bone_Hip;
            Bone_Root = Offsets_FFMax32::Bone_Root;
            Bone_RightCalf = Offsets_FFMax32::Bone_RightCalf;
            Bone_LeftCalf = Offsets_FFMax32::Bone_LeftCalf;
            Bone_RightFoot = Offsets_FFMax32::Bone_RightFoot;
            Bone_LeftFoot = Offsets_FFMax32::Bone_LeftFoot;
            Bone_RightWrist = Offsets_FFMax32::Bone_RightWrist;
            Bone_LeftHand = Offsets_FFMax32::Bone_LeftHand;
            Bone_LeftShoulder = Offsets_FFMax32::Bone_LeftShoulder;
            Bone_RightShoulder = Offsets_FFMax32::Bone_RightShoulder;
            Bone_RightWristJoint = Offsets_FFMax32::Bone_RightWristJoint;
            Bone_LeftWristJoint = Offsets_FFMax32::Bone_LeftWristJoint;
            Bone_LeftElbow = Offsets_FFMax32::Bone_LeftElbow;
            Bone_RightElbow = Offsets_FFMax32::Bone_RightElbow;
            Bone_Pelvis = Offsets_FFMax32::Bone_Pelvis;
            Bone_Chest = Offsets_FFMax32::Bone_Chest;
            Bone_LeftHip = Offsets_FFMax32::Bone_LeftHip;
            Bone_RightHip = Offsets_FFMax32::Bone_RightHip;
            DeadState = Offsets_FFMax32::DeadState;
            KnockState = Offsets_FFMax32::KnockState;
            IsKnocked_Flag = Offsets_FFMax32::IsKnocked_Flag;
            Transform_Component = Offsets_FFMax32::Transform_Component;
            Transform_Index = Offsets_FFMax32::Transform_Index;
            Transform_Matrix = Offsets_FFMax32::Transform_Matrix;
            Transform_MatrixList = Offsets_FFMax32::Transform_MatrixList;
            Transform_MatrixIndices = Offsets_FFMax32::Transform_MatrixIndices;
            Transform_MatrixWrite = Offsets_FFMax32::Transform_MatrixWrite;
            Camera_Component = Offsets_FFMax32::Camera_Component;
            Camera_IntPtr = Offsets_FFMax32::Camera_IntPtr;
            Il2CppString_Length = Offsets_FFMax32::Il2CppString_Length;
            Il2CppString_Chars = Offsets_FFMax32::Il2CppString_Chars;
            UIInGameScene = Offsets_FFMax32::UIInGameScene;
            BigMapCtrl = Offsets_FFMax32::BigMapCtrl;
            MapContentCtrl = Offsets_FFMax32::MapContentCtrl;
            LocalMapMarkController = Offsets_FFMax32::LocalMapMarkController;
            SelectedPos = Offsets_FFMax32::SelectedPos;
            PlayerAttributes = Offsets_FFMax32::PlayerAttributes;
            BuffDamage = Offsets_FFMax32::BuffDamage;
            Dict_Entries = Offsets_FFMax32::Dict_Entries;
            Dict_Count = Offsets_FFMax32::Dict_Count;
            Dict_ArrayData = Offsets_FFMax32::Dict_ArrayData;
            Dict_EntryStride = Offsets_FFMax32::Dict_EntryStride;
            Dict_EntryValue = Offsets_FFMax32::Dict_EntryValue;
            PlayerData_PoolObj = Offsets_FFMax32::PlayerData_PoolObj;
            PlayerData_Pool = Offsets_FFMax32::PlayerData_Pool;
            Pool_Health = Offsets_FFMax32::Pool_Health;
            return;
        }
        InitBaseDoubleDeref = false;
        Is32Bit = false;

        Transform_Index = 0x40;
        Transform_MatrixList = 0x18;
        Transform_MatrixIndices = 0x20;
        Dict_Entries = 0x18;
        Dict_Count = 0x20;
        Dict_ArrayData = 0x20;
        Dict_EntryStride = 0x18;
        Dict_EntryValue = 0x10;
        PlayerData_PoolObj = 0x10;
        PlayerData_Pool = 0x20;
        Pool_Health = 0x18;

        // Pilih namespace offset sesuai game yang dipilih di shell:
        //   "com.dts.freefireth"  -> Offsets_FF    (offset_ff.h)
        //   "com.dts.freefiremax" -> Offsets_FFMax (offset_ffmax.h)
        #define APPLY_GAME_OFFSETS_64(NS) \
            InitBase = NS::InitBase; \
            StaticClass = NS::StaticClass; \
            BaseGame = NS::BaseGame; \
            CurrentMatch = NS::CurrentMatch; \
            MatchStatus = NS::MatchStatus; \
            LocalPlayer = NS::LocalPlayer; \
            DictionaryEntities = NS::DictionaryEntities; \
            CurrentObserver = NS::CurrentObserver; \
            ObserverPlayer = NS::ObserverPlayer; \
            Player_IsDead = NS::Player_IsDead; \
            Player_Name = NS::Player_Name; \
            Player_Data = NS::Player_Data; \
            player_datav1 = NS::player_datav1; \
            Player_ShadowBase = NS::Player_ShadowBase; \
            XPose = NS::XPose; \
            IsClientBot = NS::IsClientBot; \
            AvatarManager = NS::AvatarManager; \
            Avatar = NS::Avatar; \
            Avatar_IsVisible = NS::Avatar_IsVisible; \
            Avatar_Data = NS::Avatar_Data; \
            Avatar_Data_IsTeam = NS::Avatar_Data_IsTeam; \
            FollowCamera = NS::FollowCamera; \
            Camera = NS::Camera; \
            AimRotation = NS::AimRotation; \
            MainCameraTransform = NS::MainCameraTransform; \
            ViewMatrix = NS::ViewMatrix; \
            Weapon = NS::Weapon; \
            WeaponData = NS::WeaponData; \
            WeaponName = NS::WeaponName; \
            WeaponRecoil = NS::WeaponRecoil; \
            sAim1 = NS::sAim1; \
            sAim2 = NS::sAim2; \
            sAim3 = NS::sAim3; \
            sAim4 = NS::sAim4; \
            AimVisible = NS::AimVisible; \
            LockedAimingCollider = NS::LockedAimingCollider; \
            TimerPtr = NS::TimerPtr; \
            Timer = NS::Timer; \
            UnkPlayerWeaponInfoClass = NS::UnkPlayerWeaponInfoClass; \
            WeaponOnHand = NS::WeaponOnHand; \
            WeaponInfo = NS::WeaponInfo; \
            WeaponID = NS::WeaponID; \
            Bone_LeftWrist = NS::Bone_LeftWrist; \
            Bone_Head = NS::Bone_Head; \
            Bone_Spine = NS::Bone_Spine; \
            Bone_Hip = NS::Bone_Hip; \
            Bone_Root = NS::Bone_Root; \
            Bone_RightCalf = NS::Bone_RightCalf; \
            Bone_LeftCalf = NS::Bone_LeftCalf; \
            Bone_RightFoot = NS::Bone_RightFoot; \
            Bone_LeftFoot = NS::Bone_LeftFoot; \
            Bone_RightWrist = NS::Bone_RightWrist; \
            Bone_LeftHand = NS::Bone_LeftHand; \
            Bone_LeftShoulder = NS::Bone_LeftShoulder; \
            Bone_RightShoulder = NS::Bone_RightShoulder; \
            Bone_RightWristJoint = NS::Bone_RightWristJoint; \
            Bone_LeftWristJoint = NS::Bone_LeftWristJoint; \
            Bone_LeftElbow = NS::Bone_LeftElbow; \
            Bone_RightElbow = NS::Bone_RightElbow; \
            Bone_Pelvis = NS::Bone_Pelvis; \
            Bone_Chest = NS::Bone_Chest; \
            Bone_LeftHip = NS::Bone_LeftHip; \
            Bone_RightHip = NS::Bone_RightHip; \
            DeadState = NS::DeadState; \
            KnockState = NS::KnockState; \
            IsKnocked_Flag = NS::IsKnocked_Flag; \
            Transform_Component = NS::Transform_Component; \
            Transform_Matrix = NS::Transform_Matrix; \
            Transform_MatrixWrite = NS::Transform_MatrixWrite; \
            Camera_Component = NS::Camera_Component; \
            Camera_IntPtr = NS::Camera_IntPtr; \
            Il2CppString_Length = NS::Il2CppString_Length; \
            Il2CppString_Chars = NS::Il2CppString_Chars; \
            UIInGameScene = NS::UIInGameScene; \
            BigMapCtrl = NS::BigMapCtrl; \
            MapContentCtrl = NS::MapContentCtrl; \
            LocalMapMarkController = NS::LocalMapMarkController; \
            SelectedPos = NS::SelectedPos; \
            PlayerAttributes = NS::PlayerAttributes; \
            BuffDamage = NS::BuffDamage;

        if (packageName == "com.dts.freefireth") {
            APPLY_GAME_OFFSETS_64(Offsets_FF);
        } else {
            APPLY_GAME_OFFSETS_64(Offsets_FFMax);
        }
        #undef APPLY_GAME_OFFSETS_64
    }
}


