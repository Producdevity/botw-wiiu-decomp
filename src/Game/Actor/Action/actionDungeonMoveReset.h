// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"
#include "Game/Actor/actorHelpers.h"

namespace uking::action {

class DungeonMoveReset : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<f32>> mAccel_s{};
    gptr<be<f32>> mDynMoveDis_d{};
    gptr<be<f32>> mDynMoveSpeed_d{};
    gptr<const be<s32>> mInitDgnPriority_m{};
    sead::Vector3f mCurrentPos{};
    sead::Vector3f mTargetPos{};
    be<f32> mMovedDistance{};
    be<f32> mSpeed{};
    be<u32> mPartId{};
    u8 mPart[0x8]{};
    u8 mField4c{};
    u8 mPad4d[0x3]{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(DungeonMoveReset, mAccel_s, 0x10);
        BOTW_CHECK_OFFSET(DungeonMoveReset, mDynMoveDis_d, 0x14);
        BOTW_CHECK_OFFSET(DungeonMoveReset, mDynMoveSpeed_d, 0x18);
        BOTW_CHECK_OFFSET(DungeonMoveReset, mInitDgnPriority_m, 0x1c);
        BOTW_CHECK_OFFSET(DungeonMoveReset, mCurrentPos, 0x20);
        BOTW_CHECK_OFFSET(DungeonMoveReset, mTargetPos, 0x2c);
        BOTW_CHECK_OFFSET(DungeonMoveReset, mMovedDistance, 0x38);
        BOTW_CHECK_OFFSET(DungeonMoveReset, mSpeed, 0x3c);
        BOTW_CHECK_OFFSET(DungeonMoveReset, mPartId, 0x40);
        BOTW_CHECK_OFFSET(DungeonMoveReset, mPart, 0x44);
        BOTW_CHECK_OFFSET(DungeonMoveReset, mField4c, 0x4c);
    }
};
BOTW_CHECK_SIZE(DungeonMoveReset, 0x50);

} // namespace uking::action
