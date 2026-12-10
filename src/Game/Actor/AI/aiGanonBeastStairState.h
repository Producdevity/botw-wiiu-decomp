// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class GanonBeastStairState : public ksys::act::ai::Ai {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    be<u32> mStairState{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(GanonBeastStairState, mStairState, 0x20); }
};
BOTW_CHECK_SIZE(GanonBeastStairState, 0x24);

} // namespace uking::ai
