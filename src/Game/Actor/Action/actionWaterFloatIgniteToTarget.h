// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class WaterFloatIgniteToTarget : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    BOTW_PAD(0x10, 0x38);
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
        BOTW_CHECK_OFFSET(WaterFloatIgniteToTarget, mIgniteSpeed_s, 0x48);
        BOTW_CHECK_OFFSET(WaterFloatIgniteToTarget, mMaxNoiseDist_s, 0x4c);
        BOTW_CHECK_OFFSET(WaterFloatIgniteToTarget, mOffsetHeight_s, 0x50);
        BOTW_CHECK_OFFSET(WaterFloatIgniteToTarget, mBaseNode_s, 0x54);
        BOTW_CHECK_OFFSET(WaterFloatIgniteToTarget, mIgniteOffset_s, 0x5c);
        BOTW_CHECK_OFFSET(WaterFloatIgniteToTarget, mIgniteRotate_s, 0x60);
        BOTW_CHECK_OFFSET(WaterFloatIgniteToTarget, mIgniteRotSpeed_s, 0x64);
        BOTW_CHECK_OFFSET(WaterFloatIgniteToTarget, mDirMinAngle_s, 0x68);
        BOTW_CHECK_OFFSET(WaterFloatIgniteToTarget, mDirMaxAngle_s, 0x6c);
        BOTW_CHECK_OFFSET(WaterFloatIgniteToTarget, mTargetPos_d, 0x70);
        BOTW_CHECK_OFFSET(WaterFloatIgniteToTarget, mIgniteHandle_d, 0x74);
    }
};
BOTW_CHECK_SIZE(WaterFloatIgniteToTarget, 0x78);

} // namespace uking::action
