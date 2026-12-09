// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class ActorInfoToGameDataInt : public ksys::act::ai::Action {
  public:
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    sead::SafeString mActorName_d{};
    sead::SafeString mGameDataIntToName_d{};
    sead::SafeString mParameterName_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ActorInfoToGameDataInt, mActorName_d, 0x10);
        BOTW_CHECK_OFFSET(ActorInfoToGameDataInt, mGameDataIntToName_d, 0x18);
        BOTW_CHECK_OFFSET(ActorInfoToGameDataInt, mParameterName_d, 0x20);
    }
};
BOTW_CHECK_SIZE(ActorInfoToGameDataInt, 0x28);

} // namespace uking::action
