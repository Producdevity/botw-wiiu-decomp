// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class SiteBossThrowParts : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<const be<f32>> mIgniteSpeed_s{};
    gptr<const be<f32>> mMaxNoiseDist_s{};
    gptr<const be<f32>> mOffsetHeight_s{};
    gptr<const be<f32>> mPredictionFrame_s{};
    gptr<const be<bool>> mIsCalcNextPos_s{};
    gptr<const be<bool>> mIsCheckPlayerAround_s{};
    sead::SafeString mBaseNode_s{};
    sead::SafeString mPartsName_s{};
    sead::SafeString mASName_s{};
    gptr<const sead::Vector3f> mIgniteOffset_s{};
    gptr<const sead::Vector3f> mIgniteRotate_s{};
    gptr<const sead::Vector3f> mIgniteRotSpeed_s{};
    gptr<const sead::Vector3f> mDirMinAngle_s{};
    gptr<const sead::Vector3f> mDirMaxAngle_s{};
    gptr<sead::Vector3f> mTargetPos_d{};
    gptr<gptr<ksys::act::BaseProcHandle>> mIgniteBaseProcHandle_d{};
    sead::Vector3f mStartTargetPos{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SiteBossThrowParts, mIgniteSpeed_s, 0x10);
        BOTW_CHECK_OFFSET(SiteBossThrowParts, mMaxNoiseDist_s, 0x14);
        BOTW_CHECK_OFFSET(SiteBossThrowParts, mOffsetHeight_s, 0x18);
        BOTW_CHECK_OFFSET(SiteBossThrowParts, mPredictionFrame_s, 0x1c);
        BOTW_CHECK_OFFSET(SiteBossThrowParts, mIsCalcNextPos_s, 0x20);
        BOTW_CHECK_OFFSET(SiteBossThrowParts, mIsCheckPlayerAround_s, 0x24);
        BOTW_CHECK_OFFSET(SiteBossThrowParts, mBaseNode_s, 0x28);
        BOTW_CHECK_OFFSET(SiteBossThrowParts, mPartsName_s, 0x30);
        BOTW_CHECK_OFFSET(SiteBossThrowParts, mASName_s, 0x38);
        BOTW_CHECK_OFFSET(SiteBossThrowParts, mIgniteOffset_s, 0x40);
        BOTW_CHECK_OFFSET(SiteBossThrowParts, mIgniteRotate_s, 0x44);
        BOTW_CHECK_OFFSET(SiteBossThrowParts, mIgniteRotSpeed_s, 0x48);
        BOTW_CHECK_OFFSET(SiteBossThrowParts, mDirMinAngle_s, 0x4c);
        BOTW_CHECK_OFFSET(SiteBossThrowParts, mDirMaxAngle_s, 0x50);
        BOTW_CHECK_OFFSET(SiteBossThrowParts, mTargetPos_d, 0x54);
        BOTW_CHECK_OFFSET(SiteBossThrowParts, mIgniteBaseProcHandle_d, 0x58);
        BOTW_CHECK_OFFSET(SiteBossThrowParts, mStartTargetPos, 0x5c);
    }
};
BOTW_CHECK_SIZE(SiteBossThrowParts, 0x68);

} // namespace uking::action
