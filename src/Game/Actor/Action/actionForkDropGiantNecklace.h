// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class ForkDropGiantNecklace : public ksys::act::ai::Action {
  public:
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<void> mGiantNecklaceUnit_a{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ForkDropGiantNecklace, mGiantNecklaceUnit_a, 0x10);
    }
};
BOTW_CHECK_SIZE(ForkDropGiantNecklace, 0x14);

} // namespace uking::action
