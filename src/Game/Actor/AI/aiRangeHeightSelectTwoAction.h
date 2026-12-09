// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class RangeHeightSelectTwoAction : public ksys::act::ai::Action {
  public:
    void loadParams_();

    bool init_(sead::Heap* heap);
    void leave_();

  protected:
    u8 mStatePad[0x2c]{};
    gptr<const be<f32>> mMaxY_s{};
    gptr<const be<f32>> mMinY_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(RangeHeightSelectTwoAction, mMaxY_s, 0x3c);
        BOTW_CHECK_OFFSET(RangeHeightSelectTwoAction, mMinY_s, 0x40);
    }
};
BOTW_CHECK_SIZE(RangeHeightSelectTwoAction, 0x44);

} // namespace uking::ai
