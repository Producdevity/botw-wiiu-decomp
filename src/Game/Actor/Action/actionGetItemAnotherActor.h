// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class GetItemAnotherActor : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    sead::SafeString mGetActorName_d{};
    gptr<be<s32>> mGetNumLeft_a{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(GetItemAnotherActor, mGetActorName_d, 0x10);
        BOTW_CHECK_OFFSET(GetItemAnotherActor, mGetNumLeft_a, 0x18);
    }
};
BOTW_CHECK_SIZE(GetItemAnotherActor, 0x1c);

} // namespace uking::action
