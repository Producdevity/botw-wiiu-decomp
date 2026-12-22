// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class ReduceDistanceToTargetPos : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    void loadParams_();

    bool isFinished() const;
    bool isFailed() const;

  protected:
    gptr<const be<f32>> mDistanceScale_s{};
    gptr<const be<f32>> mMinReduceDist_s{};
    gptr<const be<f32>> mMaxReduceDist_s{};
    gptr<const be<f32>> mMinDist_s{};
    gptr<sead::Vector3f> mTargetPos_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ReduceDistanceToTargetPos, mDistanceScale_s, 0x20);
        BOTW_CHECK_OFFSET(ReduceDistanceToTargetPos, mMinReduceDist_s, 0x24);
        BOTW_CHECK_OFFSET(ReduceDistanceToTargetPos, mMaxReduceDist_s, 0x28);
        BOTW_CHECK_OFFSET(ReduceDistanceToTargetPos, mMinDist_s, 0x2c);
        BOTW_CHECK_OFFSET(ReduceDistanceToTargetPos, mTargetPos_d, 0x30);
    }
};
BOTW_CHECK_SIZE(ReduceDistanceToTargetPos, 0x34);

} // namespace uking::ai
