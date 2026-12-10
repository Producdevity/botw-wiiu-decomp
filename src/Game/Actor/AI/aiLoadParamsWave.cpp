// Dual-mode Wii U / native layout.
#include <bit>
#include <cmath>
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

void loadParams_AmbushableWeaponShoot_024cb8c4(ksys::act::ai::Ai* self) {
    self->getDynamicParam(&fieldAt<gptr<sead::Vector3f>>(self, 0x20u), "TargetPos");
}

void loadParams_AssassinMiddleDlcGrabAdapter_024ff83c(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x02918e68u, self);
    self->getDynamicParam(&fieldAt<gptr<ksys::act::BaseProcLink>>(self, 0x24u), "TargetActor");
}

void loadParams_BokoblinHoldArrow_0251aadc(ksys::act::ai::Ai* self) {
    self->getDynamicParam(&fieldAt<gptr<sead::Vector3f>>(self, 0x20u), "TargetPos");
}

void loadParams_CircleMoveInWater_02549124(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x025482bcu, self);
    self->getStaticParam(&fieldAt<gptr<const be<f32>>>(self, 0x8cu), "AllowMoveWaterDepth");
    self->getDynamicParam(&fieldAt<gptr<sead::Vector3f>>(self, 0x90u), "AllowMoveWaterDepth");
}

void loadParams_CliffCheckTargetDirSelect_0254abb0(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x0254a670u, self);
    self->getDynamicParam(&fieldAt<gptr<sead::Vector3f>>(self, 0x2cu), "TargetPos");
}

void loadParams_DynTargetStoneShootEnemyBattle_0258bdbc(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x02902538u, self);
    self->getDynamicParam(&fieldAt<gptr<ksys::act::BaseProcLink>>(self, 0x5cu), "TargetActor");
}

void loadParams_DynTgBreathAttackEnemyBattle_0258c458(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x0252e858u, self);
    self->getDynamicParam(&fieldAt<gptr<ksys::act::BaseProcLink>>(self, 0x60u), "TargetActor");
}

void loadParams_EnemyChemTargetAction_0259d6f8(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x025f81d8u, self);
    self->getDynamicParam(&fieldAt<gptr<ksys::act::BaseProcLink>>(self, 0x30u), "TargetActor");
}

void loadParams_EnemyFindBadStatusFriend_025a97a4(ksys::act::ai::Ai* self) {
    self->getDynamicParam(&fieldAt<gptr<ksys::act::BaseProcLink>>(self, 0x20u), "TargetActor");
}

void loadParams_EnemyHideShootingBattle_025b5b84(ksys::act::ai::Ai* self) {
    self->getDynamicParam(&fieldAt<gptr<sead::Vector3f>>(self, 0x20u), "TargetPos");
}

void loadParams_EnemyNoticeSound_025cf6b0(ksys::act::ai::Ai* self) {
    self->getDynamicParam(&fieldAt<gptr<sead::Vector3f>>(self, 0x20u), "TargetPos");
}

void loadParams_EnemyNoticeSoundWithUI_025d0e50(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x025cf6b0u, self);
    self->getDynamicParam(&fieldAt<gptr<ksys::act::BaseProcLink>>(self, 0x28u), "TargetActor");
}

void loadParams_EnemyTimelineAI_025fa1a0(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x03277204u, self);
    self->getDynamicParam(&fieldAt<gptr<sead::Vector3f>>(self, 0x24u), "CentralPos");
}

void loadParams_EnemyWaitViewItem_025ff1a4(ksys::act::ai::Ai* self) {
    self->getDynamicParam(&fieldAt<gptr<ksys::act::BaseProcLink>>(self, 0x20u), "TargetActor");
}

void loadParams_GanonStateChangeRoot_026469dc(ksys::act::ai::Ai* self) {
    self->getDynamicParam(&fieldAt<gptr<sead::Vector3f>>(self, 0x20u), "TargetPos");
}

void loadParams_GuardianMiniBeamToExplosives_0268771c(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x02684580u, self);
    self->getStaticParam(&fieldAt<gptr<const be<f32>>>(self, 0x1b0u), "ExplosivesAvoidDist");
    self->getDynamicParam(&fieldAt<gptr<ksys::act::BaseProcLink>>(self, 0x1b4u),
                          "ExplosivesAvoidDist");
}

void loadParams_GuardianMiniTargetOnScalffold_0269ef20(ksys::act::ai::Ai* self) {
    self->getDynamicParam(&fieldAt<gptr<sead::Vector3f>>(self, 0x28u), "TargetPos");
    self->getStaticParam(&fieldAt<gptr<const be<f32>>>(self, 0x20u), "FarDist");
    self->getStaticParam(&fieldAt<gptr<const be<f32>>>(self, 0x24u), "NearDist");
}

void loadParams_LandHumEnemyFindBaitWeapon_026f6b08(ksys::act::ai::Ai* self) {
    self->getDynamicParam(&fieldAt<gptr<ksys::act::BaseProcLink>>(self, 0x20u), "TargetWeapon");
}

