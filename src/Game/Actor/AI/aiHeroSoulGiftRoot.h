// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class HeroSoulGiftRoot : public ksys::act::ai::Ai {
  public:
    static HeroSoulGiftRoot* construct(HeroSoulGiftRoot* self, const InitArg* arg);
    void loadParams_();

    bool init_(sead::Heap* heap);
    void calc_();
    bool handleMessage_(const ksys::Message& message);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<bool>> mUseInitMtxForBasePos_s{};
    gptr<const be<bool>> mUseInitMtxForBaseRot_s{};
    gptr<const sead::Vector3f> mPosOffset_s{};
    gptr<const sead::Vector3f> mRotOffset_s{};
    u8 mPad30[0x30]{};
    u8 mFlag60{};
    u8 mPad61[3]{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(HeroSoulGiftRoot, mUseInitMtxForBasePos_s, 0x20);
        BOTW_CHECK_OFFSET(HeroSoulGiftRoot, mUseInitMtxForBaseRot_s, 0x24);
        BOTW_CHECK_OFFSET(HeroSoulGiftRoot, mPosOffset_s, 0x28);
        BOTW_CHECK_OFFSET(HeroSoulGiftRoot, mRotOffset_s, 0x2c);
        BOTW_CHECK_OFFSET(HeroSoulGiftRoot, mFlag60, 0x60);
    }
};
BOTW_CHECK_SIZE(HeroSoulGiftRoot, 0x64);

} // namespace uking::ai
