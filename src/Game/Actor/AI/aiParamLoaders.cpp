// Dual-mode Wii U / native layout.
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

inline void loadParamAt(ksys::act::ai::ActionBase* self, u32 fn_addr, u32 offset, const char* key) {
    self->callParamLookup(reinterpret_cast<u8*>(self) + offset, fn_addr, key);
}

void loadParams_AddBasicLinkOn(ksys::act::ai::ActionBase* self) {
    loadParamAt(self, 0x030e9d18u, 0x20u, "OnlyOne");
    loadParamAt(self, 0x030e9d18u, 0x24u, "IsBroadCastOnlyOne");
}

void loadParams_AddDemoCall(ksys::act::ai::ActionBase* self) {
    loadParamAt(self, 0x030e9d18u, 0x20u, "OnlyOne");
    loadParamAt(self, 0x030e9d18u, 0x24u, "IsBroadCastOnlyOne");
    loadParamAt(self, 0x030e9aa8u, 0x28u, "EntryPoint");
    loadParamAt(self, 0x030e9aa8u, 0x30u, "DemoName");
}

void loadParams_AirOctaBoardBurn(ksys::act::ai::ActionBase* self) {
    botw::abi::call<void>(0x028986c0u, self);
    loadParamAt(self, 0x030ea284u, 0x2cu, "AirOctaDataMgr");
}

void loadParams_AirOctaReaction(ksys::act::ai::ActionBase* self) {
    botw::abi::call<void>(0x025a1c34u, self);
    loadParamAt(self, 0x030ea284u, 0x3cu, "AirOctaDataMgr");
}

void loadParams_AirOctaRoot(ksys::act::ai::ActionBase* self) {
    loadParamAt(self, 0x030ea284u, 0x20u, "AirOctaDataMgr");
}

void loadParams_AnchorRangeSelectTwoAction(ksys::act::ai::ActionBase* self) {
    botw::abi::call<void>(0x02851b98u, self);
    loadParamAt(self, 0x030e9be0u, 0x3cu, "FarDist");
    loadParamAt(self, 0x030e9aa8u, 0x40u, "AnchorName");
}

void loadParams_AncientNecklaceBall(ksys::act::ai::ActionBase* self) {
    botw::abi::call<void>(0x027e9034u, self);
    loadParamAt(self, 0x030e9be0u, 0x9cu, "LandNoiseLevel");
    loadParamAt(self, 0x030e9ff4u, 0xa0u, "GrabNodeIndex");
    loadParamAt(self, 0x030e9facu, 0xa4u, "GiantNecklaceActiveSaveFlag");
}

void loadParams_AnimalTimelineAI(ksys::act::ai::ActionBase* self) {
    botw::abi::call<void>(0x03277204u, self);
    loadParamAt(self, 0x030ea11cu, 0x24u, "DomesticAnimalRailName");
}

void loadParams_AppearFromTargetFrontAfterChase(ksys::act::ai::ActionBase* self) {
    botw::abi::call<void>(0x024e1284u, self);
    loadParamAt(self, 0x030e9be0u, 0x50u, "AppearDist");
}

void loadParams_AroundEnemyCheckSelect(ksys::act::ai::ActionBase* self) {
    loadParamAt(self, 0x030e9be0u, 0x20u, "CheckDist");
}

void loadParams_AssassinBattleMove(ksys::act::ai::ActionBase* self) {
    botw::abi::call<void>(0x025daeccu, self);
    loadParamAt(self, 0x030e9be0u, 0xa4u, "WarpDist");
}

void loadParams_AssassinBossEscapeFromTarget(ksys::act::ai::ActionBase* self) {
    botw::abi::call<void>(0x028a340cu, self);
    loadParamAt(self, 0x030e9aa8u, 0x40u, "AnchorName");
    loadParamAt(self, 0x030e9be0u, 0x3cu, "CheckDist");
}

void loadParams_AssassinMiddleAzitoRootAccept(ksys::act::ai::ActionBase* self) {
    botw::abi::call<void>(0x02500a94u, self);
    loadParamAt(self, 0x030e9aa8u, 0x22cu, "EntryPoint");
    loadParamAt(self, 0x030e9aa8u, 0x234u, "DemoName");
}

void loadParams_AttackHitCheck(ksys::act::ai::ActionBase* self) {
    loadParamAt(self, 0x030e9b44u, 0x20u, "AtkType");
}

void loadParams_BalloonPlantNormal(ksys::act::ai::ActionBase* self) {
    loadParamAt(self, 0x030e9be0u, 0x20u, "RopeLength");
    loadParamAt(self, 0x030e9aa8u, 0x24u, "RopeActorName");
}

void loadParams_BarrelBomb(ksys::act::ai::ActionBase* self) {
    loadParamAt(self, 0x030ea0ccu, 0x80u, "IsFixedPlace");
}

void loadParams_BeamExplodeEitherHit(ksys::act::ai::ActionBase* self) {
    botw::abi::call<void>(0x0250c8b8u, self);
    loadParamAt(self, 0x030ea23cu, 0x30u, "IsReflectThrownBullet");
}

void loadParams_BeamosCarried(ksys::act::ai::ActionBase* self) {
    botw::abi::call<void>(0x024bdc70u, self);
    loadParamAt(self, 0x030ea284u, 0xf4u, "BeamActorLink");
}

void loadParams_BirdDead(ksys::act::ai::ActionBase* self) {
    loadParamAt(self, 0x030e9be0u, 0x20u, "GravityScale");
}

void loadParams_CapturedActorReactionChemical(ksys::act::ai::ActionBase* self) {
    loadParamAt(self, 0x030e9d18u, 0x20u, "OnEnterOnly");
}

void loadParams_ChangeWindTagRoot(ksys::act::ai::ActionBase* self) {
    loadParamAt(self, 0x030e9ff4u, 0x20u, "Direction");
    loadParamAt(self, 0x030ea03cu, 0x24u, "WindSpeed");
}

void loadParams_ChildHaveSelect(ksys::act::ai::ActionBase* self) {
    loadParamAt(self, 0x030e9d18u, 0x20u, "IsCheckEveryFrame");
}

void loadParams_ChmVolRateCheck(ksys::act::ai::ActionBase* self) {
    loadParamAt(self, 0x030e9be0u, 0x20u, "VolTh");
    loadParamAt(self, 0x030e9be0u, 0x24u, "DebugScale");
    loadParamAt(self, 0x030e9d18u, 0x28u, "DebugDraw");
    loadParamAt(self, 0x030e9d18u, 0x2cu, "IsInvalidBreakJudge");
    loadParamAt(self, 0x030e9ff4u, 0x30u, "FreezeTarget");
    loadParamAt(self, 0x030ea03cu, 0x34u, "IceBreakScale");
}

void loadParams_ChmVolRateCheckBlankOk(ksys::act::ai::ActionBase* self) {
    loadParamAt(self, 0x030e9be0u, 0x20u, "VolTh");
    loadParamAt(self, 0x030e9be0u, 0x24u, "DebugScale");
    loadParamAt(self, 0x030e9d18u, 0x28u, "DebugDraw");
    loadParamAt(self, 0x030e9d18u, 0x2cu, "IsInvalidBreakJudge");
    loadParamAt(self, 0x030e9ff4u, 0x30u, "FreezeTarget");
    loadParamAt(self, 0x030ea03cu, 0x34u, "IceBreakScale");
}

void loadParams_ChuchuNavMoveTarget(ksys::act::ai::ActionBase* self) {
    botw::abi::call<void>(0x02780ac4u, self);
    loadParamAt(self, 0x030e9b44u, 0x26cu, "WallHitTime");
}

void loadParams_CliffCheckSelect(ksys::act::ai::ActionBase* self) {
    loadParamAt(self, 0x030e9be0u, 0x20u, "CheckDist");
    loadParamAt(self, 0x030e9be0u, 0x24u, "CheckAngle");
    loadParamAt(self, 0x030e9d18u, 0x28u, "IsSelectFirstTime");
}

