// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class WaterSurfaceMove : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<be<f32>> mSpeed_d{};
    gptr<sead::Vector3f> mTargetPos_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(WaterSurfaceMove, mSpeed_d, 0x10);
        BOTW_CHECK_OFFSET(WaterSurfaceMove, mTargetPos_d, 0x14);
    }
};
BOTW_CHECK_SIZE(WaterSurfaceMove, 0x18);

} // namespace uking::action
