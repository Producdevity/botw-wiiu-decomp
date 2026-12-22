// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class CreateDragonChallengeXLink : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    bool oneShot_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<be<s32>> mXLinkHandleIndex_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(CreateDragonChallengeXLink, mXLinkHandleIndex_d, 0x10);
    }
};
BOTW_CHECK_SIZE(CreateDragonChallengeXLink, 0x14);

} // namespace uking::action
