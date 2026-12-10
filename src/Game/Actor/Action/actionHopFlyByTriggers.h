// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class HopFlyByTriggers : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void loadParams_();

  protected:
    gptr<const be<f32>> mXZSpeedMax_s{};
    gptr<const be<f32>> mHopAccRatio_s{};
    sead::SafeString mASName_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(HopFlyByTriggers, mXZSpeedMax_s, 0x10);
        BOTW_CHECK_OFFSET(HopFlyByTriggers, mHopAccRatio_s, 0x14);
        BOTW_CHECK_OFFSET(HopFlyByTriggers, mASName_s, 0x18);
    }
};
BOTW_CHECK_SIZE(HopFlyByTriggers, 0x20);

} // namespace uking::action
