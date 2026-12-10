// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class GuardianBeamFire : public ksys::act::ai::Action {
  public:
    void loadParams_();
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    BOTW_PAD(0x10, 0x34);
    gptr<const be<f32>> mSpeed_s{};
    gptr<sead::Vector3f> mEyePos_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(GuardianBeamFire, mSpeed_s, 0x44);
        BOTW_CHECK_OFFSET(GuardianBeamFire, mEyePos_d, 0x48);
    }
};
BOTW_CHECK_SIZE(GuardianBeamFire, 0x4c);

} // namespace uking::action
