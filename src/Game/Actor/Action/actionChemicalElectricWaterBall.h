// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class ChemicalElectricWaterBall : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void calc_();
    void loadParams_();

  protected:
    u8 mStatePad[0x48]{};
    gptr<const be<s32>> mDeleteTime_s{};
    gptr<const be<f32>> mTargetScale_s{};
    gptr<const be<bool>> mScaleKeep_s{};
    gptr<void> mChemicalBulletBindActor_a{};
    u8 mPad68[0x6c]{};
    u8 mBulletLink[0x14]{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ChemicalElectricWaterBall, mDeleteTime_s, 0x58);
        BOTW_CHECK_OFFSET(ChemicalElectricWaterBall, mTargetScale_s, 0x5c);
        BOTW_CHECK_OFFSET(ChemicalElectricWaterBall, mScaleKeep_s, 0x60);
        BOTW_CHECK_OFFSET(ChemicalElectricWaterBall, mChemicalBulletBindActor_a, 0x64);
        BOTW_CHECK_OFFSET(ChemicalElectricWaterBall, mBulletLink, 0xd4);
    }
};
BOTW_CHECK_SIZE(ChemicalElectricWaterBall, 0xe8);

} // namespace uking::action
