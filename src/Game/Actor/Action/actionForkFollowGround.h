// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class ForkFollowGround : public ksys::act::ai::Action {
  public:
    void calc_();
    bool init_(sead::Heap* heap);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<const be<s32>> mUpdateFrameCountAfterNoMove_s{};
    gptr<const be<f32>> mRotSpd_s{};
    gptr<const be<f32>> mBaseRotRatio_s{};
    gptr<const be<f32>> mUpdateTargetUpDirMinAngle_s{};
    gptr<const be<f32>> mUpdateTargetUpDirRatio_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ForkFollowGround, mUpdateFrameCountAfterNoMove_s, 0x10);
        BOTW_CHECK_OFFSET(ForkFollowGround, mRotSpd_s, 0x14);
        BOTW_CHECK_OFFSET(ForkFollowGround, mBaseRotRatio_s, 0x18);
        BOTW_CHECK_OFFSET(ForkFollowGround, mUpdateTargetUpDirMinAngle_s, 0x1c);
        BOTW_CHECK_OFFSET(ForkFollowGround, mUpdateTargetUpDirRatio_s, 0x20);
    }
};
BOTW_CHECK_SIZE(ForkFollowGround, 0x24);

} // namespace uking::action
