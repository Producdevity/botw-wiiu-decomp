// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class StalPartCatch : public ksys::act::ai::Action {
  public:
    static StalPartCatch* construct(StalPartCatch* self, const InitArg* arg);
    void calc_();
    void calcPartCatch_();
    bool isFinished() const;
    bool isFailed() const;
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void loadParams_();

  protected:
    gptr<const be<s32>> mPartIndex_s{};
    gptr<const be<f32>> mInputWeightTimer_s{};
    gptr<const be<f32>> mBlendWeightTimer_s{};
    sead::SafeString mBaseRagdollRigidBodyName_s{};
    sead::SafeString mSecondRagdollRigidBodyName_s{};
    sead::SafeString mThirdRagdollRigidBodyName_s{};
    sead::SafeString mConstraintNames_s{};
    sead::SafeString mFreeMoveRagdollRigidBodyNames_s{};
    sead::SafeString mASName_s{};
    sead::SafeString mUseRagConName_s{};
    gptr<const sead::Vector3f> mUnitePosOffset_s{};
    gptr<const sead::Vector3f> mUniteRotOffset_s{};
    gptr<const sead::Vector3f> mSecondUnitePosOffset_s{};
    gptr<const sead::Vector3f> mSecondUniteRotOffset_s{};
    gptr<const sead::Vector3f> mThirdUnitePosOffset_s{};
    gptr<const sead::Vector3f> mThirdUniteRotOffset_s{};
    BOTW_PAD(0x6c, 0x34);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(StalPartCatch, mPartIndex_s, 0x10);
        BOTW_CHECK_OFFSET(StalPartCatch, mInputWeightTimer_s, 0x14);
        BOTW_CHECK_OFFSET(StalPartCatch, mBlendWeightTimer_s, 0x18);
        BOTW_CHECK_OFFSET(StalPartCatch, mBaseRagdollRigidBodyName_s, 0x1c);
        BOTW_CHECK_OFFSET(StalPartCatch, mSecondRagdollRigidBodyName_s, 0x24);
        BOTW_CHECK_OFFSET(StalPartCatch, mThirdRagdollRigidBodyName_s, 0x2c);
        BOTW_CHECK_OFFSET(StalPartCatch, mConstraintNames_s, 0x34);
        BOTW_CHECK_OFFSET(StalPartCatch, mFreeMoveRagdollRigidBodyNames_s, 0x3c);
        BOTW_CHECK_OFFSET(StalPartCatch, mASName_s, 0x44);
        BOTW_CHECK_OFFSET(StalPartCatch, mUseRagConName_s, 0x4c);
        BOTW_CHECK_OFFSET(StalPartCatch, mUnitePosOffset_s, 0x54);
        BOTW_CHECK_OFFSET(StalPartCatch, mUniteRotOffset_s, 0x58);
        BOTW_CHECK_OFFSET(StalPartCatch, mSecondUnitePosOffset_s, 0x5c);
        BOTW_CHECK_OFFSET(StalPartCatch, mSecondUniteRotOffset_s, 0x60);
        BOTW_CHECK_OFFSET(StalPartCatch, mThirdUnitePosOffset_s, 0x64);
        BOTW_CHECK_OFFSET(StalPartCatch, mThirdUniteRotOffset_s, 0x68);
    }
};
BOTW_CHECK_SIZE(StalPartCatch, 0xa0);

} // namespace uking::action
