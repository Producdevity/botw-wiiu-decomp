// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class PlayerRideJump : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool isChangeable() const;
    void loadParams_();

  protected:
    u8 mStatePad[0x4]{};
    gptr<const be<f32>> mRideOffsetPosY_s{};
    gptr<const be<f32>> mRideOffsetPosXZ_s{};
    gptr<const be<f32>> mRideJumpTime_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(PlayerRideJump, mRideOffsetPosY_s, 0x14);
        BOTW_CHECK_OFFSET(PlayerRideJump, mRideOffsetPosXZ_s, 0x18);
        BOTW_CHECK_OFFSET(PlayerRideJump, mRideJumpTime_s, 0x1c);
    }
};
BOTW_CHECK_SIZE(PlayerRideJump, 0x20);

} // namespace uking::action
