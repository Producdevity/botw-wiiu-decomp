// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class RangeCheckSeqTwoAction : public ksys::act::ai::Action {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void leave_();
    void loadParams_();

  protected:
    u8 mStatePad[0x18]{};
    gptr<const be<f32>> mRange_s{};
    gptr<const be<bool>> mCheckFar_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(RangeCheckSeqTwoAction, mRange_s, 0x28);
        BOTW_CHECK_OFFSET(RangeCheckSeqTwoAction, mCheckFar_s, 0x2c);
    }
};
BOTW_CHECK_SIZE(RangeCheckSeqTwoAction, 0x30);

} // namespace uking::ai
