// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class SiteBossShootNormalArrow : public ksys::act::ai::Action {
  public:
    bool isFinished() const;
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    bool init_(sead::Heap* heap);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<const be<f32>> mInitSpeed_s{};
    gptr<const be<f32>> mTargetOffsetY_s{};
    gptr<const be<bool>> mIsConnectChild_s{};
    gptr<const be<bool>> mIsCheckASEvent_s{};
    gptr<const be<bool>> mIsTurnToTarget_s{};
    sead::SafeString mBaseNode_s{};
    sead::SafeString mASName_s{};
    gptr<const sead::Vector3f> mIgniteOffset_s{};
    gptr<const sead::Vector3f> mIgniteRotate_s{};
    gptr<const sead::Vector3f> mDirMinAngle_s{};
    gptr<const sead::Vector3f> mDirMaxAngle_s{};
    gptr<be<s32>> mIndex_d{};
    gptr<be<s32>> mAtAttr_d{};
    gptr<sead::Vector3f> mTargetPos_d{};
    gptr<ksys::act::BaseProcLink> mIgniteActor_d{};
    gptr<gptr<ksys::act::BaseProcHandle>> mArrowHandle_d{};
    BOTW_PAD(0x58, 0x34);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SiteBossShootNormalArrow, mInitSpeed_s, 0x10);
        BOTW_CHECK_OFFSET(SiteBossShootNormalArrow, mTargetOffsetY_s, 0x14);
        BOTW_CHECK_OFFSET(SiteBossShootNormalArrow, mIsConnectChild_s, 0x18);
        BOTW_CHECK_OFFSET(SiteBossShootNormalArrow, mIsCheckASEvent_s, 0x1c);
        BOTW_CHECK_OFFSET(SiteBossShootNormalArrow, mIsTurnToTarget_s, 0x20);
        BOTW_CHECK_OFFSET(SiteBossShootNormalArrow, mBaseNode_s, 0x24);
        BOTW_CHECK_OFFSET(SiteBossShootNormalArrow, mASName_s, 0x2c);
        BOTW_CHECK_OFFSET(SiteBossShootNormalArrow, mIgniteOffset_s, 0x34);
        BOTW_CHECK_OFFSET(SiteBossShootNormalArrow, mIgniteRotate_s, 0x38);
        BOTW_CHECK_OFFSET(SiteBossShootNormalArrow, mDirMinAngle_s, 0x3c);
        BOTW_CHECK_OFFSET(SiteBossShootNormalArrow, mDirMaxAngle_s, 0x40);
        BOTW_CHECK_OFFSET(SiteBossShootNormalArrow, mIndex_d, 0x44);
        BOTW_CHECK_OFFSET(SiteBossShootNormalArrow, mAtAttr_d, 0x48);
        BOTW_CHECK_OFFSET(SiteBossShootNormalArrow, mTargetPos_d, 0x4c);
        BOTW_CHECK_OFFSET(SiteBossShootNormalArrow, mIgniteActor_d, 0x50);
        BOTW_CHECK_OFFSET(SiteBossShootNormalArrow, mArrowHandle_d, 0x54);
    }
};
BOTW_CHECK_SIZE(SiteBossShootNormalArrow, 0x8c);

} // namespace uking::action
