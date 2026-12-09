// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class SiteBossBowRoot : public ksys::act::ai::Ai {
  public:
    void leave_();
    void loadParams_();

    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mStatePad[0x70]{};
    gptr<const be<s32>> mArrowRainAttackPower_s{};
    gptr<const be<s32>> mAtMinPower_s{};
    gptr<const be<s32>> mReflectArrowAttackPower_s{};
    sead::SafeString mDemoName_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SiteBossBowRoot, mArrowRainAttackPower_s, 0x90);
        BOTW_CHECK_OFFSET(SiteBossBowRoot, mAtMinPower_s, 0x94);
        BOTW_CHECK_OFFSET(SiteBossBowRoot, mReflectArrowAttackPower_s, 0x98);
        BOTW_CHECK_OFFSET(SiteBossBowRoot, mDemoName_s, 0x9c);
    }
};
BOTW_CHECK_SIZE(SiteBossBowRoot, 0xa4);

} // namespace uking::ai
