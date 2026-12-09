// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class ChuchuCommonDownTimer : public ksys::act::ai::Action {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void loadParams_();

  protected:
    u8 mStatePad[0x8]{};
    gptr<const be<s32>> mMinWaitFrame_s{};
    gptr<be<s32>> mChemicalChuchuCommonDownTime_a{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ChuchuCommonDownTimer, mMinWaitFrame_s, 0x18);
        BOTW_CHECK_OFFSET(ChuchuCommonDownTimer, mChemicalChuchuCommonDownTime_a, 0x1c);
    }
};
BOTW_CHECK_SIZE(ChuchuCommonDownTimer, 0x20);

} // namespace uking::action
