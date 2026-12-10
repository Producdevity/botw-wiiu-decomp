// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class EventAppearFlyDistance : public ksys::act::ai::Action {
  public:
    bool oneShot_();
    bool init_(sead::Heap* heap);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    sead::SafeString mGameDataFloatDistance_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(EventAppearFlyDistance, mGameDataFloatDistance_d, 0x10);
    }
};
BOTW_CHECK_SIZE(EventAppearFlyDistance, 0x18);

} // namespace uking::action
