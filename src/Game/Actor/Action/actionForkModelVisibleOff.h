// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class ForkModelVisibleOff : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void loadParams_();

  protected:
    u8 mStatePad[0x8]{};
    gptr<const be<bool>> mUseFadeIn_s{};
    gptr<const be<bool>> mUseASEvent_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ForkModelVisibleOff, mUseFadeIn_s, 0x18);
        BOTW_CHECK_OFFSET(ForkModelVisibleOff, mUseASEvent_s, 0x1c);
    }
};
BOTW_CHECK_SIZE(ForkModelVisibleOff, 0x20);

} // namespace uking::action
