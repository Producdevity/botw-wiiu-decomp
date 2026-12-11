// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class SwarmEscapeDie : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void calc_();
    void leave_();
    void loadParams_();

  protected:
    gptr<const be<s32>> mTime_s{};
    gptr<const be<f32>> mRiseHeight_s{};
    gptr<const be<f32>> mRiseDist_s{};
    gptr<const be<f32>> mEndDist_s{};
    be<f32> mTimer{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SwarmEscapeDie, mTime_s, 0x20);
        BOTW_CHECK_OFFSET(SwarmEscapeDie, mRiseHeight_s, 0x24);
        BOTW_CHECK_OFFSET(SwarmEscapeDie, mRiseDist_s, 0x28);
        BOTW_CHECK_OFFSET(SwarmEscapeDie, mEndDist_s, 0x2c);
        BOTW_CHECK_OFFSET(SwarmEscapeDie, mTimer, 0x30);
    }
};
BOTW_CHECK_SIZE(SwarmEscapeDie, 0x34);

} // namespace uking::ai
