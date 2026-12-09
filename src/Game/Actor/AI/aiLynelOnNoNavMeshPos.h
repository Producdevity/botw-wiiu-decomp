// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class LynelOnNoNavMeshPos : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void leave_();
    void loadParams_();

  protected:
    gptr<const be<s32>> mJumpTimer_s{};
    gptr<const be<s32>> mWeaponIdx_s{};
    gptr<const be<f32>> mHeavySlopeAngle_s{};
    gptr<const be<f32>> mNoJumpDist_s{};
    gptr<const be<f32>> mHyperJumpDist_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(LynelOnNoNavMeshPos, mJumpTimer_s, 0x20);
        BOTW_CHECK_OFFSET(LynelOnNoNavMeshPos, mWeaponIdx_s, 0x24);
        BOTW_CHECK_OFFSET(LynelOnNoNavMeshPos, mHeavySlopeAngle_s, 0x28);
        BOTW_CHECK_OFFSET(LynelOnNoNavMeshPos, mNoJumpDist_s, 0x2c);
        BOTW_CHECK_OFFSET(LynelOnNoNavMeshPos, mHyperJumpDist_s, 0x30);
    }
};
BOTW_CHECK_SIZE(LynelOnNoNavMeshPos, 0x34);

} // namespace uking::ai
