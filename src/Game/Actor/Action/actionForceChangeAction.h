// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class ForceChangeAction : public ksys::act::ai::Action {
  public:
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    sead::SafeString mTree_s{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(ForceChangeAction, mTree_s, 0x10); }
};
BOTW_CHECK_SIZE(ForceChangeAction, 0x18);

} // namespace uking::action
