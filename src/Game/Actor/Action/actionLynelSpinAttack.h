// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class LynelSpinAttack : public ksys::act::ai::Action {
  public:
    static LynelSpinAttack* construct(LynelSpinAttack* self, const InitArg* arg);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    bool init_(sead::Heap* heap);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    u8 mStatePad[0x2c]{};
    gptr<const be<s32>> mMinLoopTime_s{};
    gptr<const be<f32>> mLoopEndAngle_s{};
    sead::SafeString mStartASName_s{};
    sead::SafeString mLoopASName_s{};
    sead::SafeString mEndASName_s{};
    gptr<sead::Vector3f> mTargetPos_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(LynelSpinAttack, mMinLoopTime_s, 0x3c);
        BOTW_CHECK_OFFSET(LynelSpinAttack, mLoopEndAngle_s, 0x40);
        BOTW_CHECK_OFFSET(LynelSpinAttack, mStartASName_s, 0x44);
        BOTW_CHECK_OFFSET(LynelSpinAttack, mLoopASName_s, 0x4c);
        BOTW_CHECK_OFFSET(LynelSpinAttack, mEndASName_s, 0x54);
        BOTW_CHECK_OFFSET(LynelSpinAttack, mTargetPos_d, 0x5c);
    }
};
BOTW_CHECK_SIZE(LynelSpinAttack, 0x60);

} // namespace uking::action
