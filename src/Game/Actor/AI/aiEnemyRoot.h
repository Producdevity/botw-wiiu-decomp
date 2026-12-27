// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class EnemyRoot : public ksys::act::ai::Ai {
  public:
    static EnemyRoot* construct(EnemyRoot* self, const InitArg* arg);
    void loadParams_();
    void calc_();

    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mStatePad[0x4]{};
    gptr<const be<f32>> mInWaterDepth_s{};
    gptr<const be<f32>> mOutOfWaterOffset_s{};
    gptr<const be<f32>> mSpreadDist_s{};
    gptr<const be<f32>> mSmallSpreadDist_s{};
    gptr<const be<bool>> mIgnoreHell_s{};
    sead::SafeString mFortressTag_s{};
    gptr<const be<bool>> mIsNearCreate_m{};
    sead::SafeString mEquipItem1_m{};
    sead::SafeString mEquipItem2_m{};
    sead::SafeString mEquipItem3_m{};
    sead::SafeString mEquipItem4_m{};
    sead::SafeString mRideHorseName_m{};
    gptr<be<s32>> mCreateDeadConditionType_a{};
    gptr<be<s32>> mForceSealSilentKillCount_a{};
    gptr<be<bool>> mIsTrgChangeUnderWaterState_a{};
    BOTW_PAD(0x78, 0xb8);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(EnemyRoot, mInWaterDepth_s, 0x24);
        BOTW_CHECK_OFFSET(EnemyRoot, mOutOfWaterOffset_s, 0x28);
        BOTW_CHECK_OFFSET(EnemyRoot, mSpreadDist_s, 0x2c);
        BOTW_CHECK_OFFSET(EnemyRoot, mSmallSpreadDist_s, 0x30);
        BOTW_CHECK_OFFSET(EnemyRoot, mIgnoreHell_s, 0x34);
        BOTW_CHECK_OFFSET(EnemyRoot, mFortressTag_s, 0x38);
        BOTW_CHECK_OFFSET(EnemyRoot, mIsNearCreate_m, 0x40);
        BOTW_CHECK_OFFSET(EnemyRoot, mEquipItem1_m, 0x44);
        BOTW_CHECK_OFFSET(EnemyRoot, mEquipItem2_m, 0x4c);
        BOTW_CHECK_OFFSET(EnemyRoot, mEquipItem3_m, 0x54);
        BOTW_CHECK_OFFSET(EnemyRoot, mEquipItem4_m, 0x5c);
        BOTW_CHECK_OFFSET(EnemyRoot, mRideHorseName_m, 0x64);
        BOTW_CHECK_OFFSET(EnemyRoot, mCreateDeadConditionType_a, 0x6c);
        BOTW_CHECK_OFFSET(EnemyRoot, mForceSealSilentKillCount_a, 0x70);
        BOTW_CHECK_OFFSET(EnemyRoot, mIsTrgChangeUnderWaterState_a, 0x74);
    }
};
BOTW_CHECK_SIZE(EnemyRoot, 0x130);

} // namespace uking::ai
