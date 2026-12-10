// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class NPCWaitDynFrame : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    BOTW_PAD(0x10, 0x20);
    gptr<be<s32>> mDynWaitFrame_d{};
    sead::SafeString mDynASName_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(NPCWaitDynFrame, mDynWaitFrame_d, 0x30);
        BOTW_CHECK_OFFSET(NPCWaitDynFrame, mDynASName_d, 0x34);
    }
};
BOTW_CHECK_SIZE(NPCWaitDynFrame, 0x3c);

} // namespace uking::action
