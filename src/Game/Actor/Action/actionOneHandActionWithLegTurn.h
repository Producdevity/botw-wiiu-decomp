// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class OneHandActionWithLegTurn : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    bool init_(sead::Heap* heap);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    u8 mStatePad[0xc4]{};
    gptr<const be<f32>> mTraceLRAngleMax_s{};
    gptr<const be<f32>> mTraceLRAngleMin_s{};
    gptr<const be<f32>> mTraceDistFar_s{};
    gptr<const be<f32>> mTraceDistNear_s{};
    sead::SafeString mShoulderBoneName_s{};
    gptr<const sead::Vector3f> mRotOffsetMin_s{};
    gptr<const sead::Vector3f> mRotOffsetMax_s{};
    gptr<const sead::Vector3f> mBaseTargetPos_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(OneHandActionWithLegTurn, mTraceLRAngleMax_s, 0xd4);
        BOTW_CHECK_OFFSET(OneHandActionWithLegTurn, mTraceLRAngleMin_s, 0xd8);
        BOTW_CHECK_OFFSET(OneHandActionWithLegTurn, mTraceDistFar_s, 0xdc);
        BOTW_CHECK_OFFSET(OneHandActionWithLegTurn, mTraceDistNear_s, 0xe0);
        BOTW_CHECK_OFFSET(OneHandActionWithLegTurn, mShoulderBoneName_s, 0xe4);
        BOTW_CHECK_OFFSET(OneHandActionWithLegTurn, mRotOffsetMin_s, 0xec);
        BOTW_CHECK_OFFSET(OneHandActionWithLegTurn, mRotOffsetMax_s, 0xf0);
        BOTW_CHECK_OFFSET(OneHandActionWithLegTurn, mBaseTargetPos_s, 0xf4);
    }
};
BOTW_CHECK_SIZE(OneHandActionWithLegTurn, 0xf8);

} // namespace uking::action
