// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class TeleportTargetFrontInAir : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void loadParams_();

  protected:
    gptr<const be<f32>> mTerritoryArea_m{};
    gptr<const be<f32>> mDistMin_s{};
    gptr<const be<f32>> mDistMax_s{};
    gptr<const be<f32>> mFrontAngle_s{};
    gptr<const be<f32>> mHeightOffset_s{};
    gptr<const be<f32>> mTerritoryArea_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(TeleportTargetFrontInAir, mTerritoryArea_m, 0x10);
        BOTW_CHECK_OFFSET(TeleportTargetFrontInAir, mDistMin_s, 0x14);
        BOTW_CHECK_OFFSET(TeleportTargetFrontInAir, mDistMax_s, 0x18);
        BOTW_CHECK_OFFSET(TeleportTargetFrontInAir, mFrontAngle_s, 0x1c);
        BOTW_CHECK_OFFSET(TeleportTargetFrontInAir, mHeightOffset_s, 0x20);
        BOTW_CHECK_OFFSET(TeleportTargetFrontInAir, mTerritoryArea_s, 0x24);
    }
};
BOTW_CHECK_SIZE(TeleportTargetFrontInAir, 0x28);

} // namespace uking::action
