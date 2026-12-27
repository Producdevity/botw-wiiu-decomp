// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class EventFadeIn : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void loadParams_();
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<be<s32>> mFadeType_d{};
    gptr<be<s32>> mFadeMode_d{};
    u8 mPad18[0x08]{};
    u8 mIsDemoFade{};
    u8 mPad21[0x3]{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(EventFadeIn, mFadeType_d, 0x10);
        BOTW_CHECK_OFFSET(EventFadeIn, mFadeMode_d, 0x14);
        BOTW_CHECK_OFFSET(EventFadeIn, mIsDemoFade, 0x20);
    }
};
BOTW_CHECK_SIZE(EventFadeIn, 0x24);

} // namespace uking::action
