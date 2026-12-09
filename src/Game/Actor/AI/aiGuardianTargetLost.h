// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class GuardianTargetLost : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    void loadParams_();

  protected:
    u8 mStatePad[0x2c]{};
    gptr<const be<s32>> mLostCountMax_s{};
    gptr<const be<f32>> mMoveRange_s{};
    gptr<const be<f32>> mBackOffset_s{};
    gptr<const be<f32>> mAirThreshold_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(GuardianTargetLost, mLostCountMax_s, 0x4c);
        BOTW_CHECK_OFFSET(GuardianTargetLost, mMoveRange_s, 0x50);
        BOTW_CHECK_OFFSET(GuardianTargetLost, mBackOffset_s, 0x54);
        BOTW_CHECK_OFFSET(GuardianTargetLost, mAirThreshold_s, 0x58);
    }
};
BOTW_CHECK_SIZE(GuardianTargetLost, 0x5c);

} // namespace uking::ai
