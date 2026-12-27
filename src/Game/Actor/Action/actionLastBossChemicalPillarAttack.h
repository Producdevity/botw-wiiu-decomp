// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class LastBossChemicalPillarAttack : public ksys::act::ai::Action {
  public:
    bool isChangeable() const;
    bool init_(sead::Heap* heap);
    void leave_();
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<const be<s32>> mPillarNum_s{};
    gptr<const be<f32>> mAttackEndWait_s{};
    gptr<const be<f32>> mCreateInterval_s{};
    gptr<const be<f32>> mPillarYOffset_s{};
    be<u32> mPillarCount{};
    be<u32> mField24{};
    be<u32> mField28{};
    u8 mFlag2c{};
    u8 mFlag2d{};
    u8 mFlag2e{};
    u8 mPad2f{};
    be<f32> mCreateTimer{};
    be<f32> mCreateTimerReset{};
    be<f32> mField38{};
    be<f32> mEndWaitTimer{};
    be<f32> mField40{};
    be<f32> mField44{};
    u8 mTurnCtrl[0x24]{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(LastBossChemicalPillarAttack, mPillarNum_s, 0x10);
        BOTW_CHECK_OFFSET(LastBossChemicalPillarAttack, mAttackEndWait_s, 0x14);
        BOTW_CHECK_OFFSET(LastBossChemicalPillarAttack, mCreateInterval_s, 0x18);
        BOTW_CHECK_OFFSET(LastBossChemicalPillarAttack, mPillarYOffset_s, 0x1c);
        BOTW_CHECK_OFFSET(LastBossChemicalPillarAttack, mPillarCount, 0x20);
        BOTW_CHECK_OFFSET(LastBossChemicalPillarAttack, mFlag2c, 0x2c);
        BOTW_CHECK_OFFSET(LastBossChemicalPillarAttack, mFlag2e, 0x2e);
        BOTW_CHECK_OFFSET(LastBossChemicalPillarAttack, mCreateTimer, 0x30);
        BOTW_CHECK_OFFSET(LastBossChemicalPillarAttack, mEndWaitTimer, 0x3c);
        BOTW_CHECK_OFFSET(LastBossChemicalPillarAttack, mTurnCtrl, 0x48);
    }
};
BOTW_CHECK_SIZE(LastBossChemicalPillarAttack, 0x6c);

} // namespace uking::action
