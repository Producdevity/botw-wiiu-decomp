// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class WolfLinkNormalRoot : public ksys::act::ai::Ai {
  public:
    static WolfLinkNormalRoot* construct(WolfLinkNormalRoot* self, const InitArg* arg);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void loadParams_();

  protected:
    gptr<const be<f32>> mShiekSensorLeadDistance_s{};
    gptr<const be<f32>> mShiekSensorGoalTolerance_s{};
    gptr<const be<f32>> mShiekSensorTargetFowardOffset_s{};
    gptr<const be<f32>> mBattleAggressionRange_s{};
    gptr<const be<f32>> mHowlAtEnemyRange_s{};
    gptr<const be<f32>> mUtilityWantsToHunt_s{};
    gptr<const be<f32>> mWarpToPlayerDistance_s{};
    gptr<ksys::act::Actor> mWolfActor{};
    gptr<void> mWolfParamObj{};
    gptr<void> mAwareness{};
    BOTW_PAD(0x48, 0xe4);
    u8 mField12c{};
    u8 mField12d{};
    BOTW_PAD(0x12e, 0x12);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(WolfLinkNormalRoot, mShiekSensorLeadDistance_s, 0x20);
        BOTW_CHECK_OFFSET(WolfLinkNormalRoot, mShiekSensorGoalTolerance_s, 0x24);
        BOTW_CHECK_OFFSET(WolfLinkNormalRoot, mShiekSensorTargetFowardOffset_s, 0x28);
        BOTW_CHECK_OFFSET(WolfLinkNormalRoot, mBattleAggressionRange_s, 0x2c);
        BOTW_CHECK_OFFSET(WolfLinkNormalRoot, mHowlAtEnemyRange_s, 0x30);
        BOTW_CHECK_OFFSET(WolfLinkNormalRoot, mUtilityWantsToHunt_s, 0x34);
        BOTW_CHECK_OFFSET(WolfLinkNormalRoot, mWarpToPlayerDistance_s, 0x38);
        BOTW_CHECK_OFFSET(WolfLinkNormalRoot, mWolfActor, 0x3c);
        BOTW_CHECK_OFFSET(WolfLinkNormalRoot, mWolfParamObj, 0x40);
        BOTW_CHECK_OFFSET(WolfLinkNormalRoot, mAwareness, 0x44);
        BOTW_CHECK_OFFSET(WolfLinkNormalRoot, mField12c, 0x12c);
        BOTW_CHECK_OFFSET(WolfLinkNormalRoot, mField12d, 0x12d);
    }
};
BOTW_CHECK_SIZE(WolfLinkNormalRoot, 0x140);

} // namespace uking::ai
