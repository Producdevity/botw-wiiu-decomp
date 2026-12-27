// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class DragonChemicalBall : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void loadParams_();

  protected:
    gptr<const be<s32>> mLife_s{};
    gptr<const be<f32>> mHitScale_s{};
    gptr<const be<f32>> mGravity_s{};
    gptr<const be<f32>> mHomingPower_s{};
    gptr<const be<f32>> mHomingDistance_s{};
    gptr<const be<f32>> mHomingTime_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(DragonChemicalBall, mLife_s, 0x10);
        BOTW_CHECK_OFFSET(DragonChemicalBall, mHitScale_s, 0x14);
        BOTW_CHECK_OFFSET(DragonChemicalBall, mGravity_s, 0x18);
        BOTW_CHECK_OFFSET(DragonChemicalBall, mHomingPower_s, 0x1c);
        BOTW_CHECK_OFFSET(DragonChemicalBall, mHomingDistance_s, 0x20);
        BOTW_CHECK_OFFSET(DragonChemicalBall, mHomingTime_s, 0x24);
    }
};
BOTW_CHECK_SIZE(DragonChemicalBall, 0x28);

} // namespace uking::action
