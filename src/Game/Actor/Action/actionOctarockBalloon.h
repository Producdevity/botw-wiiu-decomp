// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class OctarockBalloon : public ksys::act::ai::Action {
  public:
    static OctarockBalloon* construct(OctarockBalloon* self, const InitArg* arg);
    bool init_(sead::Heap* heap);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    u8 mStatePad[0xac]{};
    gptr<const be<f32>> mTargetScale_s{};
    gptr<const be<f32>> mStartSignTimer_s{};
    sead::SafeString mStartASName_s{};
    sead::SafeString mSignASName_s{};
    gptr<void> mTimerActor{};
    be<f32> mTimerElapsed{};
    be<f32> mTimerUnusedA{};
    be<f32> mTimerUnusedB{};
    be<f32> mBaseScale{};
    sead::Vector3f mBaseHalfExtents{};
    be<u32> mState{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(OctarockBalloon, mTargetScale_s, 0xbc);
        BOTW_CHECK_OFFSET(OctarockBalloon, mStartSignTimer_s, 0xc0);
        BOTW_CHECK_OFFSET(OctarockBalloon, mStartASName_s, 0xc4);
        BOTW_CHECK_OFFSET(OctarockBalloon, mSignASName_s, 0xcc);
        BOTW_CHECK_OFFSET(OctarockBalloon, mTimerActor, 0xd4);
        BOTW_CHECK_OFFSET(OctarockBalloon, mTimerElapsed, 0xd8);
        BOTW_CHECK_OFFSET(OctarockBalloon, mBaseScale, 0xe4);
        BOTW_CHECK_OFFSET(OctarockBalloon, mBaseHalfExtents, 0xe8);
        BOTW_CHECK_OFFSET(OctarockBalloon, mState, 0xf4);
    }
};
BOTW_CHECK_SIZE(OctarockBalloon, 0xf8);

} // namespace uking::action
