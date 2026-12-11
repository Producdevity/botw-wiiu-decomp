// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class ForkWaitGroundHit : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    bool isFinished();
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<f32>> mInWaterDepth_s{};
    gptr<const be<bool>> mIsChangeable_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ForkWaitGroundHit, mInWaterDepth_s, 0x10);
        BOTW_CHECK_OFFSET(ForkWaitGroundHit, mIsChangeable_s, 0x14);
    }
};
BOTW_CHECK_SIZE(ForkWaitGroundHit, 0x18);

} // namespace uking::action
