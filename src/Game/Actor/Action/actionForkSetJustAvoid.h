// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class ForkSetJustAvoid : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    bool init_(sead::Heap* heap);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<const be<s32>> mWeaponIdx_s{};
    gptr<const be<s32>> mTargetBone_s{};
    gptr<const be<s32>> mSeqBank_s{};
    gptr<const be<f32>> mJustAvoidAngleL_s{};
    gptr<const be<f32>> mJustAvoidAngleR_s{};
    gptr<const be<f32>> mJustAvoidDistFar_s{};
    gptr<const be<f32>> mJustAvoidDistNear_s{};
    gptr<const be<bool>> mIsAddRangeToFar_s{};
    gptr<const be<bool>> mIsAddRangeToNear_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ForkSetJustAvoid, mWeaponIdx_s, 0x10);
        BOTW_CHECK_OFFSET(ForkSetJustAvoid, mTargetBone_s, 0x14);
        BOTW_CHECK_OFFSET(ForkSetJustAvoid, mSeqBank_s, 0x18);
        BOTW_CHECK_OFFSET(ForkSetJustAvoid, mJustAvoidAngleL_s, 0x1c);
        BOTW_CHECK_OFFSET(ForkSetJustAvoid, mJustAvoidAngleR_s, 0x20);
        BOTW_CHECK_OFFSET(ForkSetJustAvoid, mJustAvoidDistFar_s, 0x24);
        BOTW_CHECK_OFFSET(ForkSetJustAvoid, mJustAvoidDistNear_s, 0x28);
        BOTW_CHECK_OFFSET(ForkSetJustAvoid, mIsAddRangeToFar_s, 0x2c);
        BOTW_CHECK_OFFSET(ForkSetJustAvoid, mIsAddRangeToNear_s, 0x30);
    }
};
BOTW_CHECK_SIZE(ForkSetJustAvoid, 0x34);

} // namespace uking::action
