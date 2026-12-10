// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class BeeAttack : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    BOTW_PAD(0x10, 0x7c);
    gptr<const be<f32>> mThroughDist_s{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(BeeAttack, mThroughDist_s, 0x8c); }
};
BOTW_CHECK_SIZE(BeeAttack, 0x90);

} // namespace uking::action
