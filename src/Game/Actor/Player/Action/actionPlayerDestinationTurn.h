// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class PlayerDestinationTurn : public ksys::act::ai::Action {
  public:
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool isChangeable() const;
    void loadParams_();

  protected:
    BOTW_PAD(0x10, 0x4);
    gptr<be<f32>> mDestPosX_d{};
    gptr<be<f32>> mDestPosY_d{};
    gptr<be<f32>> mDestPosZ_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(PlayerDestinationTurn, mDestPosX_d, 0x14);
        BOTW_CHECK_OFFSET(PlayerDestinationTurn, mDestPosY_d, 0x18);
        BOTW_CHECK_OFFSET(PlayerDestinationTurn, mDestPosZ_d, 0x1c);
    }
};
BOTW_CHECK_SIZE(PlayerDestinationTurn, 0x20);

} // namespace uking::action
