// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class ImmediateStopOwnedHorse : public ksys::act::ai::Action {
  public:
    bool oneShot_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void loadParams_();

  protected:
    gptr<be<bool>> mResetChargeNum_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ImmediateStopOwnedHorse, mResetChargeNum_d, 0x10);
    }
};
BOTW_CHECK_SIZE(ImmediateStopOwnedHorse, 0x14);

} // namespace uking::action
