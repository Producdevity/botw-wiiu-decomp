// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class GameDataSubFloat : public ksys::act::ai::Action {
  public:
    static GameDataSubFloat* construct(GameDataSubFloat* self, const InitArg* arg);

    bool oneShot_();
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    sead::SafeString mGameDataFloatSrcName_d{};
    sead::SafeString mGameDataFloatDstName_d{};
    sead::SafeString mGameDataFloatToName_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(GameDataSubFloat, mGameDataFloatSrcName_d, 0x10);
        BOTW_CHECK_OFFSET(GameDataSubFloat, mGameDataFloatDstName_d, 0x18);
        BOTW_CHECK_OFFSET(GameDataSubFloat, mGameDataFloatToName_d, 0x20);
    }
};
BOTW_CHECK_SIZE(GameDataSubFloat, 0x28);

} // namespace uking::action
