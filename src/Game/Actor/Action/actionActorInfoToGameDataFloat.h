// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class ActorInfoToGameDataFloat : public ksys::act::ai::Action {
  public:
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    sead::SafeString mActorName_d{};
    sead::SafeString mGameDataFloatToName_d{};
    sead::SafeString mParameterName_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ActorInfoToGameDataFloat, mActorName_d, 0x10);
        BOTW_CHECK_OFFSET(ActorInfoToGameDataFloat, mGameDataFloatToName_d, 0x18);
        BOTW_CHECK_OFFSET(ActorInfoToGameDataFloat, mParameterName_d, 0x20);
    }
};
BOTW_CHECK_SIZE(ActorInfoToGameDataFloat, 0x28);

} // namespace uking::action
