// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class EventCancelSleepTargetActor : public ksys::act::ai::Action {
  public:
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    sead::SafeString mActorName_d{};
    sead::SafeString mInstanceName_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(EventCancelSleepTargetActor, mActorName_d, 0x10);
        BOTW_CHECK_OFFSET(EventCancelSleepTargetActor, mInstanceName_d, 0x18);
    }
};
BOTW_CHECK_SIZE(EventCancelSleepTargetActor, 0x20);

} // namespace uking::action
