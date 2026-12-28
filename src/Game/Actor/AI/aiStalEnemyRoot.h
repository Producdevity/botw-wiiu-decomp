// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class StalEnemyRoot : public ksys::act::ai::Ai {
  public:
    static StalEnemyRoot* construct(StalEnemyRoot* self, const InitArg* arg);
    bool init_(sead::Heap* heap);
    void loadParams_();
    void calc_();

    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mStatePad[0x1c]{};
    gptr<const be<s32>> mDeadCount_s{};
    gptr<const be<f32>> mSearchFrame_s{};
    gptr<const be<f32>> mInWaterDepth_s{};
    gptr<const be<f32>> mOutOfWaterOffset_s{};
    gptr<const be<f32>> mDeadCheckFrame_s{};
    gptr<const be<f32>> mSpreadDist_s{};
    gptr<const be<f32>> mSmallSpreadDist_s{};
    gptr<const be<f32>> mSearchDistXZ_s{};
    gptr<const be<f32>> mSearchDistY_s{};
    gptr<const be<f32>> mFallHeight_s{};
    gptr<const be<bool>> mIsCreateStalPart_m{};
    gptr<be<bool>> mIsStopFallCheck_a{};
    gptr<void> mStalEnemyUnit_a{};
    BOTW_PAD(0x70, 0x104);
    sead::FixedSafeString<64> mHeadActorName{};
    sead::FixedSafeString<64> mLeftArmActorName{};
    BOTW_PAD(0x20c, 0x18);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(StalEnemyRoot, mDeadCount_s, 0x3c);
        BOTW_CHECK_OFFSET(StalEnemyRoot, mSearchFrame_s, 0x40);
        BOTW_CHECK_OFFSET(StalEnemyRoot, mInWaterDepth_s, 0x44);
        BOTW_CHECK_OFFSET(StalEnemyRoot, mOutOfWaterOffset_s, 0x48);
        BOTW_CHECK_OFFSET(StalEnemyRoot, mDeadCheckFrame_s, 0x4c);
        BOTW_CHECK_OFFSET(StalEnemyRoot, mSpreadDist_s, 0x50);
        BOTW_CHECK_OFFSET(StalEnemyRoot, mSmallSpreadDist_s, 0x54);
        BOTW_CHECK_OFFSET(StalEnemyRoot, mSearchDistXZ_s, 0x58);
        BOTW_CHECK_OFFSET(StalEnemyRoot, mSearchDistY_s, 0x5c);
        BOTW_CHECK_OFFSET(StalEnemyRoot, mFallHeight_s, 0x60);
        BOTW_CHECK_OFFSET(StalEnemyRoot, mIsCreateStalPart_m, 0x64);
        BOTW_CHECK_OFFSET(StalEnemyRoot, mIsStopFallCheck_a, 0x68);
        BOTW_CHECK_OFFSET(StalEnemyRoot, mStalEnemyUnit_a, 0x6c);
        BOTW_CHECK_OFFSET(StalEnemyRoot, mHeadActorName, 0x174);
        BOTW_CHECK_OFFSET(StalEnemyRoot, mLeftArmActorName, 0x1c0);
    }
};
BOTW_CHECK_SIZE(StalEnemyRoot, 0x224);

} // namespace uking::ai
