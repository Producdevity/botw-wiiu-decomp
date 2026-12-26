// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class GameDataCopyFloat : public ksys::act::ai::Action {
  public:
    bool oneShot_();
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    sead::SafeString mGameDataFloatSrcName_d{};
    sead::SafeString mGameDataFloatDstName_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(GameDataCopyFloat, mGameDataFloatSrcName_d, 0x10);
        BOTW_CHECK_OFFSET(GameDataCopyFloat, mGameDataFloatDstName_d, 0x18);
    }
};
BOTW_CHECK_SIZE(GameDataCopyFloat, 0x20);

} // namespace uking::action
