// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class ItemRoot : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    bool init_(sead::Heap* heap);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<f32>> mAtHitImpulseRate_s{};
    gptr<const be<s32>> mInitMotionStatus_m{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ItemRoot, mAtHitImpulseRate_s, 0x20);
        BOTW_CHECK_OFFSET(ItemRoot, mInitMotionStatus_m, 0x24);
    }
};
BOTW_CHECK_SIZE(ItemRoot, 0x28);

} // namespace uking::ai
