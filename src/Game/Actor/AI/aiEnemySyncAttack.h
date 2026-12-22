// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class EnemySyncAttack : public ksys::act::ai::Ai {
  public:
    static EnemySyncAttack* construct(EnemySyncAttack* self, const InitArg* arg);

    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<const be<s32>> mNormalASSlot_s{};
    gptr<const be<s32>> mAttackASSlot_s{};
    sead::SafeString mRootNodeName_s{};
    sead::SafeString mAttackNodeName_s{};
    sead::SafeString mAttackNodeNameWait_s{};
    sead::SafeString mAttackASName_s{};
    sead::SafeString mAtNodeName_s{};
    gptr<const be<f32>> mJustAvoidCheckLength_s{};
    gptr<const be<f32>> mJustAvoidCheckAngle_s{};
    gptr<const be<f32>> mAttackDistMin_s{};
    gptr<const be<f32>> mAttackDistMax_s{};
    gptr<const be<s32>> mAttackInterval_s{};
    gptr<const be<s32>> mAttackIntervalRand_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(EnemySyncAttack, mNormalASSlot_s, 0x20);
        BOTW_CHECK_OFFSET(EnemySyncAttack, mAttackASSlot_s, 0x24);
        BOTW_CHECK_OFFSET(EnemySyncAttack, mRootNodeName_s, 0x28);
        BOTW_CHECK_OFFSET(EnemySyncAttack, mAttackNodeName_s, 0x30);
        BOTW_CHECK_OFFSET(EnemySyncAttack, mAttackNodeNameWait_s, 0x38);
        BOTW_CHECK_OFFSET(EnemySyncAttack, mAttackASName_s, 0x40);
        BOTW_CHECK_OFFSET(EnemySyncAttack, mAtNodeName_s, 0x48);
        BOTW_CHECK_OFFSET(EnemySyncAttack, mJustAvoidCheckLength_s, 0x50);
        BOTW_CHECK_OFFSET(EnemySyncAttack, mJustAvoidCheckAngle_s, 0x54);
        BOTW_CHECK_OFFSET(EnemySyncAttack, mAttackDistMin_s, 0x58);
        BOTW_CHECK_OFFSET(EnemySyncAttack, mAttackDistMax_s, 0x5c);
        BOTW_CHECK_OFFSET(EnemySyncAttack, mAttackInterval_s, 0x60);
        BOTW_CHECK_OFFSET(EnemySyncAttack, mAttackIntervalRand_s, 0x64);
    }
};
BOTW_CHECK_SIZE(EnemySyncAttack, 0x68);

} // namespace uking::ai
