// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class RestorePlayerPosAndRotate : public ksys::act::ai::Action {
  public:
    static RestorePlayerPosAndRotate* construct(RestorePlayerPosAndRotate* self,
                                                const InitArg* arg);
    bool oneShot_();
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    sead::SafeString mGameDataVec3fPlayerPos_d{};
    sead::SafeString mGameDataFloatPlayerDirectionY_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(RestorePlayerPosAndRotate, mGameDataVec3fPlayerPos_d, 0x10);
        BOTW_CHECK_OFFSET(RestorePlayerPosAndRotate, mGameDataFloatPlayerDirectionY_d, 0x18);
    }
};
BOTW_CHECK_SIZE(RestorePlayerPosAndRotate, 0x20);

} // namespace uking::action
