// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class ForkEmitChmFieldFromWeapon : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    BOTW_PAD(0x10, 0x4c);
    gptr<const be<s32>> mWeaponIdx_s{};
    gptr<const be<s32>> mSeqBank_s{};
    gptr<const be<s32>> mTargetBone_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ForkEmitChmFieldFromWeapon, mWeaponIdx_s, 0x5c);
        BOTW_CHECK_OFFSET(ForkEmitChmFieldFromWeapon, mSeqBank_s, 0x60);
        BOTW_CHECK_OFFSET(ForkEmitChmFieldFromWeapon, mTargetBone_s, 0x64);
    }
};
BOTW_CHECK_SIZE(ForkEmitChmFieldFromWeapon, 0x68);

} // namespace uking::action
