// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class CapturedActFreeze : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    BOTW_PAD(0x10, 0x30);
    gptr<const be<f32>> mPauseDelayFrames_s{};
    sead::SafeString mASKeyName_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(CapturedActFreeze, mPauseDelayFrames_s, 0x40);
        BOTW_CHECK_OFFSET(CapturedActFreeze, mASKeyName_s, 0x44);
    }
};
BOTW_CHECK_SIZE(CapturedActFreeze, 0x4c);

} // namespace uking::action
