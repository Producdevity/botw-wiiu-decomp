// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class PriestIronBallAttack : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    void loadParams_();

  protected:
    gptr<const be<f32>> mSpeed_s{};
    gptr<const be<f32>> mShootPitchMin_s{};
    gptr<const be<f32>> mShootPitchMax_s{};
    gptr<const be<f32>> mNoise_s{};
    gptr<sead::Vector3f> mTargetPos_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(PriestIronBallAttack, mSpeed_s, 0x20);
        BOTW_CHECK_OFFSET(PriestIronBallAttack, mShootPitchMin_s, 0x24);
        BOTW_CHECK_OFFSET(PriestIronBallAttack, mShootPitchMax_s, 0x28);
        BOTW_CHECK_OFFSET(PriestIronBallAttack, mNoise_s, 0x2c);
        BOTW_CHECK_OFFSET(PriestIronBallAttack, mTargetPos_d, 0x30);
    }
};
BOTW_CHECK_SIZE(PriestIronBallAttack, 0x34);

} // namespace uking::ai
