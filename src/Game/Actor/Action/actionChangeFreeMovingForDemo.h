// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class ChangeFreeMovingForDemo : public ksys::act::ai::Action {
  public:
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<be<bool>> mSetFreeMoving_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ChangeFreeMovingForDemo, mSetFreeMoving_d, 0x10);
    }
};
BOTW_CHECK_SIZE(ChangeFreeMovingForDemo, 0x14);

} // namespace uking::action
