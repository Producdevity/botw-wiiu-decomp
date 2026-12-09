// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class BeginObservation : public ksys::act::ai::Action {
  public:
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    sead::SafeString mEventFlowName_m{};
    sead::SafeString mEventFlowEntryName_m{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(BeginObservation, mEventFlowName_m, 0x10);
        BOTW_CHECK_OFFSET(BeginObservation, mEventFlowEntryName_m, 0x18);
    }
};
BOTW_CHECK_SIZE(BeginObservation, 0x20);

} // namespace uking::action
