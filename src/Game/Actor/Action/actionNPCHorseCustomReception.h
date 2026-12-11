// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class NPCHorseCustomReception : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void loadParams_();

  protected:
    gptr<be<s32>> mCustomItemType_d{};
    be<u8> mIsStarted{};
    BOTW_PAD(0x15, 3);
    be<s32> mState{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(NPCHorseCustomReception, mCustomItemType_d, 0x10);
        BOTW_CHECK_OFFSET(NPCHorseCustomReception, mIsStarted, 0x14);
        BOTW_CHECK_OFFSET(NPCHorseCustomReception, mState, 0x18);
    }
};
BOTW_CHECK_SIZE(NPCHorseCustomReception, 0x1c);

} // namespace uking::action
