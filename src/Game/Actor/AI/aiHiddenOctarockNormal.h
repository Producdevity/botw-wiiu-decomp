// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class HiddenOctarockNormal : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    bool init_(sead::Heap* heap);
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mStatePad[0x284]{};
    gptr<const be<f32>> mOptionHitReactionDelay_s{};
    gptr<const be<bool>> mIsSitDown_s{};
    gptr<const be<bool>> mIsHitGround_s{};
    gptr<const be<bool>> mIsReactionByWigHit_s{};
    gptr<const be<bool>> mIsHide_s{};
    gptr<const be<bool>> mIsIvalidateSight_s{};
    gptr<const be<bool>> mIsSealHearing_s{};
    gptr<const be<bool>> mIsNearCreate_m{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(HiddenOctarockNormal, mOptionHitReactionDelay_s, 0x2a4);
        BOTW_CHECK_OFFSET(HiddenOctarockNormal, mIsSitDown_s, 0x2a8);
        BOTW_CHECK_OFFSET(HiddenOctarockNormal, mIsHitGround_s, 0x2ac);
        BOTW_CHECK_OFFSET(HiddenOctarockNormal, mIsReactionByWigHit_s, 0x2b0);
        BOTW_CHECK_OFFSET(HiddenOctarockNormal, mIsHide_s, 0x2b4);
        BOTW_CHECK_OFFSET(HiddenOctarockNormal, mIsIvalidateSight_s, 0x2b8);
        BOTW_CHECK_OFFSET(HiddenOctarockNormal, mIsSealHearing_s, 0x2bc);
        BOTW_CHECK_OFFSET(HiddenOctarockNormal, mIsNearCreate_m, 0x2c0);
    }
};
BOTW_CHECK_SIZE(HiddenOctarockNormal, 0x2c4);

} // namespace uking::ai
