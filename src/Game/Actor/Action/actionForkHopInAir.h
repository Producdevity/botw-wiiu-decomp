// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class ForkHopInAir : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    bool isFinished() const;
    bool isFailed() const;
    bool isChangeable() const;
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void leave_();
    void loadParams_();

  protected:
    u8 mStatePad[0x8]{};
    gptr<const be<f32>> mHopHeight_s{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(ForkHopInAir, mHopHeight_s, 0x18); }
};
BOTW_CHECK_SIZE(ForkHopInAir, 0x1c);

} // namespace uking::action
