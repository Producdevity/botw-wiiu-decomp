// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class OctarockOptionRoot : public ksys::act::ai::Ai {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    BOTW_PAD(0x20, 0x64);
    gptr<const u8> mIsResetVelocity_s{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(OctarockOptionRoot, mIsResetVelocity_s, 0x84); }
};
BOTW_CHECK_SIZE(OctarockOptionRoot, 0x88);

} // namespace uking::ai
