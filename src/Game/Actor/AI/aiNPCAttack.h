// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class NPCAttack : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<const be<s32>> mActionBaseTime_s{};
    gptr<const be<s32>> mActionTimePlay_s{};
    gptr<const be<s32>> mActionRate_s{};
    gptr<const be<s32>> mAttackRate_s{};
    gptr<const be<s32>> mAttackModeTime_s{};
    gptr<const be<s32>> mGuardModeTime_s{};
    gptr<const be<s32>> mEnemyChanceTime_s{};
    gptr<be<f32>> mTerrorLevel_d{};
    gptr<be<bool>> mIsBattleStart_d{};
    gptr<sead::Vector3f> mTargetPos_d{};
    gptr<ksys::act::BaseProcLink> mEnemyLink_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(NPCAttack, mActionBaseTime_s, 0x20);
        BOTW_CHECK_OFFSET(NPCAttack, mActionTimePlay_s, 0x24);
        BOTW_CHECK_OFFSET(NPCAttack, mActionRate_s, 0x28);
        BOTW_CHECK_OFFSET(NPCAttack, mAttackRate_s, 0x2c);
        BOTW_CHECK_OFFSET(NPCAttack, mAttackModeTime_s, 0x30);
        BOTW_CHECK_OFFSET(NPCAttack, mGuardModeTime_s, 0x34);
        BOTW_CHECK_OFFSET(NPCAttack, mEnemyChanceTime_s, 0x38);
        BOTW_CHECK_OFFSET(NPCAttack, mTerrorLevel_d, 0x3c);
        BOTW_CHECK_OFFSET(NPCAttack, mIsBattleStart_d, 0x40);
        BOTW_CHECK_OFFSET(NPCAttack, mTargetPos_d, 0x44);
        BOTW_CHECK_OFFSET(NPCAttack, mEnemyLink_d, 0x48);
    }
};
BOTW_CHECK_SIZE(NPCAttack, 0x4c);

} // namespace uking::ai
