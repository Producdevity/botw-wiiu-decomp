// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class AwnSeal : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mStatePad[0x284]{};
    gptr<const be<bool>> mSealedSight_s{};
    gptr<const be<bool>> mSealedHearing_s{};
    gptr<const be<bool>> mSealedTerror_s{};
    gptr<const be<bool>> mSealedWorry_s{};
    gptr<ksys::act::ai::ActionBase> mPrevChild{};
    u8 mSealMask{};
    BOTW_PAD(0x2b9, 0x03);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(AwnSeal, mSealedSight_s, 0x2a4);
        BOTW_CHECK_OFFSET(AwnSeal, mSealedHearing_s, 0x2a8);
        BOTW_CHECK_OFFSET(AwnSeal, mSealedTerror_s, 0x2ac);
        BOTW_CHECK_OFFSET(AwnSeal, mSealedWorry_s, 0x2b0);
        BOTW_CHECK_OFFSET(AwnSeal, mPrevChild, 0x2b4);
        BOTW_CHECK_OFFSET(AwnSeal, mSealMask, 0x2b8);
    }
};
BOTW_CHECK_SIZE(AwnSeal, 0x2bc);

} // namespace uking::ai