void loadParams_CookPotRoot(ksys::act::ai::ActionBase* self) {
    loadParamAt(self, 0x030ea0ccu, 0x20u, "InitBurnState");
    loadParamAt(self, 0x030ea284u, 0x24u, "CurrentCookResultHolder");
}

void loadParams_CountSelect(ksys::act::ai::ActionBase* self) {
    loadParamAt(self, 0x030e9b44u, 0x20u, "Counter");
}

void loadParams_CreateCarryActor(ksys::act::ai::ActionBase* self) {
    botw::abi::call<void>(0x02558070u, self);
    loadParamAt(self, 0x030e9facu, 0x38u, "CarryActorName");
}

void loadParams_CreateOnFaceSelect(ksys::act::ai::ActionBase* self) {
    loadParamAt(self, 0x030ea0ccu, 0x20u, "IsCreateOnFace");
}

void loadParams_DamageTypeSelect(ksys::act::ai::ActionBase* self) {
    loadParamAt(self, 0x030e9b44u, 0x20u, "DamageType");
}

void loadParams_DgnObj_DLC_DungeonRotateTag(ksys::act::ai::ActionBase* self) {
    loadParamAt(self, 0x030ea03cu, 0x20u, "GearRatio");
    loadParamAt(self, 0x030ea0ccu, 0x24u, "RegistFromBeginning");
    loadParamAt(self, 0x030ea1acu, 0x28u, "RotationOffset");
}

void loadParams_DisplaySelect(ksys::act::ai::ActionBase* self) {
    loadParamAt(self, 0x030e9be0u, 0x20u, "Radius");
    loadParamAt(self, 0x030e9d18u, 0x24u, "IsCheckEveryFrame");
}

void loadParams_DungeonRemainsFire(ksys::act::ai::ActionBase* self) {
    loadParamAt(self, 0x030e9aa8u, 0x20u, "RailName");
}

void loadParams_DungeonRotateTag3D(ksys::act::ai::ActionBase* self) {
    loadParamAt(self, 0x030e9be0u, 0x20u, "TargetRad");
    loadParamAt(self, 0x030e9ff4u, 0x24u, "CameraPattern");
    loadParamAt(self, 0x030e9ff4u, 0x28u, "RemainsPartType");
    loadParamAt(self, 0x030ea03cu, 0x2cu, "TiltAngularSpeed");
    loadParamAt(self, 0x030ea03cu, 0x30u, "CameraPower");
    loadParamAt(self, 0x030ea03cu, 0x34u, "CameraRange");
}

void loadParams_DungeonRotateTagCont(ksys::act::ai::ActionBase* self) {
    botw::abi::call<void>(0x0258a714u, self);
    loadParamAt(self, 0x030ea23cu, 0x28u, "IsContinueRotateOrMove");
}

void loadParams_DungeonRotateTagShuttle(ksys::act::ai::ActionBase* self) {
    loadParamAt(self, 0x030ea03cu, 0x20u, "InitDgnRotRad");
}

void loadParams_ElectricBall(ksys::act::ai::ActionBase* self) {
    loadParamAt(self, 0x030e9be0u, 0x80u, "TargetVol");
}

void loadParams_EnemyDemoSumonRecgTgt(ksys::act::ai::ActionBase* self) {
    botw::abi::call<void>(0x025e0b40u, self);
    loadParamAt(self, 0x030e9d18u, 0xc0u, "OnlyOne");
    loadParamAt(self, 0x030e9d18u, 0xc4u, "IsBroadCastOnlyOne");
    loadParamAt(self, 0x030e9aa8u, 0xc8u, "DemoName");
    loadParamAt(self, 0x030e9aa8u, 0xd0u, "EntryPoint");
}

void loadParams_EnemyLifeSelect(ksys::act::ai::ActionBase* self) {
    loadParamAt(self, 0x030ea0ccu, 0x20u, "IsWatchKeeping");
}

void loadParams_EnemyMimicrySelect(ksys::act::ai::ActionBase* self) {
    loadParamAt(self, 0x030ea0ccu, 0x20u, "IsMimicry");
    loadParamAt(self, 0x030ea164u, 0x24u, "MimicryMaterial");
    loadParamAt(self, 0x030ea23cu, 0x28u, "IsStartResetMimicry");
}

void loadParams_EnemyPursuingBattle(ksys::act::ai::ActionBase* self) {
    botw::abi::call<void>(0x025964c4u, self);
    loadParamAt(self, 0x030e9b44u, 0x4cu, "PursuingAttackInterval");
    loadParamAt(self, 0x030e9b44u, 0x50u, "PursuingAttackIntervalRand");
    loadParamAt(self, 0x030e9be0u, 0x54u, "PursuingAttackStartAng");
}

void loadParams_EnemyRangeKeepSwimMove(ksys::act::ai::ActionBase* self) {
    loadParamAt(self, 0x030e9b44u, 0x20u, "WeaponIdx");
    loadParamAt(self, 0x030e9b44u, 0x24u, "Time");
    loadParamAt(self, 0x030e9be0u, 0x28u, "CloseDist");
    loadParamAt(self, 0x030e9be0u, 0x2cu, "FarDist");
    loadParamAt(self, 0x030e9be0u, 0x30u, "OutDist");
    loadParamAt(self, 0x030e9be0u, 0x34u, "BaseDist");
    loadParamAt(self, 0x030e9be0u, 0x38u, "SpaceDist");
    loadParamAt(self, 0x030e9d18u, 0x3cu, "IsCheckCliff");
}

void loadParams_EnemyShootAttackExplosives(ksys::act::ai::ActionBase* self) {
    botw::abi::call<void>(0x02590840u, self);
    loadParamAt(self, 0x030e9be0u, 0x2cu, "ExplosivesAvoidDist");
    loadParamAt(self, 0x030e9be0u, 0x30u, "TurnStartAng");
}

void loadParams_EnemyTargetGearSelect(ksys::act::ai::ActionBase* self) {
    loadParamAt(self, 0x030e9b44u, 0x20u, "GearThreashold");
    loadParamAt(self, 0x030e9d18u, 0x24u, "IsSelectEveryFrame");
}

void loadParams_EnemyTreeWeaponSearchOrBattle(ksys::act::ai::ActionBase* self) {
    loadParamAt(self, 0x030e9b44u, 0x20u, "WeaponIdx");
    loadParamAt(self, 0x030e9be0u, 0x24u, "SearchDist");
    loadParamAt(self, 0x030e9be0u, 0x28u, "NoSearchDist");
}

void loadParams_EnemyVacuumWeaponTypeSelect(ksys::act::ai::ActionBase* self) {
    loadParamAt(self, 0x030e9aa8u, 0x20u, "PartsKey");
}

void loadParams_EquipConditionSelect(ksys::act::ai::ActionBase* self) {
    loadParamAt(self, 0x030e9b44u, 0x20u, "WeaponIdx");
}

void loadParams_ForestGiantBattle(ksys::act::ai::ActionBase* self) {
    botw::abi::call<void>(0x025964c4u, self);
    loadParamAt(self, 0x030e9be0u, 0x4cu, "ForceAttackArea");
}

void loadParams_ForestGiantNoticeSound(ksys::act::ai::ActionBase* self) {
    botw::abi::call<void>(0x025cf6b0u, self);
    loadParamAt(self, 0x030e9be0u, 0x28u, "FrontAngle");
    loadParamAt(self, 0x030e9d18u, 0x2cu, "UseSimpleOffset");
}

void loadParams_GambleTreasureBoxRoot(ksys::act::ai::ActionBase* self) {
    loadParamAt(self, 0x030ea23cu, 0x20u, "IsOpenTreasureBox");
    loadParamAt(self, 0x030ea11cu, 0x24u, "DropActorName");
}

