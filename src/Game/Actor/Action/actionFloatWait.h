// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class FloatWait : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    BOTW_PAD(0x10, 0x24);
    gptr<const be<f32>> mWaterEffectSpeedRate_s{};
    sead::SafeString mASKeyName_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(FloatWait, mWaterEffectSpeedRate_s, 0x34);
        BOTW_CHECK_OFFSET(FloatWait, mASKeyName_s, 0x38);
    }
};
BOTW_CHECK_SIZE(FloatWait, 0x40);

} // namespace uking::action
