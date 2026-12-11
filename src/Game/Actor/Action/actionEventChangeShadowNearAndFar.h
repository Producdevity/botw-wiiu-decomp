// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class EventChangeShadowNearAndFar : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<be<f32>> mManualNearValue_d{};
    gptr<be<f32>> mManualFarValue_d{};
    gptr<be<bool>> mIsNearSetManual_d{};
    gptr<be<bool>> mIsFarSetManual_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(EventChangeShadowNearAndFar, mManualNearValue_d, 0x10);
        BOTW_CHECK_OFFSET(EventChangeShadowNearAndFar, mManualFarValue_d, 0x14);
        BOTW_CHECK_OFFSET(EventChangeShadowNearAndFar, mIsNearSetManual_d, 0x18);
        BOTW_CHECK_OFFSET(EventChangeShadowNearAndFar, mIsFarSetManual_d, 0x1c);
    }
};
BOTW_CHECK_SIZE(EventChangeShadowNearAndFar, 0x20);

} // namespace uking::action