void loadParams_GanonBeastReaction(ksys::act::ai::ActionBase* self) {
    loadParamAt(self, 0x030e9b44u, 0x20u, "ASSlot");
    loadParamAt(self, 0x030ea284u, 0x28u, "WeakPointAliveFlag");
    loadParamAt(self, 0x030ea284u, 0x2cu, "WeakPointActiveFlag");
    loadParamAt(self, 0x030ea23cu, 0x24u, "IsWeakPointAppearMode");
}

void loadParams_GanonBeastWait(ksys::act::ai::ActionBase* self) {
    loadParamAt(self, 0x030ea23cu, 0x20u, "IsWeakPointAppearMode");
}

void loadParams_GearRangeSelect(ksys::act::ai::ActionBase* self) {
    loadParamAt(self, 0x030e9b44u, 0x20u, "GearThreashold");
    loadParamAt(self, 0x030e9d18u, 0x24u, "CheckOnce");
}

void loadParams_GolemChemicalResetSelect(ksys::act::ai::ActionBase* self) {
    loadParamAt(self, 0x030ea284u, 0x20u, "GolemChemicalController");
}

void loadParams_GolemChemicalVanishedSelect(ksys::act::ai::ActionBase* self) {
    loadParamAt(self, 0x030ea284u, 0x20u, "GolemChemicalController");
}

void loadParams_GolemClimbedTimeSelect(ksys::act::ai::ActionBase* self) {
    loadParamAt(self, 0x030e9b44u, 0x20u, "LimitTime");
    loadParamAt(self, 0x030ea1acu, 0x24u, "GolemClimbedTime");
}

void loadParams_GolemFireREnemyBattle(ksys::act::ai::ActionBase* self) {
    botw::abi::call<void>(0x025964c4u, self);
    loadParamAt(self, 0x030e9be0u, 0x4cu, "PlayerRecoverFromFallFrames");
}

void loadParams_GolemSleepTypeSelect(ksys::act::ai::ActionBase* self) {
    loadParamAt(self, 0x030e9facu, 0x20u, "GolemSleepType");
}

void loadParams_GuardianBeam(ksys::act::ai::ActionBase* self) {
    loadParamAt(self, 0x030e9be0u, 0x20u, "MaxDistance");
}

void loadParams_GuardianMiniBeamAttackNoWait(ksys::act::ai::ActionBase* self) {
    botw::abi::call<void>(0x02684580u, self);
    loadParamAt(self, 0x030e9be0u, 0x1b0u, "AttackAngle");
}

void loadParams_GuardianMiniGuardSelect(ksys::act::ai::ActionBase* self) {
    loadParamAt(self, 0x030e9b44u, 0x20u, "ASSlotRight");
    loadParamAt(self, 0x030e9b44u, 0x24u, "ASSlotLeft");
    loadParamAt(self, 0x030e9b44u, 0x28u, "ASSlotBack");
}

void loadParams_GuardianMiniNoWeaponSelect(ksys::act::ai::ActionBase* self) {
    loadParamAt(self, 0x030e9d18u, 0x20u, "IsSelectFirstTime");
}

void loadParams_GuardianMiniTransformSelect(ksys::act::ai::ActionBase* self) {
    loadParamAt(self, 0x030ea23cu, 0x20u, "IsTransformedGuardianMini");
}

void loadParams_HiddenOctarockSearchTarget(ksys::act::ai::ActionBase* self) {
    loadParamAt(self, 0x030e9be0u, 0x20u, "NoticeTerrorLevel");
    loadParamAt(self, 0x030e9be0u, 0x24u, "NoticeWorryRange");
}

void loadParams_HomePosDistanceSelector(ksys::act::ai::ActionBase* self) {
    loadParamAt(self, 0x030e9be0u, 0x20u, "BoundaryDistance");
}

void loadParams_HorseRideRangeKeepMove(ksys::act::ai::ActionBase* self) {
    loadParamAt(self, 0x030e9be0u, 0x20u, "OutDist");
    loadParamAt(self, 0x030e9be0u, 0x24u, "BaseDist");
}

void loadParams_InTerritorySelector(ksys::act::ai::ActionBase* self) {
    loadParamAt(self, 0x030e9be0u, 0x20u, "TerritoryArea");
}

void loadParams_IsPlacementAreaEnemy(ksys::act::ai::ActionBase* self) {
    loadParamAt(self, 0x030e9b44u, 0x20u, "CheckType");
}

void loadParams_ItemAmiiboRoot(ksys::act::ai::ActionBase* self) {
    loadParamAt(self, 0x030e9ff4u, 0x20u, "AmiiboCharacterId");
    loadParamAt(self, 0x030e9ff4u, 0x24u, "AmiiboNumberingId");
}

void loadParams_KorokPinWheelRoot(ksys::act::ai::ActionBase* self) {
    loadParamAt(self, 0x030e9be0u, 0x20u, "RotSpd");
    loadParamAt(self, 0x030e9be0u, 0x24u, "Length");
}

void loadParams_LastBossDemoWarpRoot(ksys::act::ai::ActionBase* self) {
    loadParamAt(self, 0x030e9d18u, 0x20u, "IsPartsActorTgOn");
}

void loadParams_LynelDistanceLostCheck(ksys::act::ai::ActionBase* self) {
    botw::abi::call<void>(0x02565bacu, self);
    loadParamAt(self, 0x030ea164u, 0x40u, "LynelAIFlags");
}

void loadParams_LynelFindPlayer(ksys::act::ai::ActionBase* self) {
    botw::abi::call<void>(0x02594ef8u, self);
    loadParamAt(self, 0x030ea164u, 0xbcu, "LynelAIFlags");
}

void loadParams_LynelNormal(ksys::act::ai::ActionBase* self) {
    botw::abi::call<void>(0x026fb114u, self);
    loadParamAt(self, 0x030ea164u, 0x2c0u, "LynelAreaAlarmPoint");
    loadParamAt(self, 0x030ea164u, 0x2c4u, "LynelAIFlags");
    loadParamAt(self, 0x030ea164u, 0x2c8u, "LynelNoticeAttackRepeatNum");
}

void loadParams_LynelRepeatAttack(ksys::act::ai::ActionBase* self) {
    loadParamAt(self, 0x030e9b44u, 0x20u, "AttackNum");
    loadParamAt(self, 0x030e9b44u, 0x24u, "WeaponIdx");
}

void loadParams_LynelRodeo(ksys::act::ai::ActionBase* self) {
    loadParamAt(self, 0x030ea164u, 0x20u, "LynelRodeoAttackHitNum");
}

void loadParams_MasterSwordRoot(ksys::act::ai::ActionBase* self) {
    botw::abi::call<void>(0x0327d848u, self);
    loadParamAt(self, 0x030ea284u, 0xacu, "MagicCreateUnit");
}

void loadParams_MessageReceiveCheck(ksys::act::ai::ActionBase* self) {
    botw::abi::call<void>(0x02761f90u, self);
    loadParamAt(self, 0x030e9b44u, 0x24u, "MsgType");
}

void loadParams_MessageReceiveCheckEveryFrame(ksys::act::ai::ActionBase* self) {
    botw::abi::call<void>(0x02761f90u, self);
    loadParamAt(self, 0x030e9b44u, 0x24u, "MsgType");
}

void loadParams_MetalObjectFixed(ksys::act::ai::ActionBase* self) {
    loadParamAt(self, 0x030ea0ccu, 0x20u, "IsFixedPlace");
}

void loadParams_MimicEnemyFindPlayer(ksys::act::ai::ActionBase* self) {
    botw::abi::call<void>(0x02594ef8u, self);
    loadParamAt(self, 0x030e9be0u, 0xbcu, "PlayerForceFindDist");
    loadParamAt(self, 0x030ea164u, 0xc0u, "MimicryMaterial");
    loadParamAt(self, 0x030ea23cu, 0xc4u, "IsStartResetMimicry");
}

