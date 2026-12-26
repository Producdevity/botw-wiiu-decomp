// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionDungeonMove.h"
#include "Game/Actor/Action/dungeonMoveHelpers.h"

namespace uking::action {

void DungeonMove::loadParams_() {
    getStaticParam(&mAccel_s, "Accel");
    getDynamicParam(&mDynMoveDis_d, "DynMoveDis");
    getMapUnitParam(&mInitDgnPriority_m, "InitDgnPriority");
    getMapUnitParam(&mCameraPattern_m, "CameraPattern");
    getMapUnitParam(&mMoveSpeed_m, "MoveSpeed");
    getMapUnitParam(&mCameraPower_m, "CameraPower");
    getMapUnitParam(&mCameraRange_m, "CameraRange");
}

bool DungeonMove::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10486ee4u, 0x10486ee8u, 0x10035844u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10035834u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10035824u>>(type);
}

void DungeonMove::enter_(ksys::act::ai::InlineParamPack* params) {
    constexpr u32 kSoundMgr = 0x1047c390u;
    constexpr u32 kGetSoundIdx = 0x021727a0u;
    constexpr u32 kGetSound = 0x03596a28u;
    constexpr s32 kSounds = 0x50;
    constexpr s32 kIsPlaying = 0x5a4;
    (void)params;
    auto* dungeon = getDungeonTransform();
    mSpeed = *detail::ptrOf(mMoveSpeed_m);
    DungeonHome home(detail::ptrOf(mActor));
    if (dungeon != nullptr)
        mCurrentPos = home.getMovedPosition(dungeon, mPart, mPartId);
    mField58 = 0;
    mTargetPos = home.getPosition(*detail::ptrOf(mDynMoveDis_d));
    mMovedDistance = 0.0f;
    mFlags.set(Flag_Changeable);
    const u32 sound_idx = botw::abi::call<u32>(kGetSoundIdx, this);
    auto* sound = botw::abi::call<void*>(
        kGetSound, detail::readPtr(detail::readGlobalPtr(kSoundMgr), kSounds), sound_idx);
    if (sound != nullptr)
        detail::writeField<u8>(sound, kIsPlaying, 1);
}

BOTW_EXPORT(0x02173138, &DungeonMove::loadParams_);
BOTW_EXPORT(0x0217364c, &DungeonMove::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x021729f0, &DungeonMove::enter_);

} // namespace uking::action
