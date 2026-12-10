// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class ForkWeaponAttackBase : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    bool init_(sead::Heap* heap);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    u8 mStatePad[0x18]{};
    gptr<const be<s32>> mSeqBank_s{};
    gptr<const be<s32>> mTargetBone_s{};
    gptr<const be<bool>> mIsNoRod_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ForkWeaponAttackBase, mSeqBank_s, 0x28);
        BOTW_CHECK_OFFSET(ForkWeaponAttackBase, mTargetBone_s, 0x2c);
        BOTW_CHECK_OFFSET(ForkWeaponAttackBase, mIsNoRod_s, 0x30);
    }
};
BOTW_CHECK_SIZE(ForkWeaponAttackBase, 0x34);

} // namespace uking::action
