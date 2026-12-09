// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class ZoraHeroSoulGiftRoot : public ksys::act::ai::Ai {
  public:
    bool init_(sead::Heap* heap);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

    void loadParams_();

  protected:
    u8 mStatePad[0x4c]{};
};
BOTW_CHECK_SIZE(ZoraHeroSoulGiftRoot, 0x6c);

} // namespace uking::ai
