// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class NPCWait : public ksys::act::ai::Action {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<bool>> mIsIgnoreSameKey_s{};
    sead::SafeString mASName_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(NPCWait, mIsIgnoreSameKey_s, 0x10);
        BOTW_CHECK_OFFSET(NPCWait, mASName_s, 0x14);
    }
};
BOTW_CHECK_SIZE(NPCWait, 0x1c);

} // namespace uking::action
