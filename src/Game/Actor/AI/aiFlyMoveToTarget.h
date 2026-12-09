// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class FlyMoveToTarget : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    bool init_(sead::Heap* heap);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<s32>> mMoveFailCount_s{};
    gptr<const be<f32>> mFarDist_s{};
    gptr<const be<f32>> mOutDist_s{};
    gptr<const be<f32>> mOffsetHeight_s{};
    gptr<sead::Vector3f> mTargetPos_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(FlyMoveToTarget, mMoveFailCount_s, 0x20);
        BOTW_CHECK_OFFSET(FlyMoveToTarget, mFarDist_s, 0x24);
        BOTW_CHECK_OFFSET(FlyMoveToTarget, mOutDist_s, 0x28);
        BOTW_CHECK_OFFSET(FlyMoveToTarget, mOffsetHeight_s, 0x2c);
        BOTW_CHECK_OFFSET(FlyMoveToTarget, mTargetPos_d, 0x30);
    }
};
BOTW_CHECK_SIZE(FlyMoveToTarget, 0x34);

} // namespace uking::ai
