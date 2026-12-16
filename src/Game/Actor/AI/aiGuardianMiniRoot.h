// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class GuardianMiniRoot : public ksys::act::ai::Ai {
  public:
    bool init_(sead::Heap* heap);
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
    BOTW_PAD(0x148, 0x58);
    gptr<void> mObj1A0{};
    gptr<void> mObj1A4{};
    BOTW_PAD(0x1a8, 0xa4);
    u8 mFlags24C[3]{};
    u8 mFlags24F[3]{};
    u8 mPad252[2]{};
    u8 mSub254[0x4]{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(GuardianMiniRoot, mNeckRotRatio_s, 0x130);
        BOTW_CHECK_OFFSET(GuardianMiniRoot, mJustGuardNumForBreak_s, 0x134);
        BOTW_CHECK_OFFSET(GuardianMiniRoot, mRotStopSpeed_s, 0x138);
        BOTW_CHECK_OFFSET(GuardianMiniRoot, mDamagedCount_a, 0x13c);
        BOTW_CHECK_OFFSET(GuardianMiniRoot, mIsTransformedGuardianMini_a, 0x140);
        BOTW_CHECK_OFFSET(GuardianMiniRoot, mGuardianMiniChanceTimeState_a, 0x144);
        BOTW_CHECK_OFFSET(GuardianMiniRoot, mObj1A0, 0x1a0);
        BOTW_CHECK_OFFSET(GuardianMiniRoot, mObj1A4, 0x1a4);
        BOTW_CHECK_OFFSET(GuardianMiniRoot, mFlags24C, 0x24c);
        BOTW_CHECK_OFFSET(GuardianMiniRoot, mFlags24F, 0x24f);
        BOTW_CHECK_OFFSET(GuardianMiniRoot, mSub254, 0x254);
    }
};
BOTW_CHECK_SIZE(GuardianMiniRoot, 0x258);

} // namespace uking::ai
