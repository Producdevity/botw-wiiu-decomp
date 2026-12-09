// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class GuardianMiniRoot : public ksys::act::ai::Ai {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    void loadParams_();
    bool handleMessage_(const ksys::Message& message);

    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mStatePad[0x110]{};
    gptr<const be<f32>> mNeckRotRatio_s{};
    gptr<const be<s32>> mJustGuardNumForBreak_s{};
    gptr<const be<f32>> mRotStopSpeed_s{};
    gptr<be<s32>> mDamagedCount_a{};
    gptr<be<bool>> mIsTransformedGuardianMini_a{};
    gptr<be<s32>> mGuardianMiniChanceTimeState_a{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(GuardianMiniRoot, mNeckRotRatio_s, 0x130);
        BOTW_CHECK_OFFSET(GuardianMiniRoot, mJustGuardNumForBreak_s, 0x134);
        BOTW_CHECK_OFFSET(GuardianMiniRoot, mRotStopSpeed_s, 0x138);
        BOTW_CHECK_OFFSET(GuardianMiniRoot, mDamagedCount_a, 0x13c);
        BOTW_CHECK_OFFSET(GuardianMiniRoot, mIsTransformedGuardianMini_a, 0x140);
        BOTW_CHECK_OFFSET(GuardianMiniRoot, mGuardianMiniChanceTimeState_a, 0x144);
    }
};
BOTW_CHECK_SIZE(GuardianMiniRoot, 0x148);

} // namespace uking::ai
