// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class SimpleLiftableDLC : public ksys::act::ai::Ai {
  public:
    static SimpleLiftableDLC* construct(SimpleLiftableDLC* self, const InitArg* arg);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void leave_();
    void loadParams_();

  protected:
    gptr<const be<f32>> mScaleToLiftUp_s{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(SimpleLiftableDLC, mScaleToLiftUp_s, 0x20); }
};
BOTW_CHECK_SIZE(SimpleLiftableDLC, 0x24);

} // namespace uking::ai
