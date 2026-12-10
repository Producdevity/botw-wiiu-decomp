// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class PlayerDestinationMove : public ksys::act::ai::Action {
  public:
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    BOTW_PAD(0x10, 0x30);
    gptr<be<f32>> mDestPosX_d{};
    gptr<be<f32>> mDestPosY_d{};
    gptr<be<f32>> mDestPosZ_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(PlayerDestinationMove, mDestPosX_d, 0x40);
        BOTW_CHECK_OFFSET(PlayerDestinationMove, mDestPosY_d, 0x44);
        BOTW_CHECK_OFFSET(PlayerDestinationMove, mDestPosZ_d, 0x48);
    }
};
BOTW_CHECK_SIZE(PlayerDestinationMove, 0x4c);

} // namespace uking::action
