// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/Player/Action/actionPlayerAction.h"

namespace uking::action {

class PlayerGuidedMove : public PlayerAction {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool isChangeable() const;
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    void loadParams_();

  protected:
    gptr<const be<f32>> mDecSpdDist_s{};
    gptr<be<f32>> mStickValue_d{};
    gptr<const be<f32>> mForceTurnDist_s{};
    be<f32> mStickClampMin{};
    be<f32> mStickSpeed{};
    be<f32> mField28{};
    be<u32> mField2c{};
    u8 mField30{};
    BOTW_PAD(0x31, 0x03);
    sead::Vector3f mTargetDir{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(PlayerGuidedMove, mDecSpdDist_s, 0x14);
        BOTW_CHECK_OFFSET(PlayerGuidedMove, mStickValue_d, 0x18);
        BOTW_CHECK_OFFSET(PlayerGuidedMove, mForceTurnDist_s, 0x1c);
        BOTW_CHECK_OFFSET(PlayerGuidedMove, mStickClampMin, 0x20);
        BOTW_CHECK_OFFSET(PlayerGuidedMove, mStickSpeed, 0x24);
        BOTW_CHECK_OFFSET(PlayerGuidedMove, mField28, 0x28);
        BOTW_CHECK_OFFSET(PlayerGuidedMove, mField2c, 0x2c);
        BOTW_CHECK_OFFSET(PlayerGuidedMove, mField30, 0x30);
        BOTW_CHECK_OFFSET(PlayerGuidedMove, mTargetDir, 0x34);
    }
};
BOTW_CHECK_SIZE(PlayerGuidedMove, 0x40);

} // namespace uking::action
