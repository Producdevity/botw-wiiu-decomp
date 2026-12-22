// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class EventVariableFadeIn : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    void calc_();
    void leave_();
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<s32>> mFadeType_d{};
    BOTW_PAD(0x14, 0x0c);
    u8 mUseAlternateScreen{};
    BOTW_PAD(0x21, 0x03);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(EventVariableFadeIn, mFadeType_d, 0x10);
        BOTW_CHECK_OFFSET(EventVariableFadeIn, mUseAlternateScreen, 0x20);
    }
};
BOTW_CHECK_SIZE(EventVariableFadeIn, 0x24);

} // namespace uking::action
