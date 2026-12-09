// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class ForkAlwaysTargetVerticalRotate : public ksys::act::ai::Action {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void leave_();
    void loadParams_();

  protected:
    gptr<const be<f32>> mRotSpdMax_s{};
    gptr<const be<f32>> mRotSpdRatio_s{};
    gptr<const be<bool>> mIsUpdateTargetPos_s{};
    gptr<const be<bool>> mIsIgnoreY_s{};
    gptr<const sead::Vector3f> mOtherAxis_s{};
    gptr<sead::Vector3f> mTargetPos_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ForkAlwaysTargetVerticalRotate, mRotSpdMax_s, 0x10);
        BOTW_CHECK_OFFSET(ForkAlwaysTargetVerticalRotate, mRotSpdRatio_s, 0x14);
        BOTW_CHECK_OFFSET(ForkAlwaysTargetVerticalRotate, mIsUpdateTargetPos_s, 0x18);
        BOTW_CHECK_OFFSET(ForkAlwaysTargetVerticalRotate, mIsIgnoreY_s, 0x1c);
        BOTW_CHECK_OFFSET(ForkAlwaysTargetVerticalRotate, mOtherAxis_s, 0x20);
        BOTW_CHECK_OFFSET(ForkAlwaysTargetVerticalRotate, mTargetPos_d, 0x24);
    }
};
BOTW_CHECK_SIZE(ForkAlwaysTargetVerticalRotate, 0x28);

} // namespace uking::action
