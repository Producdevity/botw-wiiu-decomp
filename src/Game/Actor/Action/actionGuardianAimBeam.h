// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class GuardianAimBeam : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    bool init_(sead::Heap* heap);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<const be<f32>> mTargetOffset_s{};
    gptr<const be<f32>> mTargetOffsetY_s{};
    gptr<const be<f32>> mFluctuationRange_s{};
    gptr<const be<f32>> mFluctuationTime_s{};
    gptr<const be<f32>> mFluctuationSpan_s{};
    sead::SafeString mNodeName_s{};
    gptr<const sead::Vector3f> mNodeOffset_s{};
    gptr<sead::Vector3f> mTargetPos_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(GuardianAimBeam, mTargetOffset_s, 0x10);
        BOTW_CHECK_OFFSET(GuardianAimBeam, mTargetOffsetY_s, 0x14);
        BOTW_CHECK_OFFSET(GuardianAimBeam, mFluctuationRange_s, 0x18);
        BOTW_CHECK_OFFSET(GuardianAimBeam, mFluctuationTime_s, 0x1c);
        BOTW_CHECK_OFFSET(GuardianAimBeam, mFluctuationSpan_s, 0x20);
        BOTW_CHECK_OFFSET(GuardianAimBeam, mNodeName_s, 0x24);
        BOTW_CHECK_OFFSET(GuardianAimBeam, mNodeOffset_s, 0x2c);
        BOTW_CHECK_OFFSET(GuardianAimBeam, mTargetPos_d, 0x30);
    }
};
BOTW_CHECK_SIZE(GuardianAimBeam, 0x34);

} // namespace uking::action
