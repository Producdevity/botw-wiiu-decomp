// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class DemoGetItemAnimStop : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    sead::SafeString mWaitASKeyName_s{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(DemoGetItemAnimStop, mWaitASKeyName_s, 0x10); }
};
BOTW_CHECK_SIZE(DemoGetItemAnimStop, 0x18);

} // namespace uking::action
