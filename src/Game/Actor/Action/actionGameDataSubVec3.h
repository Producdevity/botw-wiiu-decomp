// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class GameDataSubVec3 : public ksys::act::ai::Action {
  public:
    static GameDataSubVec3* construct(GameDataSubVec3* self, const InitArg* arg);

    bool oneShot_();
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    sead::SafeString mGameDataVec3fSrcName_d{};
    sead::SafeString mGameDataVec3fDstName_d{};
    sead::SafeString mGameDataVec3fToName_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(GameDataSubVec3, mGameDataVec3fSrcName_d, 0x10);
        BOTW_CHECK_OFFSET(GameDataSubVec3, mGameDataVec3fDstName_d, 0x18);
        BOTW_CHECK_OFFSET(GameDataSubVec3, mGameDataVec3fToName_d, 0x20);
    }
};
BOTW_CHECK_SIZE(GameDataSubVec3, 0x28);

} // namespace uking::action
