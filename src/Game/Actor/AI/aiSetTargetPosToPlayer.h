// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class SetTargetPosToPlayer : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    bool init_(sead::Heap* heap);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool isFailed() const;
    bool isFinished() const;

  protected:
    gptr<const be<s32>> mUpdateTargetInterval_s{};
    gptr<const be<s32>> mMaxUpdateNum_s{};
    gptr<const be<f32>> mAddLength_s{};
    gptr<const be<f32>> mHeightOffset_s{};
    gptr<const be<f32>> mRandRange_s{};
    gptr<const be<f32>> mRandRate_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SetTargetPosToPlayer, mUpdateTargetInterval_s, 0x20);
        BOTW_CHECK_OFFSET(SetTargetPosToPlayer, mMaxUpdateNum_s, 0x24);
        BOTW_CHECK_OFFSET(SetTargetPosToPlayer, mAddLength_s, 0x28);
        BOTW_CHECK_OFFSET(SetTargetPosToPlayer, mHeightOffset_s, 0x2c);
        BOTW_CHECK_OFFSET(SetTargetPosToPlayer, mRandRange_s, 0x30);
        BOTW_CHECK_OFFSET(SetTargetPosToPlayer, mRandRate_s, 0x34);
    }
};
BOTW_CHECK_SIZE(SetTargetPosToPlayer, 0x38);

} // namespace uking::ai
