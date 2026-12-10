// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class EventAppearGolfCount : public ksys::act::ai::Action {
  public:
    bool oneShot_();
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    sead::SafeString mGameDataIntTargetCounter_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(EventAppearGolfCount, mGameDataIntTargetCounter_d, 0x10);
    }
};
BOTW_CHECK_SIZE(EventAppearGolfCount, 0x18);

} // namespace uking::action
