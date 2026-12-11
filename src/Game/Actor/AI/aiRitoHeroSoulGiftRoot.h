// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class RitoHeroSoulGiftRoot : public ksys::act::ai::Ai {
  public:
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    struct SafeStringView {
        gptr<const char> mStringTop{};
        gptr<const void> mVtbl{};
    };
    BOTW_CHECK_SIZE(SafeStringView, 0x08);

    BOTW_PAD(0x20, 0x44);
    SafeStringView mActorName{};
    BOTW_PAD(0x6c, 0x04);
    u8 mActorLink[0x0c]{};
    be<u8> mFlag7C{};
    BOTW_PAD(0x7d, 0x03);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(RitoHeroSoulGiftRoot, mActorName, 0x64);
        BOTW_CHECK_OFFSET(RitoHeroSoulGiftRoot, mActorLink, 0x70);
        BOTW_CHECK_OFFSET(RitoHeroSoulGiftRoot, mFlag7C, 0x7c);
    }
};
BOTW_CHECK_SIZE(RitoHeroSoulGiftRoot, 0x80);

} // namespace uking::ai
