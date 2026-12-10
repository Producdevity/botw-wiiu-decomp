// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class ForkSwarmAttack : public ksys::act::ai::Action {
  public:
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void loadParams_();

  protected:
    gptr<const be<s32>> mAttackIntensity_s{};
    gptr<const be<bool>> mIsAttackOnce_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ForkSwarmAttack, mAttackIntensity_s, 0x10);
        BOTW_CHECK_OFFSET(ForkSwarmAttack, mIsAttackOnce_s, 0x14);
    }
};
BOTW_CHECK_SIZE(ForkSwarmAttack, 0x18);

} // namespace uking::action
