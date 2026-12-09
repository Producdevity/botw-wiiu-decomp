// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class ForkASTrgTurnGround : public ksys::act::ai::Action {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<const be<f32>> mSpeedBasePosRatio_s{};
    gptr<const be<f32>> mOnAfterGroundRotAngle_s{};
    gptr<const sead::Vector3f> mAxis_s{};
    gptr<const sead::Vector3f> mCtrlOffset_s{};
    gptr<const sead::Vector3f> mCtrlAngleOffset_s{};
    gptr<const sead::Vector3f> mActMoveVec_s{};
    gptr<void> mCRBOffsetUnit_a{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ForkASTrgTurnGround, mSpeedBasePosRatio_s, 0x10);
        BOTW_CHECK_OFFSET(ForkASTrgTurnGround, mOnAfterGroundRotAngle_s, 0x14);
        BOTW_CHECK_OFFSET(ForkASTrgTurnGround, mAxis_s, 0x18);
        BOTW_CHECK_OFFSET(ForkASTrgTurnGround, mCtrlOffset_s, 0x1c);
        BOTW_CHECK_OFFSET(ForkASTrgTurnGround, mCtrlAngleOffset_s, 0x20);
        BOTW_CHECK_OFFSET(ForkASTrgTurnGround, mActMoveVec_s, 0x24);
        BOTW_CHECK_OFFSET(ForkASTrgTurnGround, mCRBOffsetUnit_a, 0x28);
    }
};
BOTW_CHECK_SIZE(ForkASTrgTurnGround, 0x2c);

} // namespace uking::action
