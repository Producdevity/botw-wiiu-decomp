// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class AnmDrivenHoverTurn : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    bool init_(sead::Heap* heap);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    BOTW_PAD(0x10, 0x1c);
    gptr<const be<f32>> mRotSpeed_s{};
    gptr<const be<f32>> mBaseRotRatio_s{};
    gptr<const be<f32>> mRotAccRatio_s{};
    gptr<const be<f32>> mFinRotate_s{};
    gptr<sead::Vector3f> mTargetPos_d{};
    BOTW_PAD(0x40, 0x24);
    be<f32> mRotSpeedCur{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(AnmDrivenHoverTurn, mRotSpeed_s, 0x2c);
        BOTW_CHECK_OFFSET(AnmDrivenHoverTurn, mBaseRotRatio_s, 0x30);
        BOTW_CHECK_OFFSET(AnmDrivenHoverTurn, mRotAccRatio_s, 0x34);
        BOTW_CHECK_OFFSET(AnmDrivenHoverTurn, mFinRotate_s, 0x38);
        BOTW_CHECK_OFFSET(AnmDrivenHoverTurn, mTargetPos_d, 0x3c);
        BOTW_CHECK_OFFSET(AnmDrivenHoverTurn, mRotSpeedCur, 0x64);
    }
};
BOTW_CHECK_SIZE(AnmDrivenHoverTurn, 0x68);

} // namespace uking::action
