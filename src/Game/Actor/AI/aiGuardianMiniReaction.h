// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class GuardianMiniReaction : public ksys::act::ai::Ai {
  public:
    static GuardianMiniReaction* construct(GuardianMiniReaction* self, const InitArg* arg);
    void calc_();
    void leave_();
    void loadParams_();

    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mStatePad[0x1c]{};
    sead::SafeString mRootNodeName_s{};
    sead::SafeString mArm1NodeName_s{};
    sead::SafeString mArm2NodeName_s{};
    sead::SafeString mArm3NodeName_s{};
    gptr<const be<s32>> mASSlotRight_s{};
    gptr<const be<s32>> mASSlotLeft_s{};
    gptr<const be<s32>> mASSlotBack_s{};
    sead::SafeString mPreAttackASRight_s{};
    sead::SafeString mPreAttackASLeft_s{};
    gptr<const be<s32>> mJustGuardNumForBreak_s{};
    gptr<const be<bool>> mIsChangeWeapon_s{};
    gptr<be<s32>> mGuardianMiniChanceTimeState_a{};
    BOTW_PAD(0x84, 0x08);
    u8 mSub8C[0xc]{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(GuardianMiniReaction, mRootNodeName_s, 0x3c);
        BOTW_CHECK_OFFSET(GuardianMiniReaction, mArm1NodeName_s, 0x44);
        BOTW_CHECK_OFFSET(GuardianMiniReaction, mArm2NodeName_s, 0x4c);
        BOTW_CHECK_OFFSET(GuardianMiniReaction, mArm3NodeName_s, 0x54);
        BOTW_CHECK_OFFSET(GuardianMiniReaction, mASSlotRight_s, 0x5c);
        BOTW_CHECK_OFFSET(GuardianMiniReaction, mASSlotLeft_s, 0x60);
        BOTW_CHECK_OFFSET(GuardianMiniReaction, mASSlotBack_s, 0x64);
        BOTW_CHECK_OFFSET(GuardianMiniReaction, mPreAttackASRight_s, 0x68);
        BOTW_CHECK_OFFSET(GuardianMiniReaction, mPreAttackASLeft_s, 0x70);
        BOTW_CHECK_OFFSET(GuardianMiniReaction, mJustGuardNumForBreak_s, 0x78);
        BOTW_CHECK_OFFSET(GuardianMiniReaction, mIsChangeWeapon_s, 0x7c);
        BOTW_CHECK_OFFSET(GuardianMiniReaction, mGuardianMiniChanceTimeState_a, 0x80);
        BOTW_CHECK_OFFSET(GuardianMiniReaction, mSub8C, 0x8c);
    }
};
BOTW_CHECK_SIZE(GuardianMiniReaction, 0x98);

} // namespace uking::ai
