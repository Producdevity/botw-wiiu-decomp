// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSeqTwoAction.h"

namespace uking::ai {

class SeqPursuit : public SeqTwoAction {
  public:
    void loadParams_();

    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<s32>> mPursuitPer_s{};
    gptr<const be<s32>> mWeaponIdx_s{};
    gptr<const be<f32>> mPursuitDist_s{};
    gptr<const be<bool>> mIsEndPursuit_s{};
    gptr<const be<bool>> mIsGuardNoPursuit_s{};
    u8 mField40{};
    u8 mDoPursuit{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SeqPursuit, mPursuitPer_s, 0x2c);
        BOTW_CHECK_OFFSET(SeqPursuit, mField40, 0x40);
        BOTW_CHECK_OFFSET(SeqPursuit, mDoPursuit, 0x41);
    }
};
BOTW_CHECK_SIZE(SeqPursuit, 0x44);

} // namespace uking::ai
