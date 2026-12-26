// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"
#include "Game/Actor/messageHelpers.h"

namespace uking::ai {

class GuardianRoot : public ksys::act::ai::Ai {
  public:
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mPad20[0xc]{};
    uking::actor::MessageReceiver mMessage{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(GuardianRoot, mMessage, 0x2c); }
};
BOTW_CHECK_SIZE(GuardianRoot, 0x50);

} // namespace uking::ai
