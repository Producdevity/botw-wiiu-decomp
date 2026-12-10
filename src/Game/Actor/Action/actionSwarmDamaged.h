// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class SwarmDamaged : public ksys::act::ai::Action {
  public:
    void loadParams_();
    bool init_(sead::Heap* heap);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    BOTW_PAD(0x10, 0xd0);
    gptr<const be<s32>> mDeadSubActorMax_s{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(SwarmDamaged, mDeadSubActorMax_s, 0xe0); }
};
BOTW_CHECK_SIZE(SwarmDamaged, 0xe4);

} // namespace uking::action
