// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class SoundTrigger : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<be<s32>> mSoundDelay_d{};
    sead::SafeString mSound_d{};
    sead::SafeString mSLinkInst_d{};
    be<s32> mRemainDelay{};
    BOTW_PAD(0x28, 0x08);
    be<u8> mFlag30{};
    BOTW_PAD(0x31, 0x03);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SoundTrigger, mSoundDelay_d, 0x10);
        BOTW_CHECK_OFFSET(SoundTrigger, mSound_d, 0x14);
        BOTW_CHECK_OFFSET(SoundTrigger, mSLinkInst_d, 0x1c);
        BOTW_CHECK_OFFSET(SoundTrigger, mRemainDelay, 0x24);
        BOTW_CHECK_OFFSET(SoundTrigger, mFlag30, 0x30);
    }
};
BOTW_CHECK_SIZE(SoundTrigger, 0x34);

} // namespace uking::action
