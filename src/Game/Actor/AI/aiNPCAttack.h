// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class NPCAttack : public ksys::act::ai::Ai {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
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
    be<u8> mFlag4c{};
    be<u8> mFlag4d{};
    u8 mPad4e[2]{};
    be<u32> mActionParam50{};
    gptr<void> mNpcActor54{};
    be<f32> mActionTimer0{};
    be<f32> mActionTimer1{};
    be<f32> mActionTimer2{};
    be<f32> mGuardTimer0{};
    be<f32> mGuardTimer1{};
    be<f32> mGuardTimer2{};
    be<f32> mChanceTimer0{};
    be<f32> mChanceTimer1{};
    be<f32> mChanceTimer2{};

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
        BOTW_CHECK_OFFSET(NPCAttack, mFlag4c, 0x4c);
        BOTW_CHECK_OFFSET(NPCAttack, mFlag4d, 0x4d);
        BOTW_CHECK_OFFSET(NPCAttack, mActionParam50, 0x50);
        BOTW_CHECK_OFFSET(NPCAttack, mNpcActor54, 0x54);
        BOTW_CHECK_OFFSET(NPCAttack, mActionTimer0, 0x58);
        BOTW_CHECK_OFFSET(NPCAttack, mGuardTimer0, 0x64);
        BOTW_CHECK_OFFSET(NPCAttack, mChanceTimer0, 0x70);
    }
};
BOTW_CHECK_SIZE(NPCAttack, 0x7c);

} // namespace uking::ai
