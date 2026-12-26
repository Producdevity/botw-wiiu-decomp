// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class EventFadeIn : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    void loadParams_();
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mPad10[0x10]{};
    u8 mIsDemoFade{};
    u8 mPad21[0x3]{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(EventFadeIn, mIsDemoFade, 0x20); }
};
BOTW_CHECK_SIZE(EventFadeIn, 0x24);

} // namespace uking::action
