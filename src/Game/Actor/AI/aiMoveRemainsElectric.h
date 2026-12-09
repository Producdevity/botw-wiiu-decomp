// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class MoveRemainsElectric : public ksys::act::ai::Ai {
  public:
    void loadParams_();

  protected:
    u8 mStatePad[0x30]{};
    gptr<const be<f32>> mReactiveRange_s{};
    gptr<const be<f32>> mDemoCallWaitTime_s{};
    gptr<const sead::Vector3f> mCannonOffset_s{};
    gptr<const sead::Vector3f> mWeakPointOffset_s{};
    gptr<const be<bool>> mIsJoinRemainsBattle_m{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(MoveRemainsElectric, mReactiveRange_s, 0x50);
        BOTW_CHECK_OFFSET(MoveRemainsElectric, mDemoCallWaitTime_s, 0x54);
        BOTW_CHECK_OFFSET(MoveRemainsElectric, mCannonOffset_s, 0x58);
        BOTW_CHECK_OFFSET(MoveRemainsElectric, mWeakPointOffset_s, 0x5c);
        BOTW_CHECK_OFFSET(MoveRemainsElectric, mIsJoinRemainsBattle_m, 0x60);
    }
};
BOTW_CHECK_SIZE(MoveRemainsElectric, 0x64);

} // namespace uking::ai
