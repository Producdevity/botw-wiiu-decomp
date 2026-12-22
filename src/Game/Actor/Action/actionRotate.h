// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class Rotate : public ksys::act::ai::Action {
  public:
    void calc_();
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<bool>> mIsReturn_s{};
    gptr<const be<s32>> mRotAxis_m{};
    gptr<const be<f32>> mTiltAngle_m{};
    gptr<const be<f32>> mTiltAngularSpeed_m{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(Rotate, mIsReturn_s, 0x10);
        BOTW_CHECK_OFFSET(Rotate, mRotAxis_m, 0x14);
        BOTW_CHECK_OFFSET(Rotate, mTiltAngle_m, 0x18);
        BOTW_CHECK_OFFSET(Rotate, mTiltAngularSpeed_m, 0x1c);
    }
};
BOTW_CHECK_SIZE(Rotate, 0x20);

} // namespace uking::action
