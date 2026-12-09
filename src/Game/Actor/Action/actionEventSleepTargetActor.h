// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class EventSleepTargetActor : public ksys::act::ai::Action {
  public:
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    sead::SafeString mActorName_d{};
    sead::SafeString mInstanceName_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(EventSleepTargetActor, mActorName_d, 0x10);
        BOTW_CHECK_OFFSET(EventSleepTargetActor, mInstanceName_d, 0x18);
    }
};
BOTW_CHECK_SIZE(EventSleepTargetActor, 0x20);

} // namespace uking::action
