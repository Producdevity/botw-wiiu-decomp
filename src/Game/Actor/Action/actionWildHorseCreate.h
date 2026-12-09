// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class WildHorseCreate : public ksys::act::ai::Action {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<const be<s32>> mMinCreateNum_s{};
    gptr<const be<s32>> mMaxCreateNum_s{};
    gptr<const be<s32>> mWildHorseCreateNum_m{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(WildHorseCreate, mMinCreateNum_s, 0x10);
        BOTW_CHECK_OFFSET(WildHorseCreate, mMaxCreateNum_s, 0x14);
        BOTW_CHECK_OFFSET(WildHorseCreate, mWildHorseCreateNum_m, 0x18);
    }
};
BOTW_CHECK_SIZE(WildHorseCreate, 0x1c);

} // namespace uking::action