void loadParams_MimicFlagSelect(ksys::act::ai::ActionBase* self) {
    loadParamAt(self, 0x030ea0ccu, 0x20u, "IsMimicry");
}

void loadParams_MiniGolemLifted(ksys::act::ai::ActionBase* self) {
    botw::abi::call<void>(0x025b8498u, self);
    loadParamAt(self, 0x030ea284u, 0x40u, "GolemChemicalController");
}

void loadParams_MiniGolemReaction(ksys::act::ai::ActionBase* self) {
    botw::abi::call<void>(0x025a1c34u, self);
    loadParamAt(self, 0x030ea284u, 0x3cu, "GolemChemicalController");
}

void loadParams_NavMoveNearTarget(ksys::act::ai::ActionBase* self) {
    botw::abi::call<void>(0x02780ac4u, self);
    loadParamAt(self, 0x030e9be0u, 0x26cu, "TargetVMax");
    loadParamAt(self, 0x030e9be0u, 0x270u, "TargetVMin");
}

void loadParams_NavMoveTargetClosestPoint(ksys::act::ai::ActionBase* self) {
    botw::abi::call<void>(0x027801f0u, self);
    loadParamAt(self, 0x030e9be0u, 0x280u, "SearchRadius");
}

void loadParams_NearCreateSelect(ksys::act::ai::ActionBase* self) {
    loadParamAt(self, 0x030ea0ccu, 0x20u, "IsNearCreate");
}

void loadParams_NewMannequinRoot(ksys::act::ai::ActionBase* self) {
    loadParamAt(self, 0x030e9ff4u, 0x20u, "ArmorDyeColor");
    loadParamAt(self, 0x030e9ff4u, 0x24u, "ShopSellType");
}

void loadParams_NormalHumanEquipableShield(ksys::act::ai::ActionBase* self) {
    loadParamAt(self, 0x030e9b44u, 0x20u, "WeaponIdx");
}

void loadParams_NPCArtistRoot(ksys::act::ai::ActionBase* self) {
    botw::abi::call<void>(0x027bdaacu, self);
    loadParamAt(self, 0x030e9facu, 0x1a0u, "ActorName");
}

void loadParams_NPCChasePlayerBlueFire(ksys::act::ai::ActionBase* self) {
    loadParamAt(self, 0x030e9b44u, 0x20u, "LostTimer");
    loadParamAt(self, 0x030e9be0u, 0x24u, "NearDist");
    loadParamAt(self, 0x030e9be0u, 0x28u, "LeaveDist");
    loadParamAt(self, 0x030e9be0u, 0x2cu, "LostDist");
}

void loadParams_OctarockOptionRoot(ksys::act::ai::ActionBase* self) {
    loadParamAt(self, 0x030e9d18u, 0x80u, "IsBreakable");
    loadParamAt(self, 0x030e9d18u, 0x84u, "IsMimicry");
}

void loadParams_OneMemoryMagicBattle(ksys::act::ai::ActionBase* self) {
    botw::abi::call<void>(0x02756d78u, self);
    loadParamAt(self, 0x030e9aa8u, 0x74u, "MemoryPartsName");
}

void loadParams_PartHaveSelect(ksys::act::ai::ActionBase* self) {
    loadParamAt(self, 0x030e9d18u, 0x20u, "IsCheckEveryFrame");
    loadParamAt(self, 0x030e9aa8u, 0x24u, "PartsKey");
}

void loadParams_PartsNoticeSelect(ksys::act::ai::ActionBase* self) {
    loadParamAt(self, 0x030e9aa8u, 0x20u, "PartsName");
}

void loadParams_PartsSleepSelect(ksys::act::ai::ActionBase* self) {
    loadParamAt(self, 0x030e9aa8u, 0x20u, "PartsName");
}

void loadParams_PointWindTagRoot(ksys::act::ai::ActionBase* self) {
    loadParamAt(self, 0x030e9ff4u, 0x20u, "Direction");
    loadParamAt(self, 0x030ea03cu, 0x24u, "WindSpeed");
    loadParamAt(self, 0x030e9facu, 0x28u, "Shape");
}

void loadParams_PracticeGuardianMiniNormal(ksys::act::ai::ActionBase* self) {
    loadParamAt(self, 0x030ea164u, 0x20u, "GuardianMiniPracticeState");
}

void loadParams_PreSleepCheck(ksys::act::ai::ActionBase* self) {
    loadParamAt(self, 0x030e9be0u, 0x20u, "CheckDist");
    loadParamAt(self, 0x030e9be0u, 0x24u, "CheckRadius");
}

void loadParams_PrevASEndSeq(ksys::act::ai::ActionBase* self) {
    loadParamAt(self, 0x030e9aa8u, 0x20u, "PrevASName");
}

void loadParams_PrevASOR2SelectTwo(ksys::act::ai::ActionBase* self) {
    loadParamAt(self, 0x030e9aa8u, 0x20u, "AS1");
    loadParamAt(self, 0x030e9aa8u, 0x28u, "AS2");
}

void loadParams_PrevASSelect(ksys::act::ai::ActionBase* self) {
    loadParamAt(self, 0x030e9aa8u, 0x20u, "ASName");
}

void loadParams_PrevASSkipSeq(ksys::act::ai::ActionBase* self) {
    botw::abi::call<void>(0x028986c0u, self);
    loadParamAt(self, 0x030e9aa8u, 0x2cu, "PrevASName");
}

void loadParams_PreyStun(ksys::act::ai::ActionBase* self) {
    loadParamAt(self, 0x030e9b44u, 0x20u, "StunTime");
}

void loadParams_PriestBossActorPhaseSecondStart(ksys::act::ai::ActionBase* self) {
    loadParamAt(self, 0x030ea164u, 0x20u, "EquipWeaponBufIndex");
    loadParamAt(self, 0x030ea284u, 0x24u, "PriestBossMetaAIUnit");
}

void loadParams_PriestBossBlowoffReadyReaction(ksys::act::ai::ActionBase* self) {
    loadParamAt(self, 0x030ea284u, 0x20u, "PriestBossMetaAIUnit");
}

void loadParams_PriestBossEyeBeamThird(ksys::act::ai::ActionBase* self) {
    botw::abi::call<void>(0x028162a4u, self);
    loadParamAt(self, 0x030ea23cu, 0x6cu, "IsArrivedAtDestination");
    loadParamAt(self, 0x030ea1f4u, 0x70u, "DestinationPos");
    loadParamAt(self, 0x030ea1f4u, 0x74u, "FacePos");
}

void loadParams_PriestBossGiantDeadSelector(ksys::act::ai::ActionBase* self) {
    loadParamAt(self, 0x030ea23cu, 0x20u, "PriestBossDownSideASPlaying");
}

void loadParams_PriestBossGiantReaction(ksys::act::ai::ActionBase* self) {
    botw::abi::call<void>(0x025a1c34u, self);
    loadParamAt(self, 0x030ea23cu, 0x3cu, "PriestBossUrbosasFuryEShock");
}

void loadParams_PriestBossShadowClonesReaction(ksys::act::ai::ActionBase* self) {
    botw::abi::call<void>(0x025a1c34u, self);
    loadParamAt(self, 0x030ea284u, 0x3cu, "PriestBossMetaAIUnit");
}

void loadParams_RailMoveObject(ksys::act::ai::ActionBase* self) {
    loadParamAt(self, 0x030e9aa8u, 0x20u, "ASKeyName_On");
    loadParamAt(self, 0x030e9aa8u, 0x28u, "ASKeyName_Off");
    loadParamAt(self, 0x030ea03cu, 0x30u, "RailMoveSpeed");
}

