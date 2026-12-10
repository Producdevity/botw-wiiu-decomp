// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class GolemThrowPartsToTarget : public ksys::act::ai::Action {
  public:
    bool isFinished() const;
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    BOTW_PAD(0x10, 0x80);
    gptr<const be<f32>> mShootPitchMin_s{};
    gptr<const be<f32>> mShootPitchMax_s{};
    gptr<sead::Vector3f> mTargetPos_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(GolemThrowPartsToTarget, mShootPitchMin_s, 0x90);
        BOTW_CHECK_OFFSET(GolemThrowPartsToTarget, mShootPitchMax_s, 0x94);
        BOTW_CHECK_OFFSET(GolemThrowPartsToTarget, mTargetPos_d, 0x98);
    }
};
BOTW_CHECK_SIZE(GolemThrowPartsToTarget, 0x9c);

} // namespace uking::action
