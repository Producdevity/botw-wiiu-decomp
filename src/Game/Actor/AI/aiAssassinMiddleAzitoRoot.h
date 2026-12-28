// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class AssassinMiddleAzitoRoot : public ksys::act::ai::Ai {
  public:
    static AssassinMiddleAzitoRoot* construct(AssassinMiddleAzitoRoot* self, const InitArg* arg);
    void loadParams_();
    bool handleMessage_(const ksys::Message& msg);

  protected:
    u8 mStatePad[0x2b8]{};
    sead::SafeString mEntryPoint_s{};
    sead::SafeString mDemoName_s{};
    sead::SafeString mLikeItem_s{};
    BOTW_PAD(0x2f0, 0xcc);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(AssassinMiddleAzitoRoot, mEntryPoint_s, 0x2d8);
        BOTW_CHECK_OFFSET(AssassinMiddleAzitoRoot, mDemoName_s, 0x2e0);
        BOTW_CHECK_OFFSET(AssassinMiddleAzitoRoot, mLikeItem_s, 0x2e8);
    }
};
BOTW_CHECK_SIZE(AssassinMiddleAzitoRoot, 0x3bc);

} // namespace uking::ai
