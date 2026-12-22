// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class AttackJumpToTarget : public ksys::act::ai::Action {
  public:
    static void destroy(AttackJumpToTarget* self, u32 flags);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    u8 mStatePad[0x78]{};
    gptr<const be<s32>> mWeaponIdx_s{};
    gptr<const be<f32>> mJustAvoidSideDist_s{};
    gptr<const be<f32>> mJustAvoidBackDist_s{};
    gptr<const be<f32>> mJustAvoidAngle_s{};
    gptr<const be<bool>> mIsIgnoreSmallHit_s{};
    gptr<const be<f32>> mPosOffsetDist_s{};
    gptr<const be<bool>> mIsCheckNoChangeAS_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(AttackJumpToTarget, mWeaponIdx_s, 0x88);
        BOTW_CHECK_OFFSET(AttackJumpToTarget, mJustAvoidSideDist_s, 0x8c);
        BOTW_CHECK_OFFSET(AttackJumpToTarget, mJustAvoidBackDist_s, 0x90);
        BOTW_CHECK_OFFSET(AttackJumpToTarget, mJustAvoidAngle_s, 0x94);
        BOTW_CHECK_OFFSET(AttackJumpToTarget, mIsIgnoreSmallHit_s, 0x98);
        BOTW_CHECK_OFFSET(AttackJumpToTarget, mPosOffsetDist_s, 0x9c);
        BOTW_CHECK_OFFSET(AttackJumpToTarget, mIsCheckNoChangeAS_s, 0xa0);
    }
};
BOTW_CHECK_SIZE(AttackJumpToTarget, 0xa4);

} // namespace uking::action
