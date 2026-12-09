// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class IncredibleAction : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void loadParams_();

  protected:
    gptr<const be<bool>> mIsInvincible_s{};
    gptr<const be<bool>> mIsUnmoving_s{};
    gptr<const be<bool>> mIsNoCollide_s{};
    gptr<const be<bool>> mIsUseIncredibleActionDCCallback_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(IncredibleAction, mIsInvincible_s, 0x20);
        BOTW_CHECK_OFFSET(IncredibleAction, mIsUnmoving_s, 0x24);
        BOTW_CHECK_OFFSET(IncredibleAction, mIsNoCollide_s, 0x28);
        BOTW_CHECK_OFFSET(IncredibleAction, mIsUseIncredibleActionDCCallback_s, 0x2c);
    }
};
BOTW_CHECK_SIZE(IncredibleAction, 0x30);

} // namespace uking::ai
