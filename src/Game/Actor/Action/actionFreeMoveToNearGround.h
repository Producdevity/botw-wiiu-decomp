// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class FreeMoveToNearGround : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    bool isChangeable() const;
    bool init_(sead::Heap* heap);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    BOTW_PAD(0x10, 0x7c);
    gptr<const be<f32>> mReduceSpeedRateWithWind_s{};
    gptr<const be<f32>> mWindVelocityLimit4Reduce_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(FreeMoveToNearGround, mReduceSpeedRateWithWind_s, 0x8c);
        BOTW_CHECK_OFFSET(FreeMoveToNearGround, mWindVelocityLimit4Reduce_s, 0x90);
    }
};
BOTW_CHECK_SIZE(FreeMoveToNearGround, 0x94);

} // namespace uking::action
