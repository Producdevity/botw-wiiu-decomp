// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class WaterUpDownMove : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    bool init_(sead::Heap* heap);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    u8 mStatePad[0x44]{};
    gptr<const be<f32>> mStartDepth_s{};
    gptr<const be<f32>> mTargetDepth_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(WaterUpDownMove, mStartDepth_s, 0x54);
        BOTW_CHECK_OFFSET(WaterUpDownMove, mTargetDepth_s, 0x58);
    }
};
BOTW_CHECK_SIZE(WaterUpDownMove, 0x5c);

} // namespace uking::action
