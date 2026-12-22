// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class TreasureBoxRoot : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void leave_();
    void loadParams_();
    bool handleMessage_(const ksys::Message& msg);

  protected:
    gptr<const be<f32>> mInGroundOffsetY_s{};
    gptr<const be<f32>> mInGroundScale_s{};
    gptr<const be<f32>> mOnGroundOffsetY_s{};
    gptr<const be<f32>> mOnGroundScale_s{};
    gptr<const be<f32>> mJumpPower_s{};
    gptr<const be<bool>> mDebugDraw_s{};
    gptr<const be<bool>> mIsInGround_m{};
    gptr<const be<bool>> mEnableRevival_m{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(TreasureBoxRoot, mInGroundOffsetY_s, 0x20);
        BOTW_CHECK_OFFSET(TreasureBoxRoot, mInGroundScale_s, 0x24);
        BOTW_CHECK_OFFSET(TreasureBoxRoot, mOnGroundOffsetY_s, 0x28);
        BOTW_CHECK_OFFSET(TreasureBoxRoot, mOnGroundScale_s, 0x2c);
        BOTW_CHECK_OFFSET(TreasureBoxRoot, mJumpPower_s, 0x30);
        BOTW_CHECK_OFFSET(TreasureBoxRoot, mDebugDraw_s, 0x34);
        BOTW_CHECK_OFFSET(TreasureBoxRoot, mIsInGround_m, 0x38);
        BOTW_CHECK_OFFSET(TreasureBoxRoot, mEnableRevival_m, 0x3c);
    }
};
BOTW_CHECK_SIZE(TreasureBoxRoot, 0x40);

} // namespace uking::ai
