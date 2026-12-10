// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class ForkWaitCloseGanonShoutMsgClose : public ksys::act::ai::Action {
  public:
    bool isChangeable() const;
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<be<bool>> mInBeastGanonVoiceSequence_a{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ForkWaitCloseGanonShoutMsgClose, mInBeastGanonVoiceSequence_a, 0x10);
    }
};
BOTW_CHECK_SIZE(ForkWaitCloseGanonShoutMsgClose, 0x14);

} // namespace uking::action
