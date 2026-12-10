// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class ForkNoWeaponAttack : public ksys::act::ai::Action {
  public:
    void leave_();
    void loadParams_();
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    BOTW_PAD(0x10, 0x48);
    gptr<const be<s32>> mTargetBone_s{};
    gptr<const be<s32>> mSeqBank_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ForkNoWeaponAttack, mTargetBone_s, 0x58);
        BOTW_CHECK_OFFSET(ForkNoWeaponAttack, mSeqBank_s, 0x5c);
    }
};
BOTW_CHECK_SIZE(ForkNoWeaponAttack, 0x60);

} // namespace uking::action
