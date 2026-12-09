// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class NavMeshTurnAwayFromHitPos : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void leave_();
    void loadParams_();

  protected:
    gptr<const be<s32>> mNumLOSCheckMax_s{};
    gptr<const be<f32>> mLOSCheckLength_s{};
    gptr<const be<bool>> mMoveToSafePosAfterTurn_s{};
    gptr<sead::Vector3f> mHitPos_d{};
    gptr<sead::Vector3f> mTargetPos_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(NavMeshTurnAwayFromHitPos, mNumLOSCheckMax_s, 0x20);
        BOTW_CHECK_OFFSET(NavMeshTurnAwayFromHitPos, mLOSCheckLength_s, 0x24);
        BOTW_CHECK_OFFSET(NavMeshTurnAwayFromHitPos, mMoveToSafePosAfterTurn_s, 0x28);
        BOTW_CHECK_OFFSET(NavMeshTurnAwayFromHitPos, mHitPos_d, 0x2c);
        BOTW_CHECK_OFFSET(NavMeshTurnAwayFromHitPos, mTargetPos_d, 0x30);
    }
};
BOTW_CHECK_SIZE(NavMeshTurnAwayFromHitPos, 0x34);

} // namespace uking::ai
