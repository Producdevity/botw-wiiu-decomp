// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class SiteBossSpearLifeSelector : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void leave_();
    void loadParams_();

  protected:
    gptr<const be<f32>> mPatternChangeLife2_s{};
    gptr<const be<f32>> mPatternChangeLife3_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SiteBossSpearLifeSelector, mPatternChangeLife2_s, 0x20);
        BOTW_CHECK_OFFSET(SiteBossSpearLifeSelector, mPatternChangeLife3_s, 0x24);
    }
};
BOTW_CHECK_SIZE(SiteBossSpearLifeSelector, 0x28);

} // namespace uking::ai
