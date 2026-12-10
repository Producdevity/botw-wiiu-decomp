// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class EventRegisterToDeathConter : public ksys::act::ai::Action {
  public:
    bool oneShot_();
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<be<bool>> mIsInitializeData_d{};
    sead::SafeString mActorName_d{};
    sead::SafeString mGameDataName_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(EventRegisterToDeathConter, mIsInitializeData_d, 0x10);
        BOTW_CHECK_OFFSET(EventRegisterToDeathConter, mActorName_d, 0x14);
        BOTW_CHECK_OFFSET(EventRegisterToDeathConter, mGameDataName_d, 0x1c);
    }
};
BOTW_CHECK_SIZE(EventRegisterToDeathConter, 0x24);

} // namespace uking::action
