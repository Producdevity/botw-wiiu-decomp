// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include <limits>

#include "KingSystem/ActorSystem/actAiBehavior.h"
#include "math/seadVector.h"

namespace uking::behavior {

class InterestNeckControl : public ksys::act::ai::Behavior {
  public:
    static InterestNeckControl* construct(InterestNeckControl* self, const InitArg* arg);
    bool init_();
    void enter();
    void calc();
    void leave();

  protected:
    /// Counts down from the initial value.
    struct Timer {
        be<f32> mValue;
        be<f32> mInitialValue;
        be<f32> mRate;

        void start(f32 value) {
            mRate = -1.0f;
            mInitialValue = value;
            mValue = value;
        }
        bool isRunning() const { return mValue > std::numeric_limits<f32>::epsilon(); }
        void update() { botw::abi::call<void>(0x037924b4u, this); }
    };
    BOTW_CHECK_SIZE(Timer, 0x0c);

    gptr<const be<bool>> mIgnorePlayerByTimePass;
    be<f32> mInterestTime;
    be<f32> mIgnoreTime;
    be<f32> mSearchAngle;
    be<s32> mFrameCount;
    Timer mInterestTimer;
    Timer mIgnoreTimer;

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(InterestNeckControl, mIgnorePlayerByTimePass, 0x14);
        BOTW_CHECK_OFFSET(InterestNeckControl, mInterestTime, 0x18);
        BOTW_CHECK_OFFSET(InterestNeckControl, mIgnoreTime, 0x1c);
        BOTW_CHECK_OFFSET(InterestNeckControl, mSearchAngle, 0x20);
        BOTW_CHECK_OFFSET(InterestNeckControl, mFrameCount, 0x24);
        BOTW_CHECK_OFFSET(InterestNeckControl, mInterestTimer, 0x28);
        BOTW_CHECK_OFFSET(InterestNeckControl, mIgnoreTimer, 0x34);
    }
};
BOTW_CHECK_SIZE(InterestNeckControl, 0x40);

} // namespace uking::behavior
