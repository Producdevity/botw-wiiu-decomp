// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class GolemDieFromRagdoll : public ksys::act::ai::Action {
  public:
    static GolemDieFromRagdoll* construct(GolemDieFromRagdoll* self, const InitArg* arg);

    bool init_(sead::Heap* heap);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<s32>> mTime_s{};
    gptr<const be<f32>> mRagdollMoveLimitDist_s{};
    gptr<const be<f32>> mBlownHeight_s{};
    gptr<const be<f32>> mBlownSpeed_s{};
    gptr<const be<f32>> mPosReduceRatio_s{};
    gptr<const be<f32>> mRotReduceRatio_s{};
    sead::SafeString mPosBaseRagdollRbName_s{};
    sead::SafeString mRagdollControllerKey_s{};
    sead::SafeString mXLinkKey_s{};
    sead::SafeString mImpulseXLinkKey_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(GolemDieFromRagdoll, mTime_s, 0x10);
        BOTW_CHECK_OFFSET(GolemDieFromRagdoll, mRagdollMoveLimitDist_s, 0x14);
        BOTW_CHECK_OFFSET(GolemDieFromRagdoll, mBlownHeight_s, 0x18);
        BOTW_CHECK_OFFSET(GolemDieFromRagdoll, mBlownSpeed_s, 0x1c);
        BOTW_CHECK_OFFSET(GolemDieFromRagdoll, mPosReduceRatio_s, 0x20);
        BOTW_CHECK_OFFSET(GolemDieFromRagdoll, mRotReduceRatio_s, 0x24);
        BOTW_CHECK_OFFSET(GolemDieFromRagdoll, mPosBaseRagdollRbName_s, 0x28);
        BOTW_CHECK_OFFSET(GolemDieFromRagdoll, mRagdollControllerKey_s, 0x30);
        BOTW_CHECK_OFFSET(GolemDieFromRagdoll, mXLinkKey_s, 0x38);
        BOTW_CHECK_OFFSET(GolemDieFromRagdoll, mImpulseXLinkKey_s, 0x40);
    }
};
BOTW_CHECK_SIZE(GolemDieFromRagdoll, 0x48);

} // namespace uking::action
