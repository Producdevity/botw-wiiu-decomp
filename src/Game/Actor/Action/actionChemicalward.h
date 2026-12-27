// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class Chemicalward : public ksys::act::ai::Action {
  public:
    void calc_();
    void leave_();
    bool init_(sead::Heap* heap);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool isChangeable() const;
    void loadParams_();

  protected:
    u8 mStatePad[0x8]{};
    gptr<const be<s32>> mWeaponIdx_s{};
    gptr<const be<s32>> mNodeAxisIdx_s{};
    gptr<const be<s32>> mStableTime_s{};
    gptr<const be<s32>> mKeepTime_s{};
    gptr<const be<s32>> mTiredTime_s{};
    gptr<const be<f32>> mTiredRadius_s{};
    gptr<const be<f32>> mTiredAngle_s{};
    gptr<const be<f32>> mVoltage_s{};
    sead::SafeString mNodeName_s{};
    gptr<sead::Vector3f> mTargetPos_d{};
    gptr<ksys::act::BaseProcLink> mTargetActor_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(Chemicalward, mWeaponIdx_s, 0x18);
        BOTW_CHECK_OFFSET(Chemicalward, mNodeAxisIdx_s, 0x1c);
        BOTW_CHECK_OFFSET(Chemicalward, mStableTime_s, 0x20);
        BOTW_CHECK_OFFSET(Chemicalward, mKeepTime_s, 0x24);
        BOTW_CHECK_OFFSET(Chemicalward, mTiredTime_s, 0x28);
        BOTW_CHECK_OFFSET(Chemicalward, mTiredRadius_s, 0x2c);
        BOTW_CHECK_OFFSET(Chemicalward, mTiredAngle_s, 0x30);
        BOTW_CHECK_OFFSET(Chemicalward, mVoltage_s, 0x34);
        BOTW_CHECK_OFFSET(Chemicalward, mNodeName_s, 0x38);
        BOTW_CHECK_OFFSET(Chemicalward, mTargetPos_d, 0x40);
        BOTW_CHECK_OFFSET(Chemicalward, mTargetActor_d, 0x44);
    }
};
BOTW_CHECK_SIZE(Chemicalward, 0x48);

} // namespace uking::action
