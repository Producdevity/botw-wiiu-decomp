// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class ExitGame : public ksys::act::ai::Action {
  public:
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<be<s32>> mShowLogo_d{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(ExitGame, mShowLogo_d, 0x10); }
};
BOTW_CHECK_SIZE(ExitGame, 0x14);

} // namespace uking::action
