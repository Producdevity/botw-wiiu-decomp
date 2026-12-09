// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class AnimalEatAction : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<const be<f32>> mMinFramesPlayWaitAS_s{};
    gptr<ksys::act::BaseProcLink> mTargetActor_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(AnimalEatAction, mMinFramesPlayWaitAS_s, 0x10);
        BOTW_CHECK_OFFSET(AnimalEatAction, mTargetActor_d, 0x14);
    }
};
BOTW_CHECK_SIZE(AnimalEatAction, 0x18);

} // namespace uking::action