void loadParams_RailMoveObjectOneWay(ksys::act::ai::ActionBase* self) {
    loadParamAt(self, 0x030e9aa8u, 0x20u, "ASKeyName_On");
    loadParamAt(self, 0x030e9aa8u, 0x28u, "ASKeyName_Off");
}

void loadParams_RangeSelectThreeAction(ksys::act::ai::ActionBase* self) {
    botw::abi::call<void>(0x028508e0u, self);
    loadParamAt(self, 0x030e9be0u, 0x30u, "NearDist");
    loadParamAt(self, 0x030e9be0u, 0x34u, "FarDist");
    loadParamAt(self, 0x030e9be0u, 0x38u, "BaseDist");
}

void loadParams_RangeSelectTwoAction(ksys::act::ai::ActionBase* self) {
    botw::abi::call<void>(0x028508e0u, self);
    loadParamAt(self, 0x030e9be0u, 0x30u, "FarDist");
    loadParamAt(self, 0x030e9be0u, 0x34u, "BaseDist");
}

void loadParams_RapidAttackAllowSelect(ksys::act::ai::ActionBase* self) {
    loadParamAt(self, 0x030e9b44u, 0x20u, "AttackNum");
    loadParamAt(self, 0x030e9b44u, 0x24u, "WeaponIdx");
}

void loadParams_RemainsFireRoot(ksys::act::ai::ActionBase* self) {
    botw::abi::call<void>(0x02863284u, self);
    loadParamAt(self, 0x030e9aa8u, 0x2cu, "TargetBoneName");
}

void loadParams_RemainsWaterRoot(ksys::act::ai::ActionBase* self) {
    botw::abi::call<void>(0x02863284u, self);
    loadParamAt(self, 0x030ea284u, 0x2cu, "RemainsWaterBattleInfo");
}

void loadParams_RitoHeroSoulGiftRoot(ksys::act::ai::ActionBase* self) {
    botw::abi::call<void>(0x026a82ccu, self);
    loadParamAt(self, 0x030e9aa8u, 0x64u, "ActorName");
    loadParamAt(self, 0x030e9c7cu, 0x6cu, "Scale");
}

void loadParams_RodRoot(ksys::act::ai::ActionBase* self) {
    botw::abi::call<void>(0x0327d848u, self);
    loadParamAt(self, 0x030ea284u, 0xa8u, "MagicCreateUnit");
}

void loadParams_RopeRoot(ksys::act::ai::ActionBase* self) {
    loadParamAt(self, 0x030e9ff4u, 0x20u, "RopeFlag");
    loadParamAt(self, 0x030ea0ccu, 0x24u, "RopeAlwaysUpdateRigidParam");
}

void loadParams_SandwormFindTarget(ksys::act::ai::ActionBase* self) {
    loadParamAt(self, 0x030e9b44u, 0x20u, "LostTimer");
    loadParamAt(self, 0x030e9be0u, 0x24u, "LostVMin");
    loadParamAt(self, 0x030e9be0u, 0x28u, "LostVMax");
    loadParamAt(self, 0x030e9be0u, 0x2cu, "LostRange");
    loadParamAt(self, 0x030e9be0u, 0x30u, "AttackRange");
}

void loadParams_SandwormRoot(ksys::act::ai::ActionBase* self) {
    botw::abi::call<void>(0x025e83dcu, self);
    loadParamAt(self, 0x030e9be0u, 0x130u, "SandOffset");
    loadParamAt(self, 0x030e9be0u, 0x134u, "WeakPointDamageRate");
}

void loadParams_SelfXRotSelector(ksys::act::ai::ActionBase* self) {
    loadParamAt(self, 0x030e9be0u, 0x20u, "Angle");
}

void loadParams_SeqIfFailAction(ksys::act::ai::ActionBase* self) {
    loadParamAt(self, 0x030e9d18u, 0x20u, "IsEndChangeable");
}

void loadParams_SeqNextMessage(ksys::act::ai::ActionBase* self) {
    botw::abi::call<void>(0x028986c0u, self);
    loadParamAt(self, 0x030e9b44u, 0x2cu, "DelayTimeMax");
}

void loadParams_SeqThreeAction(ksys::act::ai::ActionBase* self) {
    loadParamAt(self, 0x030e9d18u, 0x20u, "IsFinishedByFailAction");
    loadParamAt(self, 0x030e9d18u, 0x24u, "IsEndChangeable");
    loadParamAt(self, 0x030e9d18u, 0x28u, "IsNoChangeable");
}

void loadParams_SeqTimeredAction(ksys::act::ai::ActionBase* self) {
    loadParamAt(self, 0x030e9b44u, 0x20u, "ActionTime");
}

void loadParams_SeqTwoAction(ksys::act::ai::ActionBase* self) {
    loadParamAt(self, 0x030e9d18u, 0x20u, "IsFinishedByFailAction");
    loadParamAt(self, 0x030e9d18u, 0x24u, "IsEndChangeable");
    loadParamAt(self, 0x030e9d18u, 0x28u, "IsNoChangeable");
}

void loadParams_SeqTwoWeakPointOnFirstDo(ksys::act::ai::ActionBase* self) {
    botw::abi::call<void>(0x028986c0u, self);
    loadParamAt(self, 0x030ea23cu, 0x2cu, "IsWeakPointAppearMode");
}

void loadParams_ShutterFence(ksys::act::ai::ActionBase* self) {
    loadParamAt(self, 0x030e9aa8u, 0x20u, "ASKeyName_On");
    loadParamAt(self, 0x030e9aa8u, 0x28u, "ASKeyName_Off");
}

void loadParams_SimpleASBridge(ksys::act::ai::ActionBase* self) {
    loadParamAt(self, 0x030e9aa8u, 0x20u, "ASName");
}

void loadParams_SnowOctarockBattle(ksys::act::ai::ActionBase* self) {
    botw::abi::call<void>(0x025964c4u, self);
    loadParamAt(self, 0x030e9aa8u, 0x4cu, "VacuumPartsKey");
    loadParamAt(self, 0x030e9aa8u, 0x54u, "ShootActorKey");
}

void loadParams_StalGiantSleepNormal(ksys::act::ai::ActionBase* self) {
    loadParamAt(self, 0x030e9be0u, 0x20u, "AwakeDelayTime");
    loadParamAt(self, 0x030e9d18u, 0x24u, "IsAwakenByHearing");
    loadParamAt(self, 0x030e9d18u, 0x28u, "IsWaitAfterAwaken");
}

void loadParams_StoneOctarockGuardNearTarget(ksys::act::ai::ActionBase* self) {
    botw::abi::call<void>(0x026d5ddcu, self);
    loadParamAt(self, 0x030e9b44u, 0x64u, "NoticeTerrorLevel");
}

void loadParams_StoneOctarockWait(ksys::act::ai::ActionBase* self) {
    loadParamAt(self, 0x030e9b44u, 0x20u, "GuardEndTime");
    loadParamAt(self, 0x030e9b44u, 0x24u, "NoticeTerrorLevel");
}

void loadParams_SwarmRoot(ksys::act::ai::ActionBase* self) {
    botw::abi::call<void>(0x025e83dcu, self);
    loadParamAt(self, 0x030e9aa8u, 0x130u, "ASName");
}

void loadParams_SwitchElectric(ksys::act::ai::ActionBase* self) {
    loadParamAt(self, 0x030e9be0u, 0x20u, "ElecReq");
    loadParamAt(self, 0x030e9be0u, 0x24u, "VolReq");
}

void loadParams_SwitchTimeLag(ksys::act::ai::ActionBase* self) {
    loadParamAt(self, 0x030ea03cu, 0x20u, "WaitTime");
}

void loadParams_SwitchTimeLimited(ksys::act::ai::ActionBase* self) {
    loadParamAt(self, 0x030ea03cu, 0x20u, "WaitTime");
}

void loadParams_SwitchTimer(ksys::act::ai::ActionBase* self) {
    loadParamAt(self, 0x030ea03cu, 0x20u, "WaitTime");
}

