// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class ForkSwarmAttack : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void loadParams_();

  protected:
    gptr<const be<s32>> mAttackIntensity_s{};
    gptr<const be<bool>> mIsAttackOnce_s{};
    be<u8> mHasAttacked{};
    BOTW_PAD(0x19, 0x03);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ForkSwarmAttack, mAttackIntensity_s, 0x10);
        BOTW_CHECK_OFFSET(ForkSwarmAttack, mIsAttackOnce_s, 0x14);
        BOTW_CHECK_OFFSET(ForkSwarmAttack, mHasAttacked, 0x18);
    }
};
BOTW_CHECK_SIZE(ForkSwarmAttack, 0x1c);

} // namespace uking::action
