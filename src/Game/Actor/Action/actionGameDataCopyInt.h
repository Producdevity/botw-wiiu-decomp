// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class GameDataCopyInt : public ksys::act::ai::Action {
  public:
    bool oneShot_();
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    sead::SafeString mGameDataIntSrcName_d{};
    sead::SafeString mGameDataIntDstName_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(GameDataCopyInt, mGameDataIntSrcName_d, 0x10);
        BOTW_CHECK_OFFSET(GameDataCopyInt, mGameDataIntDstName_d, 0x18);
    }
};
BOTW_CHECK_SIZE(GameDataCopyInt, 0x20);

} // namespace uking::action
