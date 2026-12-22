// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class BreathEnemyRangeKeepMove : public ksys::act::ai::Ai {
  public:
    static void destroy(BreathEnemyRangeKeepMove* self, u32 flags);
    void loadParams_();
    bool handleMessage_(const ksys::Message& msg);

    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mStatePad[0x84]{};
    gptr<const be<s32>> mEnlargeTime_s{};
    gptr<const be<f32>> mAttackRatio_s{};
    gptr<const be<f32>> mBreathSize_s{};
    sead::SafeString mBreathName_s{};
    sead::SafeString mBaseNode_s{};
    gptr<const be<s32>> mLoopTime_s{};
    gptr<const be<f32>> mBreathEndDist_s{};
    gptr<const be<s32>> mBreathMinTime_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(BreathEnemyRangeKeepMove, mEnlargeTime_s, 0xa4);
        BOTW_CHECK_OFFSET(BreathEnemyRangeKeepMove, mAttackRatio_s, 0xa8);
        BOTW_CHECK_OFFSET(BreathEnemyRangeKeepMove, mBreathSize_s, 0xac);
        BOTW_CHECK_OFFSET(BreathEnemyRangeKeepMove, mBreathName_s, 0xb0);
        BOTW_CHECK_OFFSET(BreathEnemyRangeKeepMove, mBaseNode_s, 0xb8);
        BOTW_CHECK_OFFSET(BreathEnemyRangeKeepMove, mLoopTime_s, 0xc0);
        BOTW_CHECK_OFFSET(BreathEnemyRangeKeepMove, mBreathEndDist_s, 0xc4);
        BOTW_CHECK_OFFSET(BreathEnemyRangeKeepMove, mBreathMinTime_s, 0xc8);
    }
};
BOTW_CHECK_SIZE(BreathEnemyRangeKeepMove, 0xcc);

} // namespace uking::ai
