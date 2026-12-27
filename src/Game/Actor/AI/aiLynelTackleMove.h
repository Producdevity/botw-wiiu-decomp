// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class LynelTackleMove : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void calc_();
    void leave_();
    void loadParams_();

    bool isChangeable() const;

  protected:
    gptr<const be<f32>> mThroughDist_s{};
    gptr<const be<f32>> mCloseEndAngle_s{};
    gptr<const be<f32>> mCloseEndDist_s{};
    gptr<sead::Vector3f> mTargetPos_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(LynelTackleMove, mThroughDist_s, 0x20);
        BOTW_CHECK_OFFSET(LynelTackleMove, mCloseEndAngle_s, 0x24);
        BOTW_CHECK_OFFSET(LynelTackleMove, mCloseEndDist_s, 0x28);
        BOTW_CHECK_OFFSET(LynelTackleMove, mTargetPos_d, 0x2c);
    }
};
BOTW_CHECK_SIZE(LynelTackleMove, 0x30);

} // namespace uking::ai
