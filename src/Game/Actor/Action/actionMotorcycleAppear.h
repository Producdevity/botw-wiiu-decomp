// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class MotorcycleAppear : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void loadParams_();

  protected:
    gptr<const be<f32>> mHideFrames_s{};
    gptr<const be<f32>> mModelWarpEffectFrames_s{};
    gptr<const be<f32>> mEndFrames_s{};
    be<f32> mCounter{0.0f};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(MotorcycleAppear, mHideFrames_s, 0x10);
        BOTW_CHECK_OFFSET(MotorcycleAppear, mModelWarpEffectFrames_s, 0x14);
        BOTW_CHECK_OFFSET(MotorcycleAppear, mEndFrames_s, 0x18);
        BOTW_CHECK_OFFSET(MotorcycleAppear, mCounter, 0x1c);
    }
};
BOTW_CHECK_SIZE(MotorcycleAppear, 0x20);

} // namespace uking::action
