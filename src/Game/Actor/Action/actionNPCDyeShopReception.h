// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class NPCDyeShopReception : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    be<bool> mIsStarted{};
    BOTW_PAD(0x11, 3);
    be<s32> mState{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(NPCDyeShopReception, mIsStarted, 0x10);
        BOTW_CHECK_OFFSET(NPCDyeShopReception, mState, 0x14);
    }
};
BOTW_CHECK_SIZE(NPCDyeShopReception, 0x18);

} // namespace uking::action
