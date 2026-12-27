// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class WeakPointRoot : public ksys::act::ai::Ai {
  public:
    static WeakPointRoot* construct(WeakPointRoot* self, const InitArg* arg);
    bool init_(sead::Heap* heap);
    void leave_();
    void loadParams_();
    void calc_();
    bool handleMessage_(const ksys::Message* message);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<s32>> mOwnerDamage_s{};
    gptr<const be<bool>> mIsBreakable_s{};
    gptr<const be<bool>> mIsSyncDamage_s{};
    gptr<const be<bool>> mIsShowCriticalEffect_s{};
    gptr<const be<bool>> mIsNoReaction_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(WeakPointRoot, mOwnerDamage_s, 0x20);
        BOTW_CHECK_OFFSET(WeakPointRoot, mIsBreakable_s, 0x24);
        BOTW_CHECK_OFFSET(WeakPointRoot, mIsSyncDamage_s, 0x28);
        BOTW_CHECK_OFFSET(WeakPointRoot, mIsShowCriticalEffect_s, 0x2c);
        BOTW_CHECK_OFFSET(WeakPointRoot, mIsNoReaction_s, 0x30);
    }
};
BOTW_CHECK_SIZE(WeakPointRoot, 0x34);

} // namespace uking::ai
