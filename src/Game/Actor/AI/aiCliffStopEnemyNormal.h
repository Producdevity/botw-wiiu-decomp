// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class CliffStopEnemyNormal : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void calc_();
    void leave_();
    void loadParams_();

  protected:
    gptr<const be<s32>> mNoticeSoundTime_s{};
    gptr<const be<f32>> mOffsetHand_s{};
    gptr<const be<f32>> mOffsetTail_s{};
    gptr<const be<f32>> mOffsetHandRotBase_s{};
    gptr<be<s32>> mMimicryMaterial_a{};
    gptr<be<bool>> mIsStartResetMimicry_a{};
    gptr<be<bool>> mIsCliffFreeze_a{};
    u8 mPad3C[0x14]{};
    u8 mSub50[0x74]{};
    u8 mSubC4[0x74]{};
    u8 mPad138[0x08]{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(CliffStopEnemyNormal, mNoticeSoundTime_s, 0x20);
        BOTW_CHECK_OFFSET(CliffStopEnemyNormal, mOffsetHand_s, 0x24);
        BOTW_CHECK_OFFSET(CliffStopEnemyNormal, mOffsetTail_s, 0x28);
        BOTW_CHECK_OFFSET(CliffStopEnemyNormal, mOffsetHandRotBase_s, 0x2c);
        BOTW_CHECK_OFFSET(CliffStopEnemyNormal, mMimicryMaterial_a, 0x30);
        BOTW_CHECK_OFFSET(CliffStopEnemyNormal, mIsStartResetMimicry_a, 0x34);
        BOTW_CHECK_OFFSET(CliffStopEnemyNormal, mIsCliffFreeze_a, 0x38);
        BOTW_CHECK_OFFSET(CliffStopEnemyNormal, mSub50, 0x50);
        BOTW_CHECK_OFFSET(CliffStopEnemyNormal, mSubC4, 0xc4);
    }
};
BOTW_CHECK_SIZE(CliffStopEnemyNormal, 0x140);

} // namespace uking::ai
