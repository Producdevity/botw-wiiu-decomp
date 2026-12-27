// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class GanonFlameBall : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    bool handleMessage_(const ksys::Message* message);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<f32>> mExplosionTime_s{};
    gptr<const be<f32>> mChaseAngleLimit_s{};
    gptr<const be<f32>> mReflectSpeedRate_s{};
    gptr<const be<bool>> mIsForceDelete_s{};
    gptr<const be<bool>> mIsAdjustHeight_s{};
    gptr<const be<bool>> mIsSetParentSystemGroupHandler_s{};
    gptr<const be<bool>> mIsSetBindSpeed_s{};
    gptr<const be<bool>> mIsIgnoreObject_s{};
    sead::SafeString mBindNodeName_s{};
    gptr<const be<s32>> mAttackPower_m{};
    gptr<const be<s32>> mAtMinDamage_m{};
    gptr<const be<f32>> mScaleTime_m{};
    gptr<const be<f32>> mRange_m{};
    gptr<const be<f32>> mAtkRadiusMax_m{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(GanonFlameBall, mExplosionTime_s, 0x20);
        BOTW_CHECK_OFFSET(GanonFlameBall, mChaseAngleLimit_s, 0x24);
        BOTW_CHECK_OFFSET(GanonFlameBall, mReflectSpeedRate_s, 0x28);
        BOTW_CHECK_OFFSET(GanonFlameBall, mIsForceDelete_s, 0x2c);
        BOTW_CHECK_OFFSET(GanonFlameBall, mIsAdjustHeight_s, 0x30);
        BOTW_CHECK_OFFSET(GanonFlameBall, mIsSetParentSystemGroupHandler_s, 0x34);
        BOTW_CHECK_OFFSET(GanonFlameBall, mIsSetBindSpeed_s, 0x38);
        BOTW_CHECK_OFFSET(GanonFlameBall, mIsIgnoreObject_s, 0x3c);
        BOTW_CHECK_OFFSET(GanonFlameBall, mBindNodeName_s, 0x40);
        BOTW_CHECK_OFFSET(GanonFlameBall, mAttackPower_m, 0x48);
        BOTW_CHECK_OFFSET(GanonFlameBall, mAtMinDamage_m, 0x4c);
        BOTW_CHECK_OFFSET(GanonFlameBall, mScaleTime_m, 0x50);
        BOTW_CHECK_OFFSET(GanonFlameBall, mRange_m, 0x54);
        BOTW_CHECK_OFFSET(GanonFlameBall, mAtkRadiusMax_m, 0x58);
    }
};
BOTW_CHECK_SIZE(GanonFlameBall, 0x5c);

} // namespace uking::ai
