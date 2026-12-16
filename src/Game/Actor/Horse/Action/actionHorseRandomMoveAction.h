// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class HorseRandomMoveAction : public ksys::act::ai::Action {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void enter_(ksys::act::ai::InlineParamPack* params);
    void loadParams_();

  protected:
    u8 mStatePad[0x30]{};
    gptr<const be<f32>> mRadiusLimit_s{};
    gptr<const be<f32>> mForwardDirDistCoefficient_s{};
    gptr<const be<f32>> mDirRandomValue_s{};
    gptr<const be<f32>> mDirRangeDegree_s{};
    gptr<const be<f32>> mRejectDistRatioByNavMeshQuery_s{};
    gptr<const be<bool>> mIsCancelRequestedPathFirst_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(HorseRandomMoveAction, mRadiusLimit_s, 0x40);
        BOTW_CHECK_OFFSET(HorseRandomMoveAction, mForwardDirDistCoefficient_s, 0x44);
        BOTW_CHECK_OFFSET(HorseRandomMoveAction, mDirRandomValue_s, 0x48);
        BOTW_CHECK_OFFSET(HorseRandomMoveAction, mDirRangeDegree_s, 0x4c);
        BOTW_CHECK_OFFSET(HorseRandomMoveAction, mRejectDistRatioByNavMeshQuery_s, 0x50);
        BOTW_CHECK_OFFSET(HorseRandomMoveAction, mIsCancelRequestedPathFirst_s, 0x54);
    }
};
BOTW_CHECK_SIZE(HorseRandomMoveAction, 0x58);

} // namespace uking::action
