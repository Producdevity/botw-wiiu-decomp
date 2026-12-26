// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class StorePlayerPosAndRotate : public ksys::act::ai::Action {
  public:
    bool oneShot_();
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    sead::SafeString mGameDataVec3fPlayerPos_d{};
    sead::SafeString mGameDataFloatPlayerDirectionY_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(StorePlayerPosAndRotate, mGameDataVec3fPlayerPos_d, 0x10);
        BOTW_CHECK_OFFSET(StorePlayerPosAndRotate, mGameDataFloatPlayerDirectionY_d, 0x18);
    }
};
BOTW_CHECK_SIZE(StorePlayerPosAndRotate, 0x20);

} // namespace uking::action
