// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"
#include "Game/Actor/actorHelpers.h"

namespace uking::action {

class DungeonMove : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<f32>> mAccel_s{};
    gptr<be<f32>> mDynMoveDis_d{};
    gptr<const be<s32>> mInitDgnPriority_m{};
    gptr<const be<s32>> mCameraPattern_m{};
    gptr<const be<f32>> mMoveSpeed_m{};
    gptr<const be<f32>> mCameraPower_m{};
    gptr<const be<f32>> mCameraRange_m{};
    sead::Vector3f mCurrentPos{};
    sead::Vector3f mTargetPos{};
    be<f32> mMovedDistance{};
    be<f32> mSpeed{};
    be<u32> mPartId{};
    u8 mPart[0x8]{};
    u8 mField58{};
    u8 mPad59[0x3]{};
    gptr<void> mSoundHandle{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(DungeonMove, mAccel_s, 0x10);
        BOTW_CHECK_OFFSET(DungeonMove, mDynMoveDis_d, 0x14);
        BOTW_CHECK_OFFSET(DungeonMove, mInitDgnPriority_m, 0x18);
        BOTW_CHECK_OFFSET(DungeonMove, mCameraPattern_m, 0x1c);
        BOTW_CHECK_OFFSET(DungeonMove, mMoveSpeed_m, 0x20);
        BOTW_CHECK_OFFSET(DungeonMove, mCameraPower_m, 0x24);
        BOTW_CHECK_OFFSET(DungeonMove, mCameraRange_m, 0x28);
        BOTW_CHECK_OFFSET(DungeonMove, mCurrentPos, 0x2c);
        BOTW_CHECK_OFFSET(DungeonMove, mTargetPos, 0x38);
        BOTW_CHECK_OFFSET(DungeonMove, mMovedDistance, 0x44);
        BOTW_CHECK_OFFSET(DungeonMove, mSpeed, 0x48);
        BOTW_CHECK_OFFSET(DungeonMove, mPartId, 0x4c);
        BOTW_CHECK_OFFSET(DungeonMove, mPart, 0x50);
        BOTW_CHECK_OFFSET(DungeonMove, mField58, 0x58);
        BOTW_CHECK_OFFSET(DungeonMove, mSoundHandle, 0x5c);
    }
};
BOTW_CHECK_SIZE(DungeonMove, 0x60);

} // namespace uking::action
