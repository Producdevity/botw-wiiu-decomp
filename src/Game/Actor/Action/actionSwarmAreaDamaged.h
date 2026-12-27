// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class SwarmAreaDamaged : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    void loadParams_();
    bool init_(sead::Heap* heap);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    BOTW_PAD(0x10, 0xd0);
    gptr<const be<s32>> mDeadSubActorMax_s{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(SwarmAreaDamaged, mDeadSubActorMax_s, 0xe0); }
};
BOTW_CHECK_SIZE(SwarmAreaDamaged, 0xe4);

} // namespace uking::action
