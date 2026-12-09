// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class AssassinMiddleAzitoNoMemberDemo : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void loadParams_();

  protected:
    gptr<const be<s32>> mDelayTimeMin_s{};
    gptr<const be<s32>> mDelayTimeMax_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(AssassinMiddleAzitoNoMemberDemo, mDelayTimeMin_s, 0x20);
        BOTW_CHECK_OFFSET(AssassinMiddleAzitoNoMemberDemo, mDelayTimeMax_s, 0x24);
    }
};
BOTW_CHECK_SIZE(AssassinMiddleAzitoNoMemberDemo, 0x28);

} // namespace uking::ai
