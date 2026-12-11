// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class EventSetRainSplashRatio : public ksys::act::ai::Action {
  public:
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    void loadParams_();

  protected:
    gptr<be<f32>> mRainSplashRatio_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(EventSetRainSplashRatio, mRainSplashRatio_d, 0x10);
    }
};
BOTW_CHECK_SIZE(EventSetRainSplashRatio, 0x14);

} // namespace uking::action
