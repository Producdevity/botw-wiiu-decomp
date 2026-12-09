// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class SimpleKnockBackShock : public ksys::act::ai::Action {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void leave_();
    void loadParams_();

  protected:
    gptr<const be<f32>> mHitImpactForce_s{};
    gptr<const be<f32>> mVelReduce_s{};
    gptr<const be<f32>> mVelReduceOnGround_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SimpleKnockBackShock, mHitImpactForce_s, 0x10);
        BOTW_CHECK_OFFSET(SimpleKnockBackShock, mVelReduce_s, 0x14);
        BOTW_CHECK_OFFSET(SimpleKnockBackShock, mVelReduceOnGround_s, 0x18);
    }
};
BOTW_CHECK_SIZE(SimpleKnockBackShock, 0x1c);

} // namespace uking::action
