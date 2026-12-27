// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class EnemyDefaultReaction : public ksys::act::ai::Ai {
  public:
    void calc_();
    void loadParams_();

    bool isChangeable() const;
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<s32>> mJustGuardTimesMin_s{};
    gptr<const be<s32>> mJustGuardTimesMax_s{};
    gptr<const be<s32>> mSmallDamageCancelTimes_s{};
    gptr<const be<bool>> mInComboSmallDamageNoCancel_s{};
    be<u32> mField30{};
    be<u32> mRemainingSmallDamageCancelTimes{};
    u8 mPendingDamageCheck{};
    u8 mReactionFlag39{};
    u8 mIsGrabbed{};
    BOTW_PAD(0x3b, 0x01);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(EnemyDefaultReaction, mJustGuardTimesMin_s, 0x20);
        BOTW_CHECK_OFFSET(EnemyDefaultReaction, mJustGuardTimesMax_s, 0x24);
        BOTW_CHECK_OFFSET(EnemyDefaultReaction, mSmallDamageCancelTimes_s, 0x28);
        BOTW_CHECK_OFFSET(EnemyDefaultReaction, mInComboSmallDamageNoCancel_s, 0x2c);
        BOTW_CHECK_OFFSET(EnemyDefaultReaction, mField30, 0x30);
        BOTW_CHECK_OFFSET(EnemyDefaultReaction, mRemainingSmallDamageCancelTimes, 0x34);
        BOTW_CHECK_OFFSET(EnemyDefaultReaction, mPendingDamageCheck, 0x38);
        BOTW_CHECK_OFFSET(EnemyDefaultReaction, mReactionFlag39, 0x39);
        BOTW_CHECK_OFFSET(EnemyDefaultReaction, mIsGrabbed, 0x3a);
    }
};
BOTW_CHECK_SIZE(EnemyDefaultReaction, 0x3c);

} // namespace uking::ai