void loadParams_LastBossRailWarpRoot_0271cf74(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x0271ba3cu, self);
    self->getDynamicParam(&fieldAt<gptr<be<s32>>>(self, 0x44u), "RailIndex");
}

void loadParams_MasquaradeSubTargetSelect_0275e22c(ksys::act::ai::Ai* self) {
    self->getDynamicParam(&fieldAt<gptr<ksys::act::BaseProcLink>>(self, 0x20u), "TargetActor");
}

void loadParams_NPCReturnRestPosRoot_027b5fb0(ksys::act::ai::Ai* self) {
    self->getDynamicParam(&fieldAt<gptr<sead::Vector3f>>(self, 0x20u), "TargetPos");
}

void loadParams_SandwormNavSearchWait_0288437c(ksys::act::ai::Ai* self) {
    self->getDynamicParam(&fieldAt<gptr<sead::Vector3f>>(self, 0x20u), "TargetPos");
}

void loadParams_SeqCloseDistTwoAction_0288f350(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x028986c0u, self);
    self->getStaticParam(&fieldAt<gptr<const be<s32>>>(self, 0x2cu), "WeaponIdx");
    self->getStaticParam(&fieldAt<gptr<const be<f32>>>(self, 0x30u), "CloseDist");
    self->getDynamicParam(&fieldAt<gptr<sead::Vector3f>>(self, 0x34u), "TargetPos");
}

void loadParams_SeqFirstPointTwo_02890578(ksys::act::ai::Ai* self) {
    self->getStaticParam(&fieldAt<gptr<const be<bool>>>(self, 0x20u), "IsFinishedByFailAction");
    self->getDynamicParam(&fieldAt<gptr<sead::Vector3f>>(self, 0x24u), "IsFinishedByFailAction");
}

void loadParams_SeqTargetTwoAction_02895bcc(ksys::act::ai::Ai* self) {
    self->getStaticParam(&fieldAt<gptr<const be<bool>>>(self, 0x20u), "IsFinishedByFailAction");
    self->getDynamicParam(&fieldAt<gptr<sead::Vector3f>>(self, 0x24u), "IsFinishedByFailAction");
}

void loadParams_SiteBossBlowOff_028ac290(ksys::act::ai::Ai* self) {
    self->getDynamicParam(&fieldAt<gptr<be<bool>>>(self, 0x20u), "IsPlayDamageAnm");
}

void loadParams_SiteBossSwordRailApproach_028e2b58(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x028dacacu, self);
    self->getDynamicParam(&fieldAt<gptr<be<bool>>>(self, 0x88u), "IsResetOldMoveIdx");
}

void loadParams_StalEnemyGrabShootOwnPart_028edc00(ksys::act::ai::Ai* self) {
    self->getDynamicParam(&fieldAt<gptr<sead::Vector3f>>(self, 0x20u), "TargetPos");
}

void loadParams_SunazarashiEscapeMove_02906f8c(ksys::act::ai::Ai* self) {
    self->getDynamicParam(&fieldAt<gptr<sead::Vector3f>>(self, 0x20u), "TargetPos");
}

void loadParams_TargetActorGrabAdapter_02918e68(ksys::act::ai::Ai* self) {
    self->getDynamicParam(&fieldAt<gptr<ksys::act::BaseProcLink>>(self, 0x20u), "TargetActor");
}

void loadParams_TargetIsEquipItemSelector_029237f4(ksys::act::ai::Ai* self) {
    self->getDynamicParam(&fieldAt<gptr<ksys::act::BaseProcLink>>(self, 0x20u), "TargetActor");
}

void loadParams_TargetPickedItem_029292c0(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x0255124cu, self);
    self->getDynamicParam(&fieldAt<gptr<sead::Vector3f>>(self, 0x88u), "TargetPos");
}

void loadParams_TargetPosDirLRSelect_0292af10(ksys::act::ai::Ai* self) {
    self->getStaticParam(&fieldAt<gptr<const be<bool>>>(self, 0x20u), "IsCheckEveryFrame");
    self->getDynamicParam(&fieldAt<gptr<sead::Vector3f>>(self, 0x24u), "IsCheckEveryFrame");
}

void loadParams_TargetPosOffsetFromMyPos_0292d640(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x027e0ac4u, self);
    self->getDynamicParam(&fieldAt<gptr<sead::Vector3f>>(self, 0x38u), "TargetPos");
}

void loadParams_TargetRepeat_02930f0c(ksys::act::ai::Ai* self) {
    self->getDynamicParam(&fieldAt<gptr<sead::Vector3f>>(self, 0x20u), "TargetPos");
}

void loadParams_ViewWaitWithInstDynActor_02963138(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x0295f99cu, self);
    self->getDynamicParam(&fieldAt<gptr<ksys::act::BaseProcLink>>(self, 0x3cu), "TargetActor");
}

