// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class FixableLiftable : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    bool init_(sead::Heap* heap);
    void leave_();
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mStatePad[0x60]{};
    gptr<const be<f32>> mCancelFixedScale_s{};
    gptr<const be<bool>> mIsFixedPlace_m{};
    be<f32> mFixedScale{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(FixableLiftable, mCancelFixedScale_s, 0x80);
        BOTW_CHECK_OFFSET(FixableLiftable, mIsFixedPlace_m, 0x84);
        BOTW_CHECK_OFFSET(FixableLiftable, mFixedScale, 0x88);
    }
};
BOTW_CHECK_SIZE(FixableLiftable, 0x8c);

} // namespace uking::ai