void loadParams_TargetBaitTypeSelect(ksys::act::ai::ActionBase* self) {
    loadParamAt(self, 0x030ea284u, 0x24u, "TargetBaitActorLink");
}

void loadParams_TargetBeatGetDrop(ksys::act::ai::ActionBase* self) {
    botw::abi::call<void>(0x0291cbe0u, self);
    loadParamAt(self, 0x030e9be0u, 0x20u, "SearchDist");
}

void loadParams_TargetLastAttacker(ksys::act::ai::ActionBase* self) {
    loadParamAt(self, 0x030e9d18u, 0x20u, "OnEnterOnly");
}

void loadParams_TargetMyUp(ksys::act::ai::ActionBase* self) {
    loadParamAt(self, 0x030e9be0u, 0x20u, "EndHeight");
}

void loadParams_TargetTypeSelector(ksys::act::ai::ActionBase* self) {
    loadParamAt(self, 0x030ea23cu, 0x20u, "IsTrgTargetChangeToPlayer");
}

void loadParams_TimeredViewWait(ksys::act::ai::ActionBase* self) {
    botw::abi::call<void>(0x0295f99cu, self);
    loadParamAt(self, 0x030e9b44u, 0x3cu, "Time");
    loadParamAt(self, 0x030e9b44u, 0x40u, "TimeRand");
}

void loadParams_TiredDistSelect(ksys::act::ai::ActionBase* self) {
    botw::abi::call<void>(0x02921c68u, self);
    loadParamAt(self, 0x030ea03cu, 0x2cu, "TerritoryArea");
}

void loadParams_TrgTargetChangeToPlayerSelect(ksys::act::ai::ActionBase* self) {
    loadParamAt(self, 0x030ea23cu, 0x20u, "IsTrgTargetChangeToPlayer");
}

void loadParams_TurnForLookingAround(ksys::act::ai::ActionBase* self) {
    loadParamAt(self, 0x030e9be0u, 0x20u, "Angle");
}

void loadParams_TwnObjDlcFlightTrainingTarget(ksys::act::ai::ActionBase* self) {
    loadParamAt(self, 0x030e9be0u, 0x20u, "LimitTime");
}

void loadParams_UnderWaterDepthSelect(ksys::act::ai::ActionBase* self) {
    loadParamAt(self, 0x030e9be0u, 0x20u, "DeepDepth");
    loadParamAt(self, 0x030e9d18u, 0x24u, "OnEnterOnly");
    loadParamAt(self, 0x030e9d18u, 0x28u, "ForceDeepChange");
}

void loadParams_VacuumedBombDamageSelect(ksys::act::ai::ActionBase* self) {
    loadParamAt(self, 0x030ea284u, 0x20u, "VacuumedExplodingBomb");
}

void loadParams_ViewWaitWithFaceView(ksys::act::ai::ActionBase* self) {
    botw::abi::call<void>(0x0295f99cu, self);
    loadParamAt(self, 0x030e9d18u, 0x3cu, "UseSimpleOffset");
}

void loadParams_WeaponHoldSelector(ksys::act::ai::ActionBase* self) {
    loadParamAt(self, 0x030e9b44u, 0x20u, "WeaponIdx");
}

void loadParams_WeaponPrepareSelect(ksys::act::ai::ActionBase* self) {
    loadParamAt(self, 0x030e9b44u, 0x20u, "WeaponIdx");
}

void loadParams_WeaponRangeKindSelect(ksys::act::ai::ActionBase* self) {
    loadParamAt(self, 0x030e9b44u, 0x20u, "WeaponIdx");
}

void loadParams_WeaponSubTypeSelect(ksys::act::ai::ActionBase* self) {
    loadParamAt(self, 0x030e9b44u, 0x20u, "WeaponIdx");
}

void loadParams_WeaponUsageSelect(ksys::act::ai::ActionBase* self) {
    loadParamAt(self, 0x030e9b44u, 0x20u, "WeaponIdx");
}

void loadParams_WindBoxPlace(ksys::act::ai::ActionBase* self) {
    loadParamAt(self, 0x030e9be0u, 0x20u, "Radius");
    loadParamAt(self, 0x030e9be0u, 0x24u, "MaxSpeed");
    loadParamAt(self, 0x030e9ff4u, 0x28u, "Direction");
    loadParamAt(self, 0x030ea03cu, 0x2cu, "WindSpeed");
}

void loadParams_WizzrobeBlownOff(ksys::act::ai::ActionBase* self) {
    loadParamAt(self, 0x030e9be0u, 0x20u, "DrownDepth");
    loadParamAt(self, 0x030e9d18u, 0x24u, "IsForceGetUp");
}

void loadParams_WolfLinkAmiibo(ksys::act::ai::ActionBase* self) {
    loadParamAt(self, 0x030e9b44u, 0x20u, "AreaSearchCharacterRadius");
    loadParamAt(self, 0x030e9be0u, 0x24u, "AreaThreshold");
    loadParamAt(self, 0x030e9be0u, 0x28u, "AreaSearchRadius");
}

void loadParams_YunBoCannonBallRoot(ksys::act::ai::ActionBase* self) {
    botw::abi::call<void>(0x025329c8u, self);
    loadParamAt(self, 0x030e9ff4u, 0x20u, "CannonSpot");
}

void loadParams_ZoraHeroRelicBattleRidePlayer(ksys::act::ai::ActionBase* self) {
    loadParamAt(self, 0x030ea284u, 0x20u, "ZoraHeroShowMsgUnit");
}

void loadParams_ZoraHeroRelicBattleRoot(ksys::act::ai::ActionBase* self) {
    loadParamAt(self, 0x030ea284u, 0x20u, "ZoraHeroShowMsgUnit");
}

void loadParams_PlayerClimb(ksys::act::ai::ActionBase* self) {
    loadParamAt(self, 0x030e9be0u, 0x20u, "NoClimbTime");
}

void loadParams_SignalFlowchartRootAI(ksys::act::ai::ActionBase* self) {
    loadParamAt(self, 0x030e9facu, 0x20u, "EventFlowName");
    loadParamAt(self, 0x030e9facu, 0x28u, "EventFlowEntryName");
}

void loadParams_SoundTriggerTag(ksys::act::ai::ActionBase* self) {
    loadParamAt(self, 0x030e9ff4u, 0x20u, "SoundDelay");
    loadParamAt(self, 0x030e9facu, 0x24u, "Sound");
    loadParamAt(self, 0x030e9facu, 0x2cu, "SLinkInst");
}

void loadParams_HorseLoopTargetAndWaitAI(ksys::act::ai::ActionBase* self) {
    botw::abi::call<void>(0x03894df4u, self);
    loadParamAt(self, 0x030e9be0u, 0xecu, "ChangeWaitRate");
    loadParamAt(self, 0x030e9be0u, 0xf0u, "MaxWaitTime");
    loadParamAt(self, 0x030e9be0u, 0xf4u, "MinWaitTime");
}

void loadParams_WildHorseDefWanderAI(ksys::act::ai::ActionBase* self) {
    loadParamAt(self, 0x030e9be0u, 0x20u, "ChangeWaitRate");
    loadParamAt(self, 0x030e9be0u, 0x24u, "MaxWaitTime");
    loadParamAt(self, 0x030e9be0u, 0x28u, "MinWaitTime");
}

void loadParams_SpotBgmTrigger(ksys::act::ai::ActionBase* self) {
    loadParamAt(self, 0x030ea0ccu, 0x20u, "IsStopWithoutReductionY");
    loadParamAt(self, 0x030e9facu, 0x24u, "Sound");
}

