// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class SetExtraEnergyOfPlayer : public ksys::act::ai::Action {
  public:
    bool oneShot_();
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<be<s32>> mValue_d{};
    gptr<be<s32>> mProcessingMode_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SetExtraEnergyOfPlayer, mValue_d, 0x10);
        BOTW_CHECK_OFFSET(SetExtraEnergyOfPlayer, mProcessingMode_d, 0x14);
    }
};
BOTW_CHECK_SIZE(SetExtraEnergyOfPlayer, 0x18);

} // namespace uking::action
