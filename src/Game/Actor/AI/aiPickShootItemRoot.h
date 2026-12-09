// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class PickShootItemRoot : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<const be<s32>> mRemainTime_s{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(PickShootItemRoot, mRemainTime_s, 0x20); }
};
BOTW_CHECK_SIZE(PickShootItemRoot, 0x24);

} // namespace uking::ai
