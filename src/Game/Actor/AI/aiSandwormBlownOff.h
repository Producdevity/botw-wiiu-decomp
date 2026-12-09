// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class SandwormBlownOff : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void loadParams_();

  protected:
    gptr<const be<f32>> mBlownOffTimer_s{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(SandwormBlownOff, mBlownOffTimer_s, 0x20); }
};
BOTW_CHECK_SIZE(SandwormBlownOff, 0x24);

} // namespace uking::ai
