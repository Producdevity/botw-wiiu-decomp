// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class CapturedActorReaction : public ksys::act::ai::Ai {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    be<u8> mSkipOnce{};
    BOTW_PAD(0x21, 0x03);

    static void checkOffsets_() { BOTW_CHECK_OFFSET(CapturedActorReaction, mSkipOnce, 0x20); }
};
BOTW_CHECK_SIZE(CapturedActorReaction, 0x24);

} // namespace uking::ai
