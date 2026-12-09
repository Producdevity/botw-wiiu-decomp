// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class ForkKeepRotateTurn : public ksys::act::ai::Action {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void leave_();
    void loadParams_();

  protected:
    gptr<const be<f32>> mMinRotSpd_s{};
    gptr<const be<f32>> mEndAngle_s{};
    gptr<sead::Vector3f> mTargetPos_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ForkKeepRotateTurn, mMinRotSpd_s, 0x10);
        BOTW_CHECK_OFFSET(ForkKeepRotateTurn, mEndAngle_s, 0x14);
        BOTW_CHECK_OFFSET(ForkKeepRotateTurn, mTargetPos_d, 0x18);
    }
};
BOTW_CHECK_SIZE(ForkKeepRotateTurn, 0x1c);

} // namespace uking::action
