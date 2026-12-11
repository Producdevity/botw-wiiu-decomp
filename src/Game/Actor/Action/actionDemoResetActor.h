// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class DemoResetActor : public ksys::act::ai::Action {
  public:
    bool oneShot_();
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    sead::SafeString mActorName_d{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(DemoResetActor, mActorName_d, 0x10); }
};
BOTW_CHECK_SIZE(DemoResetActor, 0x18);

} // namespace uking::action
