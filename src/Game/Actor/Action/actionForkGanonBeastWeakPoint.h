// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class ForkGanonBeastWeakPoint : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    u8 mStatePad[0x8]{};
    gptr<const be<s32>> mTargetSlotIdx_s{};
    gptr<be<bool>> mIsWeakPointAppearMode_a{};
    gptr<void> mWeakPointActiveFlag_a{};
    gptr<void> mWeakPointAliveFlag_a{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ForkGanonBeastWeakPoint, mTargetSlotIdx_s, 0x18);
        BOTW_CHECK_OFFSET(ForkGanonBeastWeakPoint, mIsWeakPointAppearMode_a, 0x1c);
        BOTW_CHECK_OFFSET(ForkGanonBeastWeakPoint, mWeakPointActiveFlag_a, 0x20);
        BOTW_CHECK_OFFSET(ForkGanonBeastWeakPoint, mWeakPointAliveFlag_a, 0x24);
    }
};
BOTW_CHECK_SIZE(ForkGanonBeastWeakPoint, 0x28);

} // namespace uking::action
