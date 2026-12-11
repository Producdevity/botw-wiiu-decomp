// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class PlayerWallDashUp : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool isChangeable() const;
    void loadParams_();

  protected:
    u8 mStatePad[0x4]{};
    gptr<const be<f32>> mJumpHeight_s{};
    gptr<const be<f32>> mMinSpeedF_s{};
    gptr<const be<f32>> mMaxSpeedF_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(PlayerWallDashUp, mJumpHeight_s, 0x14);
        BOTW_CHECK_OFFSET(PlayerWallDashUp, mMinSpeedF_s, 0x18);
        BOTW_CHECK_OFFSET(PlayerWallDashUp, mMaxSpeedF_s, 0x1c);
    }
};
BOTW_CHECK_SIZE(PlayerWallDashUp, 0x20);

} // namespace uking::action
