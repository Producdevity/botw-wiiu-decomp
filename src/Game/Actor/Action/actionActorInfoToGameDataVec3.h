// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class ActorInfoToGameDataVec3 : public ksys::act::ai::Action {
  public:
    static ActorInfoToGameDataVec3* construct(ActorInfoToGameDataVec3* self, const InitArg* arg);
    bool oneShot_();
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    sead::SafeString mActorName_d{};
    sead::SafeString mUniqueName_d{};
    sead::SafeString mGameDataVec3fToName_d{};
    sead::SafeString mParameterName_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ActorInfoToGameDataVec3, mActorName_d, 0x10);
        BOTW_CHECK_OFFSET(ActorInfoToGameDataVec3, mUniqueName_d, 0x18);
        BOTW_CHECK_OFFSET(ActorInfoToGameDataVec3, mGameDataVec3fToName_d, 0x20);
        BOTW_CHECK_OFFSET(ActorInfoToGameDataVec3, mParameterName_d, 0x28);
    }
};
BOTW_CHECK_SIZE(ActorInfoToGameDataVec3, 0x30);

} // namespace uking::action
