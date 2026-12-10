// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class TornadoMove : public ksys::act::ai::Action {
  public:
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void loadParams_();

  protected:
    gptr<const be<f32>> mMaxAmplitude_s{};
    gptr<const be<f32>> mMinAmplitude_s{};
    gptr<const be<f32>> mMaxSpeed_s{};
    gptr<const be<f32>> mAmplitudeAddRate_s{};
    gptr<const be<f32>> mDeleteTimer_s{};
    gptr<const be<f32>> mFrequency_s{};
    gptr<const be<f32>> mIgnoreHitFrame_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(TornadoMove, mMaxAmplitude_s, 0x10);
        BOTW_CHECK_OFFSET(TornadoMove, mMinAmplitude_s, 0x14);
        BOTW_CHECK_OFFSET(TornadoMove, mMaxSpeed_s, 0x18);
        BOTW_CHECK_OFFSET(TornadoMove, mAmplitudeAddRate_s, 0x1c);
        BOTW_CHECK_OFFSET(TornadoMove, mDeleteTimer_s, 0x20);
        BOTW_CHECK_OFFSET(TornadoMove, mFrequency_s, 0x24);
        BOTW_CHECK_OFFSET(TornadoMove, mIgnoreHitFrame_s, 0x28);
    }
};
BOTW_CHECK_SIZE(TornadoMove, 0x2c);

} // namespace uking::action
