// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class HorseReturnToSafePos : public ksys::act::ai::Action {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void loadParams_();

  protected:
    gptr<const be<f32>> mStartFadeOutFrame_s{};
    gptr<const be<f32>> mHiddenFrames_s{};
    sead::SafeString mASName_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(HorseReturnToSafePos, mStartFadeOutFrame_s, 0x10);
        BOTW_CHECK_OFFSET(HorseReturnToSafePos, mHiddenFrames_s, 0x14);
        BOTW_CHECK_OFFSET(HorseReturnToSafePos, mASName_s, 0x18);
    }
};
BOTW_CHECK_SIZE(HorseReturnToSafePos, 0x20);

} // namespace uking::action
