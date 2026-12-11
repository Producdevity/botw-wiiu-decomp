// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class GuardianBeamAttack : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void enter_(ksys::act::ai::InlineParamPack* params);
    void loadParams_();

  protected:
    u8 mStatePad[0x28]{};
    gptr<void> mField48{};
    gptr<const be<f32>> mLightRadius_s{};
    gptr<const be<f32>> mLightLength_s{};
    gptr<const be<f32>> mLightLengthOffset_s{};
    gptr<const be<f32>> mEarSpeed_s{};
    gptr<const be<bool>> mAdjustRadius_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(GuardianBeamAttack, mField48, 0x48);
        BOTW_CHECK_OFFSET(GuardianBeamAttack, mLightRadius_s, 0x4c);
        BOTW_CHECK_OFFSET(GuardianBeamAttack, mLightLength_s, 0x50);
        BOTW_CHECK_OFFSET(GuardianBeamAttack, mLightLengthOffset_s, 0x54);
        BOTW_CHECK_OFFSET(GuardianBeamAttack, mEarSpeed_s, 0x58);
        BOTW_CHECK_OFFSET(GuardianBeamAttack, mAdjustRadius_s, 0x5c);
    }
};
BOTW_CHECK_SIZE(GuardianBeamAttack, 0x60);

} // namespace uking::ai
