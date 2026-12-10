// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class AssassinMiddleAzitoNoMemberDemo : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void leave_();
    bool handleMessage_(const ksys::Message& msg);
    void loadParams_();

  protected:
    gptr<const be<s32>> mDelayTimeMin_s{};
    gptr<const be<s32>> mDelayTimeMax_s{};
    u8 mMessageHandler[0x1c]{};
    u8 mIsDemoBlocked{};
    u8 mAlignPad[0x3]{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(AssassinMiddleAzitoNoMemberDemo, mDelayTimeMin_s, 0x20);
        BOTW_CHECK_OFFSET(AssassinMiddleAzitoNoMemberDemo, mDelayTimeMax_s, 0x24);
        BOTW_CHECK_OFFSET(AssassinMiddleAzitoNoMemberDemo, mMessageHandler, 0x28);
        BOTW_CHECK_OFFSET(AssassinMiddleAzitoNoMemberDemo, mIsDemoBlocked, 0x44);
    }
};
BOTW_CHECK_SIZE(AssassinMiddleAzitoNoMemberDemo, 0x48);

} // namespace uking::ai
