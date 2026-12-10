// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class NPCWaitFrame : public ksys::act::ai::Action {
  public:
    void calc_();
    bool init_(sead::Heap* heap);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    BOTW_PAD(0x10, 0x1c);
    gptr<const be<s32>> mWaitFrame_s{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(NPCWaitFrame, mWaitFrame_s, 0x2c); }
};
BOTW_CHECK_SIZE(NPCWaitFrame, 0x30);

} // namespace uking::action
