// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class PlayerLookAtTheFront : public ksys::act::ai::Action {
  public:
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    BOTW_PAD(0x10, 0x4);
    gptr<be<bool>> mIsValid_d{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(PlayerLookAtTheFront, mIsValid_d, 0x14); }
};
BOTW_CHECK_SIZE(PlayerLookAtTheFront, 0x18);

} // namespace uking::action
