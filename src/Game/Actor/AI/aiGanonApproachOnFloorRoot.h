// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class GanonApproachOnFloorRoot : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void loadParams_();

  protected:
    gptr<const be<f32>> mFinDist_s{};
    gptr<const be<f32>> mApproachTime_s{};
    gptr<const be<f32>> mFinFarDist_s{};
    gptr<const be<f32>> mMoveFrontRate_s{};
    gptr<const be<f32>> mMoveFrontLRRate_s{};
    gptr<const be<f32>> mMoveBackLRRate_s{};
    gptr<const be<f32>> mCloseDist_s{};
    gptr<const be<f32>> mForbitAngMin_s{};
    gptr<const be<f32>> mForbitAngMax_s{};
    gptr<const be<f32>> mCheckPosAng0_s{};
    gptr<const be<f32>> mCheckPosAng1_s{};
    gptr<const be<f32>> mCheckPosAng2_s{};
    gptr<const be<f32>> mCheckPosAng3_s{};
    gptr<const be<f32>> mCheckPosAng4_s{};
    gptr<be<bool>> mIsMoveSide_d{};
    gptr<be<bool>> mIsChangeable_d{};
    gptr<sead::Vector3f> mTargetPos_d{};
    gptr<sead::Vector3f> mMoveDstPos_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(GanonApproachOnFloorRoot, mFinDist_s, 0x20);
        BOTW_CHECK_OFFSET(GanonApproachOnFloorRoot, mApproachTime_s, 0x24);
        BOTW_CHECK_OFFSET(GanonApproachOnFloorRoot, mFinFarDist_s, 0x28);
        BOTW_CHECK_OFFSET(GanonApproachOnFloorRoot, mMoveFrontRate_s, 0x2c);
        BOTW_CHECK_OFFSET(GanonApproachOnFloorRoot, mMoveFrontLRRate_s, 0x30);
        BOTW_CHECK_OFFSET(GanonApproachOnFloorRoot, mMoveBackLRRate_s, 0x34);
        BOTW_CHECK_OFFSET(GanonApproachOnFloorRoot, mCloseDist_s, 0x38);
        BOTW_CHECK_OFFSET(GanonApproachOnFloorRoot, mForbitAngMin_s, 0x3c);
        BOTW_CHECK_OFFSET(GanonApproachOnFloorRoot, mForbitAngMax_s, 0x40);
        BOTW_CHECK_OFFSET(GanonApproachOnFloorRoot, mCheckPosAng0_s, 0x44);
        BOTW_CHECK_OFFSET(GanonApproachOnFloorRoot, mCheckPosAng1_s, 0x48);
        BOTW_CHECK_OFFSET(GanonApproachOnFloorRoot, mCheckPosAng2_s, 0x4c);
        BOTW_CHECK_OFFSET(GanonApproachOnFloorRoot, mCheckPosAng3_s, 0x50);
        BOTW_CHECK_OFFSET(GanonApproachOnFloorRoot, mCheckPosAng4_s, 0x54);
        BOTW_CHECK_OFFSET(GanonApproachOnFloorRoot, mIsMoveSide_d, 0x58);
        BOTW_CHECK_OFFSET(GanonApproachOnFloorRoot, mIsChangeable_d, 0x5c);
        BOTW_CHECK_OFFSET(GanonApproachOnFloorRoot, mTargetPos_d, 0x60);
        BOTW_CHECK_OFFSET(GanonApproachOnFloorRoot, mMoveDstPos_d, 0x64);
    }
};
BOTW_CHECK_SIZE(GanonApproachOnFloorRoot, 0x68);

} // namespace uking::ai
