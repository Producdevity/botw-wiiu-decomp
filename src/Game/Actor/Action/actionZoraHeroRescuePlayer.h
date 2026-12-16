// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class ZoraHeroRescuePlayer : public ksys::act::ai::Action {
  public:
    bool oneShot_();
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<void> mZoraHeroShowMsgUnit_a{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ZoraHeroRescuePlayer, mZoraHeroShowMsgUnit_a, 0x10);
    }
};
BOTW_CHECK_SIZE(ZoraHeroRescuePlayer, 0x14);

} // namespace uking::action
