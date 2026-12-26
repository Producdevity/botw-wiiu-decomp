// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"
#include "Game/Actor/Action/ganonBeastWeakPoint.h"
#include "Game/Actor/linkHandle.h"

namespace uking::action {

class ForkGanonBeastWeakPointCheck : public ksys::act::ai::Action {
  public:
    static ForkGanonBeastWeakPointCheck* construct(ForkGanonBeastWeakPointCheck* self,
                                                   const InitArg* arg);
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<const be<s32>> mASSlot_s{};
    gptr<const be<s32>> mLastWeakSlowEndSafeTime_s{};
    gptr<const be<f32>> mLastWeakCounter_s{};
    gptr<be<s32>> mLastDamageWeakPointIdx_a{};
    gptr<be<bool>> mIsWeakPointAppearMode_a{};
    gptr<void> mWeakPointActiveFlag_a{};
    gptr<void> mWeakPointAliveFlag_a{};
    gptr<void> mGanonBeastWeakPointXLinkHandle_a{};
    gptr<void> mWeakPointCounter_a{};
    WeakPointValue<be<u32>> mAliveFlag{};
    WeakPointValue<be<u32>> mActiveFlag{};
    WeakPointValue<WeakPointEffects> mEffects{};
    WeakPointValue<be<f32>> mCounter{};
    u8 mPada0[0x68]{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ForkGanonBeastWeakPointCheck, mASSlot_s, 0x10);
        BOTW_CHECK_OFFSET(ForkGanonBeastWeakPointCheck, mLastWeakSlowEndSafeTime_s, 0x14);
        BOTW_CHECK_OFFSET(ForkGanonBeastWeakPointCheck, mLastWeakCounter_s, 0x18);
        BOTW_CHECK_OFFSET(ForkGanonBeastWeakPointCheck, mLastDamageWeakPointIdx_a, 0x1c);
        BOTW_CHECK_OFFSET(ForkGanonBeastWeakPointCheck, mIsWeakPointAppearMode_a, 0x20);
        BOTW_CHECK_OFFSET(ForkGanonBeastWeakPointCheck, mWeakPointActiveFlag_a, 0x24);
        BOTW_CHECK_OFFSET(ForkGanonBeastWeakPointCheck, mWeakPointAliveFlag_a, 0x28);
        BOTW_CHECK_OFFSET(ForkGanonBeastWeakPointCheck, mGanonBeastWeakPointXLinkHandle_a, 0x2c);
        BOTW_CHECK_OFFSET(ForkGanonBeastWeakPointCheck, mWeakPointCounter_a, 0x30);
        BOTW_CHECK_OFFSET(ForkGanonBeastWeakPointCheck, mAliveFlag, 0x34);
        BOTW_CHECK_OFFSET(ForkGanonBeastWeakPointCheck, mActiveFlag, 0x3c);
        BOTW_CHECK_OFFSET(ForkGanonBeastWeakPointCheck, mEffects, 0x44);
        BOTW_CHECK_OFFSET(ForkGanonBeastWeakPointCheck, mCounter, 0x98);
    }
};
BOTW_CHECK_SIZE(ForkGanonBeastWeakPointCheck, 0x108);

} // namespace uking::action
