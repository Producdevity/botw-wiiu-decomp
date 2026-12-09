// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class DungeonMove : public ksys::act::ai::Action {
  public:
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

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(DungeonMove, mAccel_s, 0x10);
        BOTW_CHECK_OFFSET(DungeonMove, mDynMoveDis_d, 0x14);
        BOTW_CHECK_OFFSET(DungeonMove, mInitDgnPriority_m, 0x18);
        BOTW_CHECK_OFFSET(DungeonMove, mCameraPattern_m, 0x1c);
        BOTW_CHECK_OFFSET(DungeonMove, mMoveSpeed_m, 0x20);
        BOTW_CHECK_OFFSET(DungeonMove, mCameraPower_m, 0x24);
        BOTW_CHECK_OFFSET(DungeonMove, mCameraRange_m, 0x28);
    }
};
BOTW_CHECK_SIZE(DungeonMove, 0x2c);

} // namespace uking::action
