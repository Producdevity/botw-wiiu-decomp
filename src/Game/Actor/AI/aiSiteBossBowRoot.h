// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class SiteBossBowRoot : public ksys::act::ai::Ai {
  public:
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    void loadParams_();

    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mPad20[0x4]{};
    gptr<const be<s32>> mAttackStep24_s{};
    u8 mPad28[0x1c]{};
    gptr<const be<u8>> mFlag44_s{};
    u8 mPad48[0x48]{};
    gptr<const be<s32>> mArrowRainAttackPower_s{};
    gptr<const be<s32>> mAtMinPower_s{};
    gptr<const be<s32>> mReflectArrowAttackPower_s{};
    sead::SafeString mDemoName_s{};
    be<s32> mPhaseState{};
    be<u8> mHasActiveEffect{};
    u8 mPadA9[3]{};
    u8 mLinkAc[0x10]{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SiteBossBowRoot, mAttackStep24_s, 0x24);
        BOTW_CHECK_OFFSET(SiteBossBowRoot, mFlag44_s, 0x44);
        BOTW_CHECK_OFFSET(SiteBossBowRoot, mArrowRainAttackPower_s, 0x90);
        BOTW_CHECK_OFFSET(SiteBossBowRoot, mAtMinPower_s, 0x94);
        BOTW_CHECK_OFFSET(SiteBossBowRoot, mReflectArrowAttackPower_s, 0x98);
        BOTW_CHECK_OFFSET(SiteBossBowRoot, mDemoName_s, 0x9c);
        BOTW_CHECK_OFFSET(SiteBossBowRoot, mPhaseState, 0xa4);
        BOTW_CHECK_OFFSET(SiteBossBowRoot, mHasActiveEffect, 0xa8);
        BOTW_CHECK_OFFSET(SiteBossBowRoot, mLinkAc, 0xac);
    }
};
BOTW_CHECK_SIZE(SiteBossBowRoot, 0xbc);

} // namespace uking::ai
