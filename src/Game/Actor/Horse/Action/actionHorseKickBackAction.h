// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class HorseKickBackAction : public ksys::act::ai::Action {
  public:
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<s32>> mSucceedGear_s{};
    sead::SafeString mASName_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(HorseKickBackAction, mSucceedGear_s, 0x10);
        BOTW_CHECK_OFFSET(HorseKickBackAction, mASName_s, 0x14);
    }
};
BOTW_CHECK_SIZE(HorseKickBackAction, 0x1c);

} // namespace uking::action
