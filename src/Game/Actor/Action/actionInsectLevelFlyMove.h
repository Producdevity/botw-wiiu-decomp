// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class InsectLevelFlyMove : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    bool init_(sead::Heap* heap);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    BOTW_PAD(0x10, 0xcc);
    gptr<const be<f32>> mReduceSpeedRateWithWind_s{};
    gptr<const be<f32>> mWindVelocityLimit4Reduce_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(InsectLevelFlyMove, mReduceSpeedRateWithWind_s, 0xdc);
        BOTW_CHECK_OFFSET(InsectLevelFlyMove, mWindVelocityLimit4Reduce_s, 0xe0);
    }
};
BOTW_CHECK_SIZE(InsectLevelFlyMove, 0xe4);

} // namespace uking::action
