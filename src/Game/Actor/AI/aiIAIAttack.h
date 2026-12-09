// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class IAIAttack : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    bool init_(sead::Heap* heap);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

    bool isChangeable() const;

  protected:
    gptr<const be<s32>> mWeaponIdx_s{};
    gptr<const be<f32>> mOffsetLR_s{};
    gptr<const be<f32>> mCloseDistLR_s{};
    gptr<const be<f32>> mClsoeDistFB_s{};
    gptr<const be<f32>> mTiredAngle_s{};
    gptr<sead::Vector3f> mTargetPos_d{};
    gptr<const be<bool>> mIsAbleSkipNear_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(IAIAttack, mWeaponIdx_s, 0x20);
        BOTW_CHECK_OFFSET(IAIAttack, mOffsetLR_s, 0x24);
        BOTW_CHECK_OFFSET(IAIAttack, mCloseDistLR_s, 0x28);
        BOTW_CHECK_OFFSET(IAIAttack, mClsoeDistFB_s, 0x2c);
        BOTW_CHECK_OFFSET(IAIAttack, mTiredAngle_s, 0x30);
        BOTW_CHECK_OFFSET(IAIAttack, mTargetPos_d, 0x34);
        BOTW_CHECK_OFFSET(IAIAttack, mIsAbleSkipNear_s, 0x38);
    }
};
BOTW_CHECK_SIZE(IAIAttack, 0x3c);

} // namespace uking::ai
