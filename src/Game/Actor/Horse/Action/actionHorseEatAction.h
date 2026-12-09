// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class HorseEatAction : public ksys::act::ai::Action {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void leave_();
    void loadParams_();

  protected:
    gptr<const be<f32>> mTargetDirToStickX_s{};
    gptr<const be<f32>> mTargetDistOffset_s{};
    gptr<const be<f32>> mTargetDistToStickY_s{};
    gptr<const be<f32>> mMaxStickXForEat_s{};
    gptr<const be<f32>> mMaxStickYForEat_s{};
    gptr<const be<f32>> mDelayFrames_s{};
    gptr<ksys::act::BaseProcLink> mTargetActor_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(HorseEatAction, mTargetDirToStickX_s, 0x10);
        BOTW_CHECK_OFFSET(HorseEatAction, mTargetDistOffset_s, 0x14);
        BOTW_CHECK_OFFSET(HorseEatAction, mTargetDistToStickY_s, 0x18);
        BOTW_CHECK_OFFSET(HorseEatAction, mMaxStickXForEat_s, 0x1c);
        BOTW_CHECK_OFFSET(HorseEatAction, mMaxStickYForEat_s, 0x20);
        BOTW_CHECK_OFFSET(HorseEatAction, mDelayFrames_s, 0x24);
        BOTW_CHECK_OFFSET(HorseEatAction, mTargetActor_d, 0x28);
    }
};
BOTW_CHECK_SIZE(HorseEatAction, 0x2c);

} // namespace uking::action
