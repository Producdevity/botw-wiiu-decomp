// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class GolfBallRoot : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    bool init_(sead::Heap* heap);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<s32>> mIntSmashJudgeFrame_s{};
    gptr<const be<s32>> mIntSmashContinueFrame_s{};
    gptr<const be<f32>> mFloatJudgeSmash_s{};
    gptr<const be<f32>> mFloatJudgeStop_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(GolfBallRoot, mIntSmashJudgeFrame_s, 0x20);
        BOTW_CHECK_OFFSET(GolfBallRoot, mIntSmashContinueFrame_s, 0x24);
        BOTW_CHECK_OFFSET(GolfBallRoot, mFloatJudgeSmash_s, 0x28);
        BOTW_CHECK_OFFSET(GolfBallRoot, mFloatJudgeStop_s, 0x2c);
    }
};
BOTW_CHECK_SIZE(GolfBallRoot, 0x30);

} // namespace uking::ai
