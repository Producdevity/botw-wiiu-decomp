// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class IncreaseNumHeroSeal : public ksys::act::ai::Action {
  public:
    void calc_();
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<be<s32>> mRelicPattern_d{};
    gptr<be<s32>> mValue_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(IncreaseNumHeroSeal, mRelicPattern_d, 0x10);
        BOTW_CHECK_OFFSET(IncreaseNumHeroSeal, mValue_d, 0x14);
    }
};
BOTW_CHECK_SIZE(IncreaseNumHeroSeal, 0x18);

} // namespace uking::action
