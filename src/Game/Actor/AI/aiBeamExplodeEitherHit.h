// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class BeamExplodeEitherHit : public ksys::act::ai::Ai {
  public:
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();

  protected:
    u8 mStatePad[0x10]{};
    gptr<be<bool>> mIsHit_a{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(BeamExplodeEitherHit, mIsHit_a, 0x30); }
};
BOTW_CHECK_SIZE(BeamExplodeEitherHit, 0x34);

} // namespace uking::ai
