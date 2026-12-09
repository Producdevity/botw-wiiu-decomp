// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class WaterFloatImmobile : public ksys::act::ai::Action {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    void loadParams_();

  protected:
    u8 mStatePad[0x24]{};
    gptr<const be<f32>> mPosReduceRatio_s{};
    gptr<const be<f32>> mAngleReduceRatio_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(WaterFloatImmobile, mPosReduceRatio_s, 0x34);
        BOTW_CHECK_OFFSET(WaterFloatImmobile, mAngleReduceRatio_s, 0x38);
    }
};
BOTW_CHECK_SIZE(WaterFloatImmobile, 0x3c);

} // namespace uking::action
