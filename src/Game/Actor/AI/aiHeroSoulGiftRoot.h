// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class HeroSoulGiftRoot : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    bool init_(sead::Heap* heap);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<bool>> mUseInitMtxForBasePos_s{};
    gptr<const be<bool>> mUseInitMtxForBaseRot_s{};
    gptr<const sead::Vector3f> mPosOffset_s{};
    gptr<const sead::Vector3f> mRotOffset_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(HeroSoulGiftRoot, mUseInitMtxForBasePos_s, 0x20);
        BOTW_CHECK_OFFSET(HeroSoulGiftRoot, mUseInitMtxForBaseRot_s, 0x24);
        BOTW_CHECK_OFFSET(HeroSoulGiftRoot, mPosOffset_s, 0x28);
        BOTW_CHECK_OFFSET(HeroSoulGiftRoot, mRotOffset_s, 0x2c);
    }
};
BOTW_CHECK_SIZE(HeroSoulGiftRoot, 0x30);

} // namespace uking::ai
