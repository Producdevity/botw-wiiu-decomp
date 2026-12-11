// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class HorseReturnToSafePos : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void loadParams_();
    bool handleMessage_(const ksys::Message& message);

  protected:
    gptr<const be<f32>> mStartFadeOutFrame_s{};
    gptr<const be<f32>> mHiddenFrames_s{};
    sead::SafeString mASName_s{};
    be<f32> mTimer{};
    be<u8> mIsActive{};
    BOTW_PAD(0x25, 0x03);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(HorseReturnToSafePos, mStartFadeOutFrame_s, 0x10);
        BOTW_CHECK_OFFSET(HorseReturnToSafePos, mHiddenFrames_s, 0x14);
        BOTW_CHECK_OFFSET(HorseReturnToSafePos, mASName_s, 0x18);
        BOTW_CHECK_OFFSET(HorseReturnToSafePos, mTimer, 0x20);
        BOTW_CHECK_OFFSET(HorseReturnToSafePos, mIsActive, 0x24);
    }
};
BOTW_CHECK_SIZE(HorseReturnToSafePos, 0x28);

} // namespace uking::action
