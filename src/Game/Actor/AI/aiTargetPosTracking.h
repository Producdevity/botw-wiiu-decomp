// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class TargetPosTracking : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    bool init_(sead::Heap* heap);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool isFinished() const;

    bool isFailed() const;

  protected:
    gptr<const be<f32>> mTrackSpeed_s{};
    gptr<const be<bool>> mIsStoppedByJustAvoid_s{};
    gptr<sead::Vector3f> mTargetPos_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(TargetPosTracking, mTrackSpeed_s, 0x20);
        BOTW_CHECK_OFFSET(TargetPosTracking, mIsStoppedByJustAvoid_s, 0x24);
        BOTW_CHECK_OFFSET(TargetPosTracking, mTargetPos_d, 0x28);
    }
};
BOTW_CHECK_SIZE(TargetPosTracking, 0x2c);

} // namespace uking::ai
