// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class BigCannon : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    bool init_(sead::Heap* heap);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<f32>> mRotRadAccel_s{};
    gptr<const be<f32>> mRotBrake_s{};
    gptr<const be<f32>> mShotCannonBallScale_s{};
    gptr<const be<bool>> mIsDrawDebug_s{};
    gptr<const be<bool>> mIsUseShotNodeAngle_s{};
    sead::SafeString mActName_s{};
    sead::SafeString mShotNodeName_s{};
    gptr<const sead::Vector3f> mOffset_s{};
    gptr<const be<f32>> mTiltAngle_m{};
    gptr<const be<f32>> mTiltAngularSpeed_m{};
    gptr<const be<f32>> mAngle_m{};
    gptr<const be<f32>> mSpeed_m{};
    sead::SafeString mActorName_m{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(BigCannon, mRotRadAccel_s, 0x20);
        BOTW_CHECK_OFFSET(BigCannon, mRotBrake_s, 0x24);
        BOTW_CHECK_OFFSET(BigCannon, mShotCannonBallScale_s, 0x28);
        BOTW_CHECK_OFFSET(BigCannon, mIsDrawDebug_s, 0x2c);
        BOTW_CHECK_OFFSET(BigCannon, mIsUseShotNodeAngle_s, 0x30);
        BOTW_CHECK_OFFSET(BigCannon, mActName_s, 0x34);
        BOTW_CHECK_OFFSET(BigCannon, mShotNodeName_s, 0x3c);
        BOTW_CHECK_OFFSET(BigCannon, mOffset_s, 0x44);
        BOTW_CHECK_OFFSET(BigCannon, mTiltAngle_m, 0x48);
        BOTW_CHECK_OFFSET(BigCannon, mTiltAngularSpeed_m, 0x4c);
        BOTW_CHECK_OFFSET(BigCannon, mAngle_m, 0x50);
        BOTW_CHECK_OFFSET(BigCannon, mSpeed_m, 0x54);
        BOTW_CHECK_OFFSET(BigCannon, mActorName_m, 0x58);
    }
};
BOTW_CHECK_SIZE(BigCannon, 0x60);

} // namespace uking::ai
