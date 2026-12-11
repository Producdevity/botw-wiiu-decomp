// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class GiantNavMoveTarget : public ksys::act::ai::Ai {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mStatePad0[0x20]{};
    gptr<void> mNavCtrl{};
    u8 mStatePad1[0xc]{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(GiantNavMoveTarget, mNavCtrl, 0x40); }
};
BOTW_CHECK_SIZE(GiantNavMoveTarget, 0x50);

} // namespace uking::ai
