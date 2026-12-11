// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class CapturedActFreeze : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    BOTW_PAD(0x10, 0x30);
    gptr<const be<f32>> mPauseDelayFrames_s{};
    sead::SafeString mASKeyName_s{};
    be<f32> mDelayTimer{};
    be<f32> mDelayInit{};
    be<f32> mField54{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(CapturedActFreeze, mPauseDelayFrames_s, 0x40);
        BOTW_CHECK_OFFSET(CapturedActFreeze, mASKeyName_s, 0x44);
        BOTW_CHECK_OFFSET(CapturedActFreeze, mDelayTimer, 0x4c);
        BOTW_CHECK_OFFSET(CapturedActFreeze, mDelayInit, 0x50);
        BOTW_CHECK_OFFSET(CapturedActFreeze, mField54, 0x54);
    }
};
BOTW_CHECK_SIZE(CapturedActFreeze, 0x58);

} // namespace uking::action
