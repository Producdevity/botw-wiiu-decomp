// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class AnimalRushAttack : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void enter_(ksys::act::ai::InlineParamPack* params);
    void loadParams_();

    bool isFailed() const;
    bool isFinished() const;

  protected:
    gptr<const be<s32>> mAttackTime_s{};
    gptr<const be<f32>> mAttackPosOffsetLength_s{};
    gptr<sead::Vector3f> mTargetPos_d{};
    be<f32> mTimer2C{};
    be<f32> mTimerMax30{};
    be<f32> mTimerStep34{};
    u8 mStatePad38[0x10]{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(AnimalRushAttack, mAttackTime_s, 0x20);
        BOTW_CHECK_OFFSET(AnimalRushAttack, mAttackPosOffsetLength_s, 0x24);
        BOTW_CHECK_OFFSET(AnimalRushAttack, mTargetPos_d, 0x28);
        BOTW_CHECK_OFFSET(AnimalRushAttack, mTimer2C, 0x2c);
        BOTW_CHECK_OFFSET(AnimalRushAttack, mTimerMax30, 0x30);
        BOTW_CHECK_OFFSET(AnimalRushAttack, mTimerStep34, 0x34);
    }
};
BOTW_CHECK_SIZE(AnimalRushAttack, 0x48);

} // namespace uking::ai
