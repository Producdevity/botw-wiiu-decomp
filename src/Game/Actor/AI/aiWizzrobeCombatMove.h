// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class WizzrobeCombatMove : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void leave_();
    void loadParams_();

    bool isChangeable() const;

  protected:
    gptr<const be<s32>> mMoveCountMin_s{};
    gptr<const be<s32>> mMoveCountMax_s{};
    gptr<const be<f32>> mDistY_s{};
    gptr<const be<f32>> mRetryLength_s{};
    gptr<const be<f32>> mMaxDistXZ_s{};
    gptr<const be<f32>> mMinDistXZ_s{};
    gptr<const be<f32>> mEscapeLength_s{};
    sead::SafeString mIgnoreHideActionASName_s{};
    gptr<sead::Vector3f> mTargetPos_d{};
    gptr<sead::Vector3f> mAttPos_d{};
    gptr<be<bool>> mIsWizzrobeInBattleAreaFlag_a{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(WizzrobeCombatMove, mMoveCountMin_s, 0x20);
        BOTW_CHECK_OFFSET(WizzrobeCombatMove, mMoveCountMax_s, 0x24);
        BOTW_CHECK_OFFSET(WizzrobeCombatMove, mDistY_s, 0x28);
        BOTW_CHECK_OFFSET(WizzrobeCombatMove, mRetryLength_s, 0x2c);
        BOTW_CHECK_OFFSET(WizzrobeCombatMove, mMaxDistXZ_s, 0x30);
        BOTW_CHECK_OFFSET(WizzrobeCombatMove, mMinDistXZ_s, 0x34);
        BOTW_CHECK_OFFSET(WizzrobeCombatMove, mEscapeLength_s, 0x38);
        BOTW_CHECK_OFFSET(WizzrobeCombatMove, mIgnoreHideActionASName_s, 0x3c);
        BOTW_CHECK_OFFSET(WizzrobeCombatMove, mTargetPos_d, 0x44);
        BOTW_CHECK_OFFSET(WizzrobeCombatMove, mAttPos_d, 0x48);
        BOTW_CHECK_OFFSET(WizzrobeCombatMove, mIsWizzrobeInBattleAreaFlag_a, 0x4c);
    }
};
BOTW_CHECK_SIZE(WizzrobeCombatMove, 0x50);

} // namespace uking::ai
