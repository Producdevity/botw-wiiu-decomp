// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class AddNoiseToTargetPos : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    void loadParams_();

  protected:
    gptr<const be<f32>> mRandYMin_s{};
    gptr<const be<f32>> mRandYMax_s{};
    gptr<const be<f32>> mRandLeftMax_s{};
    gptr<const be<f32>> mRandRightMax_s{};
    gptr<const be<f32>> mRandDistMin_s{};
    gptr<const be<f32>> mRandDistMax_s{};
    gptr<const be<bool>> mIsUpdateEveryFrame_s{};
    gptr<sead::Vector3f> mTargetPos_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(AddNoiseToTargetPos, mRandYMin_s, 0x20);
        BOTW_CHECK_OFFSET(AddNoiseToTargetPos, mRandYMax_s, 0x24);
        BOTW_CHECK_OFFSET(AddNoiseToTargetPos, mRandLeftMax_s, 0x28);
        BOTW_CHECK_OFFSET(AddNoiseToTargetPos, mRandRightMax_s, 0x2c);
        BOTW_CHECK_OFFSET(AddNoiseToTargetPos, mRandDistMin_s, 0x30);
        BOTW_CHECK_OFFSET(AddNoiseToTargetPos, mRandDistMax_s, 0x34);
        BOTW_CHECK_OFFSET(AddNoiseToTargetPos, mIsUpdateEveryFrame_s, 0x38);
        BOTW_CHECK_OFFSET(AddNoiseToTargetPos, mTargetPos_d, 0x3c);
    }
};
BOTW_CHECK_SIZE(AddNoiseToTargetPos, 0x40);

} // namespace uking::ai
