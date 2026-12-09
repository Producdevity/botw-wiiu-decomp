// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class AssassinCallSelect : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    bool init_(sead::Heap* heap);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    sead::SafeString mChangeDemoName_s{};
    sead::SafeString mChangeDemoEPName_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(AssassinCallSelect, mChangeDemoName_s, 0x20);
        BOTW_CHECK_OFFSET(AssassinCallSelect, mChangeDemoEPName_s, 0x28);
    }
};
BOTW_CHECK_SIZE(AssassinCallSelect, 0x30);

} // namespace uking::ai
