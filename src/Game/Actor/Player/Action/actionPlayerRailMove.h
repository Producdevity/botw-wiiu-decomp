// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class PlayerRailMove : public ksys::act::ai::Action {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    BOTW_PAD(0x10, 0x30);
    sead::SafeString mRailName_d{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(PlayerRailMove, mRailName_d, 0x40); }
};
BOTW_CHECK_SIZE(PlayerRailMove, 0x48);

} // namespace uking::action
