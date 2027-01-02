// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class PlayerLadder : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    bool tryJump();
    bool tryAdvance();
    bool hasClimbableSurface() const;
    void calc_();
    void loadParams_();

  protected:
    u8 mFlag20{};
    u8 mFlag21{};
    u8 mPad22[2]{};
    be<u32> mVal24{};
    be<f32> mClimbTimer{};
    be<f32> mClimbTimerMax{};
    be<f32> mVal30{};
    gptr<const be<f32>> mLadderToClimbTime_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(PlayerLadder, mFlag20, 0x20);
        BOTW_CHECK_OFFSET(PlayerLadder, mFlag21, 0x21);
        BOTW_CHECK_OFFSET(PlayerLadder, mVal24, 0x24);
        BOTW_CHECK_OFFSET(PlayerLadder, mClimbTimer, 0x28);
        BOTW_CHECK_OFFSET(PlayerLadder, mClimbTimerMax, 0x2c);
        BOTW_CHECK_OFFSET(PlayerLadder, mVal30, 0x30);
        BOTW_CHECK_OFFSET(PlayerLadder, mLadderToClimbTime_s, 0x34);
    }
};
BOTW_CHECK_SIZE(PlayerLadder, 0x38);

} // namespace uking::ai
