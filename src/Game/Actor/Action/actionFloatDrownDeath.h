// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class FloatDrownDeath : public ksys::act::ai::Action {
  public:
    void calc_();
    void leave_();
    bool init_(sead::Heap* heap);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<const be<f32>> mFloatDepth_s{};
    gptr<const be<f32>> mFloatSpeed_s{};
    sead::SafeString mASName_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(FloatDrownDeath, mFloatDepth_s, 0x10);
        BOTW_CHECK_OFFSET(FloatDrownDeath, mFloatSpeed_s, 0x14);
        BOTW_CHECK_OFFSET(FloatDrownDeath, mASName_s, 0x18);
    }
};
BOTW_CHECK_SIZE(FloatDrownDeath, 0x20);

} // namespace uking::action
