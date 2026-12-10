// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class IgniteToTarget : public ksys::act::ai::Action {
  public:
    bool isFinished() const;
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    BOTW_PAD(0x10, 0x14);
    gptr<const be<f32>> mIgniteSpeed_s{};
    gptr<const be<f32>> mMaxNoiseDist_s{};
    gptr<const be<f32>> mOffsetHeight_s{};
    sead::SafeString mBaseNode_s{};
    gptr<const sead::Vector3f> mIgniteOffset_s{};
    gptr<const sead::Vector3f> mIgniteRotate_s{};
    gptr<const sead::Vector3f> mIgniteRotSpeed_s{};
    gptr<const sead::Vector3f> mDirMinAngle_s{};
    gptr<const sead::Vector3f> mDirMaxAngle_s{};
    gptr<sead::Vector3f> mTargetPos_d{};
    gptr<gptr<ksys::act::BaseProcHandle>> mIgniteHandle_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(IgniteToTarget, mIgniteSpeed_s, 0x24);
        BOTW_CHECK_OFFSET(IgniteToTarget, mMaxNoiseDist_s, 0x28);
        BOTW_CHECK_OFFSET(IgniteToTarget, mOffsetHeight_s, 0x2c);
        BOTW_CHECK_OFFSET(IgniteToTarget, mBaseNode_s, 0x30);
        BOTW_CHECK_OFFSET(IgniteToTarget, mIgniteOffset_s, 0x38);
        BOTW_CHECK_OFFSET(IgniteToTarget, mIgniteRotate_s, 0x3c);
        BOTW_CHECK_OFFSET(IgniteToTarget, mIgniteRotSpeed_s, 0x40);
        BOTW_CHECK_OFFSET(IgniteToTarget, mDirMinAngle_s, 0x44);
        BOTW_CHECK_OFFSET(IgniteToTarget, mDirMaxAngle_s, 0x48);
        BOTW_CHECK_OFFSET(IgniteToTarget, mTargetPos_d, 0x4c);
        BOTW_CHECK_OFFSET(IgniteToTarget, mIgniteHandle_d, 0x50);
    }
};
BOTW_CHECK_SIZE(IgniteToTarget, 0x54);

} // namespace uking::action
