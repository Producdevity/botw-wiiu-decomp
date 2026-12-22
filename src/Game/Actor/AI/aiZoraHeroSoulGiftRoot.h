// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class ZoraHeroSoulGiftRoot : public ksys::act::ai::Ai {
  public:
    bool init_(sead::Heap* heap);
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

    void loadParams_();
    bool handleMessage_(const ksys::Message& message);

  protected:
    BOTW_PAD(0x20, 0x44);
    be<bool> mIsGiftReady{};
    u8 mPad65[0x3]{};
    be<s32> mGiftTimer{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ZoraHeroSoulGiftRoot, mIsGiftReady, 0x64);
        BOTW_CHECK_OFFSET(ZoraHeroSoulGiftRoot, mGiftTimer, 0x68);
    }
};
BOTW_CHECK_SIZE(ZoraHeroSoulGiftRoot, 0x6c);

} // namespace uking::ai
