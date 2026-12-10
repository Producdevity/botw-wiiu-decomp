// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class AnmDrivenHover : public ksys::act::ai::Action {
  public:
    void calc_();
    void loadParams_();
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    BOTW_PAD(0x10, 0x1c);
    gptr<const be<f32>> mRotReduceRatio_s{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(AnmDrivenHover, mRotReduceRatio_s, 0x2c); }
};
BOTW_CHECK_SIZE(AnmDrivenHover, 0x30);

} // namespace uking::action
