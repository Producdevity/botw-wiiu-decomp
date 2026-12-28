// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class RemainsFireDroneRailMove : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<f32>> mNearDistance_s{};
    gptr<sead::Vector3f> mTargetPos_d{};
    gptr<be<f32>> mTargetSpeed_a{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(RemainsFireDroneRailMove, mNearDistance_s, 0x10);
        BOTW_CHECK_OFFSET(RemainsFireDroneRailMove, mTargetPos_d, 0x14);
        BOTW_CHECK_OFFSET(RemainsFireDroneRailMove, mTargetSpeed_a, 0x18);
    }
};
BOTW_CHECK_SIZE(RemainsFireDroneRailMove, 0x1c);

} // namespace uking::action
