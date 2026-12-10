// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class GuardianAimBeamWithAS : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    BOTW_PAD(0x10, 0xc8);
    gptr<const be<bool>> mIsChangeable_s{};
    sead::SafeString mASName_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(GuardianAimBeamWithAS, mIsChangeable_s, 0xd8);
        BOTW_CHECK_OFFSET(GuardianAimBeamWithAS, mASName_s, 0xdc);
    }
};
BOTW_CHECK_SIZE(GuardianAimBeamWithAS, 0xe4);

} // namespace uking::action