void loadParams_WillBallAttackLevelSelect_02975048(ksys::act::ai::Ai* self) {
    self->getDynamicParam(&fieldAt<gptr<be<s32>>>(self, 0x20u), "Level");
}

void loadParams_WillBallFollowAttackWithDynAng_029769f4(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x02975fdcu, self);
    self->getDynamicParam(&fieldAt<gptr<sead::Vector3f>>(self, 0x54u), "Angle");
}

void loadParams_RideHorseAI_032dd154(ksys::act::ai::Ai* self) {
    self->getDynamicParam(&fieldAt<gptr<be<bool>>>(self, 0x20u), "HasToPlayRidingOnAS");
}
BOTW_EXPORT(0x024cb8c4, &loadParams_AmbushableWeaponShoot_024cb8c4);
BOTW_EXPORT(0x024ff83c, &loadParams_AssassinMiddleDlcGrabAdapter_024ff83c);
BOTW_EXPORT(0x0251aadc, &loadParams_BokoblinHoldArrow_0251aadc);
BOTW_EXPORT(0x02549124, &loadParams_CircleMoveInWater_02549124);
BOTW_EXPORT(0x0254abb0, &loadParams_CliffCheckTargetDirSelect_0254abb0);
BOTW_EXPORT(0x0258bdbc, &loadParams_DynTargetStoneShootEnemyBattle_0258bdbc);
BOTW_EXPORT(0x0258c458, &loadParams_DynTgBreathAttackEnemyBattle_0258c458);
BOTW_EXPORT(0x0259d6f8, &loadParams_EnemyChemTargetAction_0259d6f8);
BOTW_EXPORT(0x025a97a4, &loadParams_EnemyFindBadStatusFriend_025a97a4);
BOTW_EXPORT(0x025b5b84, &loadParams_EnemyHideShootingBattle_025b5b84);
BOTW_EXPORT(0x025cf6b0, &loadParams_EnemyNoticeSound_025cf6b0);
BOTW_EXPORT(0x025d0e50, &loadParams_EnemyNoticeSoundWithUI_025d0e50);
BOTW_EXPORT(0x025fa1a0, &loadParams_EnemyTimelineAI_025fa1a0);
BOTW_EXPORT(0x025ff1a4, &loadParams_EnemyWaitViewItem_025ff1a4);
BOTW_EXPORT(0x026469dc, &loadParams_GanonStateChangeRoot_026469dc);
BOTW_EXPORT(0x0268771c, &loadParams_GuardianMiniBeamToExplosives_0268771c);
BOTW_EXPORT(0x0269ef20, &loadParams_GuardianMiniTargetOnScalffold_0269ef20);
BOTW_EXPORT(0x026f6b08, &loadParams_LandHumEnemyFindBaitWeapon_026f6b08);
BOTW_EXPORT(0x0271cf74, &loadParams_LastBossRailWarpRoot_0271cf74);
BOTW_EXPORT(0x0275e22c, &loadParams_MasquaradeSubTargetSelect_0275e22c);
BOTW_EXPORT(0x027b5fb0, &loadParams_NPCReturnRestPosRoot_027b5fb0);
BOTW_EXPORT(0x0288437c, &loadParams_SandwormNavSearchWait_0288437c);
BOTW_EXPORT(0x0288f350, &loadParams_SeqCloseDistTwoAction_0288f350);
BOTW_EXPORT(0x02890578, &loadParams_SeqFirstPointTwo_02890578);
BOTW_EXPORT(0x02895bcc, &loadParams_SeqTargetTwoAction_02895bcc);
BOTW_EXPORT(0x028ac290, &loadParams_SiteBossBlowOff_028ac290);
BOTW_EXPORT(0x028e2b58, &loadParams_SiteBossSwordRailApproach_028e2b58);
BOTW_EXPORT(0x028edc00, &loadParams_StalEnemyGrabShootOwnPart_028edc00);
BOTW_EXPORT(0x02906f8c, &loadParams_SunazarashiEscapeMove_02906f8c);
BOTW_EXPORT(0x02918e68, &loadParams_TargetActorGrabAdapter_02918e68);
BOTW_EXPORT(0x029237f4, &loadParams_TargetIsEquipItemSelector_029237f4);
BOTW_EXPORT(0x029292c0, &loadParams_TargetPickedItem_029292c0);
BOTW_EXPORT(0x0292af10, &loadParams_TargetPosDirLRSelect_0292af10);
BOTW_EXPORT(0x0292d640, &loadParams_TargetPosOffsetFromMyPos_0292d640);
BOTW_EXPORT(0x02930f0c, &loadParams_TargetRepeat_02930f0c);
BOTW_EXPORT(0x02963138, &loadParams_ViewWaitWithInstDynActor_02963138);
BOTW_EXPORT(0x02975048, &loadParams_WillBallAttackLevelSelect_02975048);
BOTW_EXPORT(0x029769f4, &loadParams_WillBallFollowAttackWithDynAng_029769f4);
BOTW_EXPORT(0x032dd154, &loadParams_RideHorseAI_032dd154);

} // namespace uking::ai
