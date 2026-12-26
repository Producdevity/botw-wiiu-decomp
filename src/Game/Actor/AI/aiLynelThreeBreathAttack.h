// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class LynelThreeBreathAttack : public ksys::act::ai::Ai {
  public:
    bool isFinished() const;
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void leave_();
    void loadParams_();

  protected:
    gptr<const be<f32>> mNearRange_s{};
    gptr<const be<f32>> mFarRange_s{};
    gptr<const be<bool>> mIsCheckXZ_s{};
    gptr<sead::Vector3f> mTargetPos_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(LynelThreeBreathAttack, mNearRange_s, 0x20);
        BOTW_CHECK_OFFSET(LynelThreeBreathAttack, mFarRange_s, 0x24);
        BOTW_CHECK_OFFSET(LynelThreeBreathAttack, mIsCheckXZ_s, 0x28);
        BOTW_CHECK_OFFSET(LynelThreeBreathAttack, mTargetPos_d, 0x2c);
    }
};
BOTW_CHECK_SIZE(LynelThreeBreathAttack, 0x30);

} // namespace uking::ai
