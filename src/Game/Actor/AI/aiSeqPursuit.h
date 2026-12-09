// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSeqTwoAction.h"

namespace uking::ai {

class SeqPursuit : public SeqTwoAction {
  public:
    void loadParams_();

    bool init_(sead::Heap* heap);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<s32>> mPursuitPer_s{};
    gptr<const be<s32>> mWeaponIdx_s{};
    gptr<const be<f32>> mPursuitDist_s{};
    gptr<const be<bool>> mIsEndPursuit_s{};
    gptr<const be<bool>> mIsGuardNoPursuit_s{};
};
BOTW_CHECK_SIZE(SeqPursuit, 0x40);

} // namespace uking::ai
