// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class SoundTriggerFadeAction : public ksys::act::ai::Action {
  public:
    bool oneShot_();
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    sead::SafeString mSound_d{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(SoundTriggerFadeAction, mSound_d, 0x10); }
};
BOTW_CHECK_SIZE(SoundTriggerFadeAction, 0x18);

} // namespace uking::action
