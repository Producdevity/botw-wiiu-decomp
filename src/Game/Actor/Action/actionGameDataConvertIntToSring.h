// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class GameDataConvertIntToSring : public ksys::act::ai::Action {
  public:
    bool oneShot_();
    bool init_(sead::Heap* heap);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    sead::SafeString mGameDataIntInput_d{};
    sead::SafeString mGameDataStringOutput_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(GameDataConvertIntToSring, mGameDataIntInput_d, 0x10);
        BOTW_CHECK_OFFSET(GameDataConvertIntToSring, mGameDataStringOutput_d, 0x18);
    }
};
BOTW_CHECK_SIZE(GameDataConvertIntToSring, 0x20);

} // namespace uking::action
