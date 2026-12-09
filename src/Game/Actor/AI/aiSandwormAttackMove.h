// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class SandwormAttackMove : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void loadParams_();

  protected:
    gptr<const be<f32>> mSecessionDist_s{};
    gptr<const be<f32>> mAttackAngle_s{};
    gptr<const be<f32>> mDamageAngle_s{};
    gptr<const be<f32>> mLostDist_s{};
    sead::SafeString mDamageBaseNode_s{};
    gptr<sead::Vector3f> mTargetPos_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SandwormAttackMove, mSecessionDist_s, 0x20);
        BOTW_CHECK_OFFSET(SandwormAttackMove, mAttackAngle_s, 0x24);
        BOTW_CHECK_OFFSET(SandwormAttackMove, mDamageAngle_s, 0x28);
        BOTW_CHECK_OFFSET(SandwormAttackMove, mLostDist_s, 0x2c);
        BOTW_CHECK_OFFSET(SandwormAttackMove, mDamageBaseNode_s, 0x30);
        BOTW_CHECK_OFFSET(SandwormAttackMove, mTargetPos_d, 0x38);
    }
};
BOTW_CHECK_SIZE(SandwormAttackMove, 0x3c);

} // namespace uking::ai
