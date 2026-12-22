// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class GerudoHeroSoulGiftRoot : public ksys::act::ai::Ai {
  public:
    static GerudoHeroSoulGiftRoot* construct(GerudoHeroSoulGiftRoot* self, const InitArg* arg);

    void loadParams_();

    bool init_(sead::Heap* heap);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mStatePad[0x44]{};
    gptr<const be<f32>> mMaxLength_s{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(GerudoHeroSoulGiftRoot, mMaxLength_s, 0x64); }
};
BOTW_CHECK_SIZE(GerudoHeroSoulGiftRoot, 0x68);

} // namespace uking::ai
