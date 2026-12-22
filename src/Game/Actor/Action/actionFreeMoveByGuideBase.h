// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class FreeMoveByGuideBase : public ksys::act::ai::Action {
  public:
    static FreeMoveByGuideBase* construct(FreeMoveByGuideBase* self, const InitArg* arg);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void leave_();
    void loadParams_();

  protected:
    gptr<const be<f32>> mRotateAngleMax_s{};
    gptr<const be<f32>> mMaxAngleAcc_s{};
    gptr<const be<f32>> mAngleAccRatio_s{};
    gptr<const be<bool>> mKeepPlacementRotation_s{};
    gptr<const be<bool>> mIsTraceRailPointRotation_s{};
    sead::SafeString mKeepRotationBaseBoneName_s{};
    sead::SafeString mASKeyName_s{};
    gptr<sead::Vector3f> mTargetPos_d{};
    gptr<sead::Vector3f> mTargetFrontDir_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(FreeMoveByGuideBase, mRotateAngleMax_s, 0x10);
        BOTW_CHECK_OFFSET(FreeMoveByGuideBase, mMaxAngleAcc_s, 0x14);
        BOTW_CHECK_OFFSET(FreeMoveByGuideBase, mAngleAccRatio_s, 0x18);
        BOTW_CHECK_OFFSET(FreeMoveByGuideBase, mKeepPlacementRotation_s, 0x1c);
        BOTW_CHECK_OFFSET(FreeMoveByGuideBase, mIsTraceRailPointRotation_s, 0x20);
        BOTW_CHECK_OFFSET(FreeMoveByGuideBase, mKeepRotationBaseBoneName_s, 0x24);
        BOTW_CHECK_OFFSET(FreeMoveByGuideBase, mASKeyName_s, 0x2c);
        BOTW_CHECK_OFFSET(FreeMoveByGuideBase, mTargetPos_d, 0x34);
        BOTW_CHECK_OFFSET(FreeMoveByGuideBase, mTargetFrontDir_d, 0x38);
    }
};
BOTW_CHECK_SIZE(FreeMoveByGuideBase, 0x3c);

} // namespace uking::action
