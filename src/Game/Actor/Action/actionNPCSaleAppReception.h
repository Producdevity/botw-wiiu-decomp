// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class NPCSaleAppReception : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<sead::Heap> mHeap{};
    be<u32> mState{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(NPCSaleAppReception, mHeap, 0x10);
        BOTW_CHECK_OFFSET(NPCSaleAppReception, mState, 0x14);
    }
};
BOTW_CHECK_SIZE(NPCSaleAppReception, 0x18);

} // namespace uking::action
