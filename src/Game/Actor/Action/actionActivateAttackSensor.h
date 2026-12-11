// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class ActivateAttackSensor : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    bool init_(sead::Heap* heap);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<const be<s32>> mAtDamage_s{};
    gptr<const be<s32>> mAtPower_s{};
    gptr<const be<s32>> mAtPowerReduce_s{};
    gptr<const be<s32>> mAtImpact_s{};
    gptr<const be<s32>> mAtShieldBreakPower_s{};
    gptr<const be<s32>> mAtType_s{};
    gptr<const be<s32>> mAtAttr_s{};
    gptr<const be<s32>> mAtDirType_s{};
    gptr<const be<f32>> mFramesActive_s{};
    gptr<const be<bool>> mIsSuccessFinishCounterEnd_s{};
    gptr<const be<bool>> mIsChangeable_s{};
    gptr<const be<bool>> mUseMapUnitParamForDamage_s{};
    sead::SafeString mAtkSensorName_s{};
    gptr<const be<s32>> mAttackPower_m{};
    be<f32> mTimerCur{};
    be<f32> mTimerMax{};
    be<f32> mTimerElapsed{};
    be<u8> mDeactivated{};
    BOTW_PAD(0x59, 0x03);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ActivateAttackSensor, mAtDamage_s, 0x10);
        BOTW_CHECK_OFFSET(ActivateAttackSensor, mAtPower_s, 0x14);
        BOTW_CHECK_OFFSET(ActivateAttackSensor, mAtPowerReduce_s, 0x18);
        BOTW_CHECK_OFFSET(ActivateAttackSensor, mAtImpact_s, 0x1c);
        BOTW_CHECK_OFFSET(ActivateAttackSensor, mAtShieldBreakPower_s, 0x20);
        BOTW_CHECK_OFFSET(ActivateAttackSensor, mAtType_s, 0x24);
        BOTW_CHECK_OFFSET(ActivateAttackSensor, mAtAttr_s, 0x28);
        BOTW_CHECK_OFFSET(ActivateAttackSensor, mAtDirType_s, 0x2c);
        BOTW_CHECK_OFFSET(ActivateAttackSensor, mFramesActive_s, 0x30);
        BOTW_CHECK_OFFSET(ActivateAttackSensor, mIsSuccessFinishCounterEnd_s, 0x34);
        BOTW_CHECK_OFFSET(ActivateAttackSensor, mIsChangeable_s, 0x38);
        BOTW_CHECK_OFFSET(ActivateAttackSensor, mUseMapUnitParamForDamage_s, 0x3c);
        BOTW_CHECK_OFFSET(ActivateAttackSensor, mAtkSensorName_s, 0x40);
        BOTW_CHECK_OFFSET(ActivateAttackSensor, mAttackPower_m, 0x48);
        BOTW_CHECK_OFFSET(ActivateAttackSensor, mTimerCur, 0x4c);
        BOTW_CHECK_OFFSET(ActivateAttackSensor, mTimerMax, 0x50);
        BOTW_CHECK_OFFSET(ActivateAttackSensor, mTimerElapsed, 0x54);
        BOTW_CHECK_OFFSET(ActivateAttackSensor, mDeactivated, 0x58);
    }
};
BOTW_CHECK_SIZE(ActivateAttackSensor, 0x5c);

} // namespace uking::action
