// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class AssassinBossFirstRangeKeepMove : public ksys::act::ai::Ai {
  public:
    static void destroy(AssassinBossFirstRangeKeepMove* self, u32 flags);
    void loadParams_();

    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mStatePad[0x84]{};
    gptr<const be<f32>> mNoMoveAnchorDist_s{};
    sead::SafeString mAnchorName_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(AssassinBossFirstRangeKeepMove, mNoMoveAnchorDist_s, 0xa4);
        BOTW_CHECK_OFFSET(AssassinBossFirstRangeKeepMove, mAnchorName_s, 0xa8);
    }
};
BOTW_CHECK_SIZE(AssassinBossFirstRangeKeepMove, 0xb0);

} // namespace uking::ai
