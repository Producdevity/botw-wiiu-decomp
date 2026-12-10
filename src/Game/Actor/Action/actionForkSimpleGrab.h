// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class ForkSimpleGrab : public ksys::act::ai::Action {
  public:
    void loadParams_();
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    BOTW_PAD(0x10, 0xc);
    gptr<const be<f32>> mCheckRadius_s{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(ForkSimpleGrab, mCheckRadius_s, 0x1c); }
};
BOTW_CHECK_SIZE(ForkSimpleGrab, 0x20);

} // namespace uking::action
