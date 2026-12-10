// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class SetDispStaminaGauge : public ksys::act::ai::Action {
  public:
    bool oneShot_();
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<be<bool>> mIsDisplay_d{};
    gptr<be<bool>> mIsDisplayEx_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SetDispStaminaGauge, mIsDisplay_d, 0x10);
        BOTW_CHECK_OFFSET(SetDispStaminaGauge, mIsDisplayEx_d, 0x14);
    }
};
BOTW_CHECK_SIZE(SetDispStaminaGauge, 0x18);

} // namespace uking::action
