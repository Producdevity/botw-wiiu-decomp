// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"
#include "math/seadVector.h"

namespace uking::behavior {

class InterestNeckControl : public ksys::act::ai::Behavior {
  public:
    static InterestNeckControl* construct(InterestNeckControl* self, const InitArg* arg);
    bool init_();
    void enter();
    void leave();

  protected:
    gptr<const u8> mIgnorePlayerByTimePass;
    be<f32> mTimer18;
    be<f32> mTimer1c;
    be<f32> mTimer20;
    be<u32> mState24;
    sead::Vector3f mVec28;
    sead::Vector3f mVec34;

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(InterestNeckControl, mIgnorePlayerByTimePass, 0x14);
        BOTW_CHECK_OFFSET(InterestNeckControl, mTimer18, 0x18);
        BOTW_CHECK_OFFSET(InterestNeckControl, mTimer1c, 0x1c);
        BOTW_CHECK_OFFSET(InterestNeckControl, mTimer20, 0x20);
        BOTW_CHECK_OFFSET(InterestNeckControl, mState24, 0x24);
        BOTW_CHECK_OFFSET(InterestNeckControl, mVec28, 0x28);
        BOTW_CHECK_OFFSET(InterestNeckControl, mVec34, 0x34);
    }
};
BOTW_CHECK_SIZE(InterestNeckControl, 0x40);

} // namespace uking::behavior
