// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class ForkAITreeVariableMove : public ksys::act::ai::Action {
  public:
    static ForkAITreeVariableMove* construct(ForkAITreeVariableMove* self, const InitArg* arg);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void calc_();
    void leave_();
    void loadParams_();

  protected:
    gptr<const be<f32>> mArrivedRadius_s{};
    gptr<const be<f32>> mTargetSpeed_s{};
    gptr<const be<f32>> mRotSlerpRate_s{};
    gptr<const be<f32>> mKeepDistFromGround_s{};
    gptr<const be<bool>> mIsChangeable_s{};
    gptr<const be<bool>> mIsSuccessEndOnArrive_s{};
    gptr<const be<bool>> mIsKeepDistFromGround_s{};
    gptr<be<f32>> mTargetSpeed_a{};
    gptr<be<f32>> mKeepDistFromGround_a{};
    gptr<be<bool>> mIsArrivedAtDestination_a{};
    gptr<be<bool>> mIsActive_a{};
    gptr<sead::Vector3f> mDestinationPos_a{};
    gptr<sead::Vector3f> mFacePos_a{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ForkAITreeVariableMove, mArrivedRadius_s, 0x10);
        BOTW_CHECK_OFFSET(ForkAITreeVariableMove, mTargetSpeed_s, 0x14);
        BOTW_CHECK_OFFSET(ForkAITreeVariableMove, mRotSlerpRate_s, 0x18);
        BOTW_CHECK_OFFSET(ForkAITreeVariableMove, mKeepDistFromGround_s, 0x1c);
        BOTW_CHECK_OFFSET(ForkAITreeVariableMove, mIsChangeable_s, 0x20);
        BOTW_CHECK_OFFSET(ForkAITreeVariableMove, mIsSuccessEndOnArrive_s, 0x24);
        BOTW_CHECK_OFFSET(ForkAITreeVariableMove, mIsKeepDistFromGround_s, 0x28);
        BOTW_CHECK_OFFSET(ForkAITreeVariableMove, mTargetSpeed_a, 0x2c);
        BOTW_CHECK_OFFSET(ForkAITreeVariableMove, mKeepDistFromGround_a, 0x30);
        BOTW_CHECK_OFFSET(ForkAITreeVariableMove, mIsArrivedAtDestination_a, 0x34);
        BOTW_CHECK_OFFSET(ForkAITreeVariableMove, mIsActive_a, 0x38);
        BOTW_CHECK_OFFSET(ForkAITreeVariableMove, mDestinationPos_a, 0x3c);
        BOTW_CHECK_OFFSET(ForkAITreeVariableMove, mFacePos_a, 0x40);
    }
};
BOTW_CHECK_SIZE(ForkAITreeVariableMove, 0x44);

} // namespace uking::action
