// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class ForkLodTimer : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    BOTW_PAD(0x10, 0x8);
    gptr<const be<s32>> mWaitFrame_s{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(ForkLodTimer, mWaitFrame_s, 0x18); }
};
BOTW_CHECK_SIZE(ForkLodTimer, 0x1c);

} // namespace uking::action
