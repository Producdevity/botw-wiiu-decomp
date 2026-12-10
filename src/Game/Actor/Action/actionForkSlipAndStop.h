// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class ForkSlipAndStop : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void leave_();
    void loadParams_();

  protected:
    gptr<const be<f32>> mPosReduceRatioForSlip_s{};
    gptr<const be<f32>> mAngReduceRatioForSlip_s{};
    gptr<const be<f32>> mPosReduceRatio_s{};
    gptr<const be<f32>> mAngReduceRatio_s{};
    gptr<const be<bool>> mUseLineCheck_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ForkSlipAndStop, mPosReduceRatioForSlip_s, 0x10);
        BOTW_CHECK_OFFSET(ForkSlipAndStop, mAngReduceRatioForSlip_s, 0x14);
        BOTW_CHECK_OFFSET(ForkSlipAndStop, mPosReduceRatio_s, 0x18);
        BOTW_CHECK_OFFSET(ForkSlipAndStop, mAngReduceRatio_s, 0x1c);
        BOTW_CHECK_OFFSET(ForkSlipAndStop, mUseLineCheck_s, 0x20);
    }
};
BOTW_CHECK_SIZE(ForkSlipAndStop, 0x24);

} // namespace uking::action
