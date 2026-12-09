// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class GearStop : public ksys::act::ai::Action {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void leave_();
    void loadParams_();

  protected:
    gptr<const be<s32>> mDgnRotDir_m{};
    gptr<const be<f32>> mRotateDamp_m{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(GearStop, mDgnRotDir_m, 0x10);
        BOTW_CHECK_OFFSET(GearStop, mRotateDamp_m, 0x14);
    }
};
BOTW_CHECK_SIZE(GearStop, 0x18);

} // namespace uking::action
