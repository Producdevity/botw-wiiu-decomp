// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class OutOfScreen : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void calc_();
    void loadParams_();

  protected:
    gptr<const be<s32>> mUpdateInterval_s{};
    gptr<const be<f32>> mTagetDistance_s{};
    gptr<const be<f32>> mDeleteDistance_s{};
    be<f32> mUpdateTimer{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(OutOfScreen, mUpdateInterval_s, 0x20);
        BOTW_CHECK_OFFSET(OutOfScreen, mTagetDistance_s, 0x24);
        BOTW_CHECK_OFFSET(OutOfScreen, mDeleteDistance_s, 0x28);
        BOTW_CHECK_OFFSET(OutOfScreen, mUpdateTimer, 0x2c);
    }
};
BOTW_CHECK_SIZE(OutOfScreen, 0x30);

} // namespace uking::ai
