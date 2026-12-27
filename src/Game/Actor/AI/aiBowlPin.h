// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class BowlPin : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void calc_();
    void leave_();
    void loadParams_();

  protected:
    gptr<const be<f32>> mDegree_s{};
    u8 mStateFlags{};
    BOTW_PAD(0x25, 0x03);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(BowlPin, mDegree_s, 0x20);
        BOTW_CHECK_OFFSET(BowlPin, mStateFlags, 0x24);
    }
};
BOTW_CHECK_SIZE(BowlPin, 0x28);

} // namespace uking::ai
