// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class AnmDrivenMoveAttack : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    BOTW_PAD(0x10, 0x1c);
    gptr<const be<s32>> mWeaponIdx_s{};
    gptr<const be<f32>> mJustAvoidDist_s{};
    gptr<const be<bool>> mIsForceGuardBreak_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(AnmDrivenMoveAttack, mWeaponIdx_s, 0x2c);
        BOTW_CHECK_OFFSET(AnmDrivenMoveAttack, mJustAvoidDist_s, 0x30);
        BOTW_CHECK_OFFSET(AnmDrivenMoveAttack, mIsForceGuardBreak_s, 0x34);
    }
};
BOTW_CHECK_SIZE(AnmDrivenMoveAttack, 0x38);

} // namespace uking::action
