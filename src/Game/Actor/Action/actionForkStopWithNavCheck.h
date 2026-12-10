// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class ForkStopWithNavCheck : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<f32>> mPosReduceRatio_s{};
    gptr<const be<f32>> mRotReduceRatio_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ForkStopWithNavCheck, mPosReduceRatio_s, 0x10);
        BOTW_CHECK_OFFSET(ForkStopWithNavCheck, mRotReduceRatio_s, 0x14);
    }
};
BOTW_CHECK_SIZE(ForkStopWithNavCheck, 0x18);

} // namespace uking::action
