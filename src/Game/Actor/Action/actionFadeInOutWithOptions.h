// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class FadeInOutWithOptions : public ksys::act::ai::Action {
  public:
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void loadParams_();

  protected:
    gptr<const be<s32>> mFadeType_s{};
    gptr<const be<f32>> mFadeStartFrame_s{};
    gptr<const be<f32>> mFadeFinishFrame_s{};
    gptr<const be<bool>> mToggleAttention_s{};
    gptr<const be<bool>> mToggleAwareness_s{};
    gptr<const be<bool>> mToggleEffects_s{};
    gptr<const be<bool>> mToggleCollision_s{};
    gptr<const be<bool>> mToggleHorseOptions_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(FadeInOutWithOptions, mFadeType_s, 0x10);
        BOTW_CHECK_OFFSET(FadeInOutWithOptions, mFadeStartFrame_s, 0x14);
        BOTW_CHECK_OFFSET(FadeInOutWithOptions, mFadeFinishFrame_s, 0x18);
        BOTW_CHECK_OFFSET(FadeInOutWithOptions, mToggleAttention_s, 0x1c);
        BOTW_CHECK_OFFSET(FadeInOutWithOptions, mToggleAwareness_s, 0x20);
        BOTW_CHECK_OFFSET(FadeInOutWithOptions, mToggleEffects_s, 0x24);
        BOTW_CHECK_OFFSET(FadeInOutWithOptions, mToggleCollision_s, 0x28);
        BOTW_CHECK_OFFSET(FadeInOutWithOptions, mToggleHorseOptions_s, 0x2c);
    }
};
BOTW_CHECK_SIZE(FadeInOutWithOptions, 0x30);

} // namespace uking::action
