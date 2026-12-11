// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class RotatedWait : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<s32>> mRotAxis_m{};
    gptr<const be<f32>> mTiltAngle_m{};
    BOTW_PAD(0x18, 0x04);
    sead::Vector3f mAxis{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(RotatedWait, mRotAxis_m, 0x10);
        BOTW_CHECK_OFFSET(RotatedWait, mTiltAngle_m, 0x14);
        BOTW_CHECK_OFFSET(RotatedWait, mAxis, 0x1c);
    }
};
BOTW_CHECK_SIZE(RotatedWait, 0x28);

} // namespace uking::action
