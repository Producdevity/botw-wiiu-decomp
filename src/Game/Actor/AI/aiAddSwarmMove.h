// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class AddSwarmMove : public ksys::act::ai::Ai {
  public:
    static AddSwarmMove* construct(AddSwarmMove* self, const InitArg* arg);

    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    void loadParams_();

    bool isFinished() const;

  protected:
    gptr<const be<s32>> mIgnoreSensorTime_s{};
    gptr<const be<f32>> mSubSpeed_s{};
    gptr<const be<f32>> mSubAccRateMin_s{};
    gptr<const be<f32>> mSubAccRateMax_s{};
    gptr<const be<bool>> mIsEndBySensor_s{};
    sead::SafeString mAnimName_s{};
    gptr<sead::Vector3f> mTargetPos_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(AddSwarmMove, mIgnoreSensorTime_s, 0x20);
        BOTW_CHECK_OFFSET(AddSwarmMove, mSubSpeed_s, 0x24);
        BOTW_CHECK_OFFSET(AddSwarmMove, mSubAccRateMin_s, 0x28);
        BOTW_CHECK_OFFSET(AddSwarmMove, mSubAccRateMax_s, 0x2c);
        BOTW_CHECK_OFFSET(AddSwarmMove, mIsEndBySensor_s, 0x30);
        BOTW_CHECK_OFFSET(AddSwarmMove, mAnimName_s, 0x34);
        BOTW_CHECK_OFFSET(AddSwarmMove, mTargetPos_d, 0x3c);
    }
};
BOTW_CHECK_SIZE(AddSwarmMove, 0x40);

} // namespace uking::ai
