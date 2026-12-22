// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class GameDataSubInt : public ksys::act::ai::Action {
  public:
    static GameDataSubInt* construct(GameDataSubInt* self, const InitArg* arg);
    bool oneShot_();
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    sead::SafeString mGameDataIntSrcName_d{};
    sead::SafeString mGameDataIntDstName_d{};
    sead::SafeString mGameDataIntToName_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(GameDataSubInt, mGameDataIntSrcName_d, 0x10);
        BOTW_CHECK_OFFSET(GameDataSubInt, mGameDataIntDstName_d, 0x18);
        BOTW_CHECK_OFFSET(GameDataSubInt, mGameDataIntToName_d, 0x20);
    }
};
BOTW_CHECK_SIZE(GameDataSubInt, 0x28);

} // namespace uking::action
