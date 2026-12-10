// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class LastBossChemicalPillarAttack : public ksys::act::ai::Action {
  public:
    bool isChangeable() const;
    bool init_(sead::Heap* heap);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<const be<s32>> mPillarNum_s{};
    gptr<const be<f32>> mAttackEndWait_s{};
    gptr<const be<f32>> mCreateInterval_s{};
    gptr<const be<f32>> mPillarYOffset_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(LastBossChemicalPillarAttack, mPillarNum_s, 0x10);
        BOTW_CHECK_OFFSET(LastBossChemicalPillarAttack, mAttackEndWait_s, 0x14);
        BOTW_CHECK_OFFSET(LastBossChemicalPillarAttack, mCreateInterval_s, 0x18);
        BOTW_CHECK_OFFSET(LastBossChemicalPillarAttack, mPillarYOffset_s, 0x1c);
    }
};
BOTW_CHECK_SIZE(LastBossChemicalPillarAttack, 0x20);

} // namespace uking::action