BOTW_EXPORT(0x024bd730, &loadParams_AddBasicLinkOn);
BOTW_EXPORT(0x024bf4bc, &loadParams_AddDemoCall);
BOTW_EXPORT(0x024c37c4, &loadParams_AirOctaBoardBurn);
BOTW_EXPORT(0x024c58bc, &loadParams_AirOctaReaction);
BOTW_EXPORT(0x024c6278, &loadParams_AirOctaRoot);
BOTW_EXPORT(0x024cc0bc, &loadParams_AnchorRangeSelectTwoAction);
BOTW_EXPORT(0x024cd58c, &loadParams_AncientNecklaceBall);
BOTW_EXPORT(0x024deb20, &loadParams_AnimalTimelineAI);
BOTW_EXPORT(0x024e2514, &loadParams_AppearFromTargetFrontAfterChase);
BOTW_EXPORT(0x024e502c, &loadParams_AroundEnemyCheckSelect);
BOTW_EXPORT(0x024e8c78, &loadParams_AssassinBattleMove);
BOTW_EXPORT(0x024ec928, &loadParams_AssassinBossEscapeFromTarget);
BOTW_EXPORT(0x024fe15c, &loadParams_AssassinMiddleAzitoRootAccept);
BOTW_EXPORT(0x02507414, &loadParams_AttackHitCheck);
BOTW_EXPORT(0x0250bcdc, &loadParams_BalloonPlantNormal);
BOTW_EXPORT(0x0250c440, &loadParams_BarrelBomb);
BOTW_EXPORT(0x0250cc00, &loadParams_BeamExplodeEitherHit);
BOTW_EXPORT(0x0250d370, &loadParams_BeamosCarried);
BOTW_EXPORT(0x02513cdc, &loadParams_BirdDead);
BOTW_EXPORT(0x02533d5c, &loadParams_CapturedActorReactionChemical);
BOTW_EXPORT(0x025392ec, &loadParams_ChangeWindTagRoot);
BOTW_EXPORT(0x02540b34, &loadParams_ChildHaveSelect);
BOTW_EXPORT(0x0254219c, &loadParams_ChmVolRateCheck);
BOTW_EXPORT(0x02542db0, &loadParams_ChmVolRateCheckBlankOk);
BOTW_EXPORT(0x0254472c, &loadParams_ChuchuNavMoveTarget);
BOTW_EXPORT(0x0254a670, &loadParams_CliffCheckSelect);
BOTW_EXPORT(0x0255639c, &loadParams_CookPotRoot);
BOTW_EXPORT(0x025578cc, &loadParams_CountSelect);
BOTW_EXPORT(0x02559ea4, &loadParams_CreateCarryActor);
BOTW_EXPORT(0x0255a1ac, &loadParams_CreateOnFaceSelect);
BOTW_EXPORT(0x0255af9c, &loadParams_DamageTypeSelect);
BOTW_EXPORT(0x02561ccc, &loadParams_DgnObj_DLC_DungeonRotateTag);
BOTW_EXPORT(0x0256490c, &loadParams_DisplaySelect);
BOTW_EXPORT(0x025856d4, &loadParams_DungeonRemainsFire);
BOTW_EXPORT(0x0258708c, &loadParams_DungeonRotateTag3D);
BOTW_EXPORT(0x0258a23c, &loadParams_DungeonRotateTagCont);
BOTW_EXPORT(0x0258acdc, &loadParams_DungeonRotateTagShuttle);
BOTW_EXPORT(0x0258d8c0, &loadParams_ElectricBall);
BOTW_EXPORT(0x025a2bc0, &loadParams_EnemyDemoSumonRecgTgt);
BOTW_EXPORT(0x025b77c4, &loadParams_EnemyLifeSelect);
BOTW_EXPORT(0x025bbdec, &loadParams_EnemyMimicrySelect);
BOTW_EXPORT(0x025d60e4, &loadParams_EnemyPursuingBattle);
BOTW_EXPORT(0x025dd8f0, &loadParams_EnemyRangeKeepSwimMove);
BOTW_EXPORT(0x025f41c0, &loadParams_EnemyShootAttackExplosives);
BOTW_EXPORT(0x025f9074, &loadParams_EnemyTargetGearSelect);
BOTW_EXPORT(0x025fc424, &loadParams_EnemyTreeWeaponSearchOrBattle);
BOTW_EXPORT(0x025fe054, &loadParams_EnemyVacuumWeaponTypeSelect);
BOTW_EXPORT(0x026047c0, &loadParams_EquipConditionSelect);
BOTW_EXPORT(0x0261d4ac, &loadParams_ForestGiantBattle);
BOTW_EXPORT(0x02621854, &loadParams_ForestGiantNoticeSound);
BOTW_EXPORT(0x0262b4c4, &loadParams_GambleTreasureBoxRoot);
BOTW_EXPORT(0x02637af8, &loadParams_GanonBeastReaction);
BOTW_EXPORT(0x0263b438, &loadParams_GanonBeastWait);
BOTW_EXPORT(0x0264c9f8, &loadParams_GearRangeSelect);
BOTW_EXPORT(0x026595bc, &loadParams_GolemChemicalResetSelect);
BOTW_EXPORT(0x02659a5c, &loadParams_GolemChemicalVanishedSelect);
BOTW_EXPORT(0x0265a40c, &loadParams_GolemClimbedTimeSelect);
BOTW_EXPORT(0x0265b054, &loadParams_GolemFireREnemyBattle);
BOTW_EXPORT(0x02665a30, &loadParams_GolemSleepTypeSelect);
BOTW_EXPORT(0x026760b0, &loadParams_GuardianBeam);
BOTW_EXPORT(0x026869cc, &loadParams_GuardianMiniBeamAttackNoWait);
BOTW_EXPORT(0x0268cee8, &loadParams_GuardianMiniGuardSelect);
BOTW_EXPORT(0x0268db10, &loadParams_GuardianMiniNoWeaponSelect);
BOTW_EXPORT(0x0269f8a4, &loadParams_GuardianMiniTransformSelect);
BOTW_EXPORT(0x026aefd8, &loadParams_HiddenOctarockSearchTarget);
BOTW_EXPORT(0x026af7c0, &loadParams_HomePosDistanceSelector);
BOTW_EXPORT(0x026c77d4, &loadParams_HorseRideRangeKeepMove);
BOTW_EXPORT(0x026d4fd8, &loadParams_InTerritorySelector);
BOTW_EXPORT(0x026d8bac, &loadParams_IsPlacementAreaEnemy);
BOTW_EXPORT(0x026d9ed0, &loadParams_ItemAmiiboRoot);
BOTW_EXPORT(0x026ed484, &loadParams_KorokPinWheelRoot);
BOTW_EXPORT(0x0271a9ac, &loadParams_LastBossDemoWarpRoot);
BOTW_EXPORT(0x02741f84, &loadParams_LynelDistanceLostCheck);
BOTW_EXPORT(0x02743354, &loadParams_LynelFindPlayer);
BOTW_EXPORT(0x027474dc, &loadParams_LynelNormal);
BOTW_EXPORT(0x0274d304, &loadParams_LynelRepeatAttack);
BOTW_EXPORT(0x027511d0, &loadParams_LynelRodeo);
BOTW_EXPORT(0x027605f0, &loadParams_MasterSwordRoot);
BOTW_EXPORT(0x027618d0, &loadParams_MessageReceiveCheck);
BOTW_EXPORT(0x02762330, &loadParams_MessageReceiveCheckEveryFrame);
BOTW_EXPORT(0x02763df0, &loadParams_MetalObjectFixed);
BOTW_EXPORT(0x0276543c, &loadParams_MimicEnemyFindPlayer);
BOTW_EXPORT(0x027675d8, &loadParams_MimicFlagSelect);
BOTW_EXPORT(0x027683c0, &loadParams_MiniGolemLifted);
BOTW_EXPORT(0x02768770, &loadParams_MiniGolemReaction);
BOTW_EXPORT(0x027801f0, &loadParams_NavMoveNearTarget);
BOTW_EXPORT(0x02784470, &loadParams_NavMoveTargetClosestPoint);
BOTW_EXPORT(0x027872c8, &loadParams_NearCreateSelect);
BOTW_EXPORT(0x027878b0, &loadParams_NewMannequinRoot);
BOTW_EXPORT(0x027887bc, &loadParams_NormalHumanEquipableShield);
BOTW_EXPORT(0x0278c48c, &loadParams_NPCArtistRoot);
BOTW_EXPORT(0x02795428, &loadParams_NPCChasePlayerBlueFire);
BOTW_EXPORT(0x027dabf0, &loadParams_OctarockOptionRoot);
BOTW_EXPORT(0x027e37ac, &loadParams_OneMemoryMagicBattle);
BOTW_EXPORT(0x027e58c4, &loadParams_PartHaveSelect);
BOTW_EXPORT(0x027e6154, &loadParams_PartsNoticeSelect);
BOTW_EXPORT(0x027e6954, &loadParams_PartsSleepSelect);
BOTW_EXPORT(0x027e9d44, &loadParams_PointWindTagRoot);
BOTW_EXPORT(0x027ea20c, &loadParams_PracticeGuardianMiniNormal);
BOTW_EXPORT(0x027eaa08, &loadParams_PreSleepCheck);
BOTW_EXPORT(0x027eb1a0, &loadParams_PrevASEndSeq);
BOTW_EXPORT(0x027eb784, &loadParams_PrevASOR2SelectTwo);
BOTW_EXPORT(0x027ebc3c, &loadParams_PrevASSelect);
BOTW_EXPORT(0x027ebf68, &loadParams_PrevASSkipSeq);
BOTW_EXPORT(0x027fe404, &loadParams_PreyStun);
BOTW_EXPORT(0x0280c03c, &loadParams_PriestBossActorPhaseSecondStart);
BOTW_EXPORT(0x0280f878, &loadParams_PriestBossBlowoffReadyReaction);
BOTW_EXPORT(0x0281a814, &loadParams_PriestBossEyeBeamThird);
BOTW_EXPORT(0x0281d1e8, &loadParams_PriestBossGiantDeadSelector);
BOTW_EXPORT(0x02820f98, &loadParams_PriestBossGiantReaction);
BOTW_EXPORT(0x0283ca10, &loadParams_PriestBossShadowClonesReaction);
BOTW_EXPORT(0x02846d1c, &loadParams_RailMoveObject);
BOTW_EXPORT(0x02848520, &loadParams_RailMoveObjectOneWay);
BOTW_EXPORT(0x02851278, &loadParams_RangeSelectThreeAction);
BOTW_EXPORT(0x02851b98, &loadParams_RangeSelectTwoAction);
BOTW_EXPORT(0x0285267c, &loadParams_RapidAttackAllowSelect);
BOTW_EXPORT(0x0286212c, &loadParams_RemainsFireRoot);
BOTW_EXPORT(0x0286b544, &loadParams_RemainsWaterRoot);
BOTW_EXPORT(0x0287581c, &loadParams_RitoHeroSoulGiftRoot);
BOTW_EXPORT(0x02878728, &loadParams_RodRoot);
BOTW_EXPORT(0x02878f0c, &loadParams_RopeRoot);
BOTW_EXPORT(0x02883134, &loadParams_SandwormFindTarget);
BOTW_EXPORT(0x02889930, &loadParams_SandwormRoot);
BOTW_EXPORT(0x0288d378, &loadParams_SelfXRotSelector);
BOTW_EXPORT(0x02892390, &loadParams_SeqIfFailAction);
BOTW_EXPORT(0x02892a10, &loadParams_SeqNextMessage);
BOTW_EXPORT(0x028966b0, &loadParams_SeqThreeAction);
BOTW_EXPORT(0x02896d9c, &loadParams_SeqTimeredAction);
BOTW_EXPORT(0x028986c0, &loadParams_SeqTwoAction);
BOTW_EXPORT(0x02899734, &loadParams_SeqTwoWeakPointOnFirstDo);
BOTW_EXPORT(0x028a1128, &loadParams_ShutterFence);
BOTW_EXPORT(0x028a1c78, &loadParams_SimpleASBridge);
BOTW_EXPORT(0x028eaa14, &loadParams_SnowOctarockBattle);
BOTW_EXPORT(0x028faa6c, &loadParams_StalGiantSleepNormal);
BOTW_EXPORT(0x029010b0, &loadParams_StoneOctarockGuardNearTarget);
BOTW_EXPORT(0x02901e94, &loadParams_StoneOctarockWait);
BOTW_EXPORT(0x0290e220, &loadParams_SwarmRoot);
BOTW_EXPORT(0x02913984, &loadParams_SwitchElectric);
BOTW_EXPORT(0x029157a8, &loadParams_SwitchTimeLag);
BOTW_EXPORT(0x02915c04, &loadParams_SwitchTimeLimited);
BOTW_EXPORT(0x0291618c, &loadParams_SwitchTimer);
BOTW_EXPORT(0x0291c320, &loadParams_TargetBaitTypeSelect);
BOTW_EXPORT(0x0291d7ec, &loadParams_TargetBeatGetDrop);
BOTW_EXPORT(0x02925280, &loadParams_TargetLastAttacker);
BOTW_EXPORT(0x029273f8, &loadParams_TargetMyUp);
BOTW_EXPORT(0x02932ec8, &loadParams_TargetTypeSelector);
BOTW_EXPORT(0x02935b38, &loadParams_TimeredViewWait);
BOTW_EXPORT(0x029375e4, &loadParams_TiredDistSelect);
BOTW_EXPORT(0x0293f6a0, &loadParams_TrgTargetChangeToPlayerSelect);
BOTW_EXPORT(0x02944c68, &loadParams_TurnForLookingAround);
BOTW_EXPORT(0x02946384, &loadParams_TwnObjDlcFlightTrainingTarget);
BOTW_EXPORT(0x0294b300, &loadParams_UnderWaterDepthSelect);
BOTW_EXPORT(0x0295b8a0, &loadParams_VacuumedBombDamageSelect);
BOTW_EXPORT(0x02962d48, &loadParams_ViewWaitWithFaceView);
BOTW_EXPORT(0x02970b74, &loadParams_WeaponHoldSelector);
BOTW_EXPORT(0x02971a94, &loadParams_WeaponPrepareSelect);
BOTW_EXPORT(0x02971ffc, &loadParams_WeaponRangeKindSelect);
BOTW_EXPORT(0x02972d2c, &loadParams_WeaponSubTypeSelect);
BOTW_EXPORT(0x02973ea0, &loadParams_WeaponUsageSelect);
BOTW_EXPORT(0x0297b83c, &loadParams_WindBoxPlace);
BOTW_EXPORT(0x0297f1b8, &loadParams_WizzrobeBlownOff);
BOTW_EXPORT(0x0298bdc0, &loadParams_WolfLinkAmiibo);
BOTW_EXPORT(0x029a46cc, &loadParams_YunBoCannonBallRoot);
BOTW_EXPORT(0x029aaa5c, &loadParams_ZoraHeroRelicBattleRidePlayer);
BOTW_EXPORT(0x029abc7c, &loadParams_ZoraHeroRelicBattleRoot);
BOTW_EXPORT(0x02d02c24, &loadParams_PlayerClimb);
BOTW_EXPORT(0x03275880, &loadParams_SignalFlowchartRootAI);
BOTW_EXPORT(0x0327696c, &loadParams_SoundTriggerTag);
BOTW_EXPORT(0x032d895c, &loadParams_HorseLoopTargetAndWaitAI);
BOTW_EXPORT(0x032de840, &loadParams_WildHorseDefWanderAI);
BOTW_EXPORT(0x0350fc14, &loadParams_SpotBgmTrigger);

} // namespace uking::ai
