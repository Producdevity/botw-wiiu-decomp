// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class GiantRoamSelect : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void leave_();
    void loadParams_();

  protected:
    gptr<const be<s32>> mGiantRoamType_m{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(GiantRoamSelect, mGiantRoamType_m, 0x20); }
};
BOTW_CHECK_SIZE(GiantRoamSelect, 0x24);

} // namespace uking::ai
