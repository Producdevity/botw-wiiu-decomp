// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class PriestBossAimBeam : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    bool init_(sead::Heap* heap);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<const be<s32>> mAimLockFrame_s{};
    gptr<const be<f32>> mTargetOffset_s{};
    gptr<const be<f32>> mTargetOffsetY_s{};
    gptr<const be<f32>> mFluctuationRange_s{};
    gptr<const be<f32>> mFluctuationTime_s{};
    gptr<const be<f32>> mFluctuationSpan_s{};
    gptr<const be<f32>> mAimMaxLength_s{};
    gptr<const be<bool>> mAimOffToTarget_s{};
    sead::SafeString mNodeName_s{};
    gptr<const sead::Vector3f> mNodeOffset_s{};
    gptr<sead::Vector3f> mAimTargetPos_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(PriestBossAimBeam, mAimLockFrame_s, 0x10);
        BOTW_CHECK_OFFSET(PriestBossAimBeam, mTargetOffset_s, 0x14);
        BOTW_CHECK_OFFSET(PriestBossAimBeam, mTargetOffsetY_s, 0x18);
        BOTW_CHECK_OFFSET(PriestBossAimBeam, mFluctuationRange_s, 0x1c);
        BOTW_CHECK_OFFSET(PriestBossAimBeam, mFluctuationTime_s, 0x20);
        BOTW_CHECK_OFFSET(PriestBossAimBeam, mFluctuationSpan_s, 0x24);
        BOTW_CHECK_OFFSET(PriestBossAimBeam, mAimMaxLength_s, 0x28);
        BOTW_CHECK_OFFSET(PriestBossAimBeam, mAimOffToTarget_s, 0x2c);
        BOTW_CHECK_OFFSET(PriestBossAimBeam, mNodeName_s, 0x30);
        BOTW_CHECK_OFFSET(PriestBossAimBeam, mNodeOffset_s, 0x38);
        BOTW_CHECK_OFFSET(PriestBossAimBeam, mAimTargetPos_d, 0x3c);
    }
};
BOTW_CHECK_SIZE(PriestBossAimBeam, 0x40);

} // namespace uking::action
