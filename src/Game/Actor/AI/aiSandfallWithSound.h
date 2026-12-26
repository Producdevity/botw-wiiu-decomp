// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class SandfallWithSound : public ksys::act::ai::Ai {
  public:
    static SandfallWithSound* construct(SandfallWithSound* self, const InitArg& arg);

    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mStatePad[0x14]{};
    // 0x34
    sead::Vector3f mSoundPosition{};
};
BOTW_CHECK_SIZE(SandfallWithSound, 0x40);

} // namespace uking::ai
