// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class EventIncreaseGameDataIntAction : public ksys::act::ai::Action {
  public:
    bool oneShot_();
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<be<s32>> mValue_d{};
    sead::SafeString mGameDataIntName_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(EventIncreaseGameDataIntAction, mValue_d, 0x10);
        BOTW_CHECK_OFFSET(EventIncreaseGameDataIntAction, mGameDataIntName_d, 0x14);
    }
};
BOTW_CHECK_SIZE(EventIncreaseGameDataIntAction, 0x1c);

} // namespace uking::action
