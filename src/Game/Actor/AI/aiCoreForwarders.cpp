// Dual-mode Wii U / native layout.
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

void enter_AddCarried(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x024be090u, self, params);
}

void enter_AddNodeNodeCarried(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x024be090u, self, params);
}

void enter_AddPlayerLargeAttackJustGuard(ksys::act::ai::Ai* self,
                                         ksys::act::ai::InlineParamPack* params) {
    aiChangeChildRaw(self, rodataStr<0x100c75b4u>(""), nullptr);
}

void enter_AddViewTargetPos(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x024c2e10u, self, params);
}

void calc_AddViewTargetPos(ksys::act::ai::Ai* self) { botw::abi::call<void>(0x024c2e20u, self); }

void enter_AirOctaReaction(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x025a1fccu, self, params);
    botw::abi::call<void>(0x025a1ce8u, self, params);
}

void calc_AirOctaReaction(ksys::act::ai::Ai* self) { botw::abi::call<void>(0x025a0444u, self); }

void enter_AlertCreationNestOnTree(ksys::act::ai::Ai* self,
                                   ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x0255a588u, self, params);
}

void calc_AlertCreationNestOnTree(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x0255a5e4u, self);
}

void enter_AmbushableWeaponShoot(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x024cb440u, self, params);
}

void enter_AnchorRangeSelectTwoAction(ksys::act::ai::Ai* self,
                                      ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02850714u, self, params);
}

void calc_AnchorRangeSelectTwoAction(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x02850724u, self);
}

void enter_AnimalEscapeAfterDamage(ksys::act::ai::Ai* self,
                                   ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x024d2088u, self, params);
}

void calc_AnimalEscapeAfterDamage(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x024d3050u, self);
}

void enter_AnimalFollowTarget(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x026b37d4u, self, params);
}

void calc_AnimalFollowTarget(ksys::act::ai::Ai* self) { botw::abi::call<void>(0x026b3ad4u, self); }

void enter_AnimalRoamCheckWater(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x024db51cu, self, params);
    fieldAt<u8>(self, 0x98u) = 0x0u;
}

void calc_AnimalTimelineAI(ksys::act::ai::Ai* self) { botw::abi::call<void>(0x03276ff0u, self); }

void enter_AppearFromTargetFrontAfterChase(ksys::act::ai::Ai* self,
                                           ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x024dfa20u, self, params);
}

void enter_AppearFromTargetFrontGround(ksys::act::ai::Ai* self,
                                       ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x024dfa20u, self, params);
}

void calc_AppearFromTargetFrontGround(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x024e0bfcu, self);
}

void enter_AppearNearTargetOutOfScrnGnd(ksys::act::ai::Ai* self,
                                        ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x024dfa20u, self, params);
}

void calc_AppearNearTargetOutOfScrnGnd(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x024e0bfcu, self);
}

void enter_ArrowStickAndPick(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    fieldAt<u8>(self, 0x9cu) = 0x0u;
    botw::abi::call<void>(0x02550c38u, self, params);
}

void calc_AssassinBossAttackSeq(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x02898520u, self);
}

void enter_AssassinBossEscapeFromTarget(ksys::act::ai::Ai* self,
                                        ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x024ec518u, self, params);
    botw::abi::call<void>(0x028a30d8u, self, params);
}

void enter_AssassinBossFirstBattle(ksys::act::ai::Ai* self,
                                   ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02596638u, self, params);
    fieldAt<be<u32>>(self, 0x6cu) = 0xau;
    fieldAt<be<u32>>(self, 0x70u) = 0xfu;
}

bool init_AssassinBossFirstBattleMove(ksys::act::ai::Ai* self, sead::Heap* heap) {
    botw::abi::call<void>(0x024eef0cu, self, heap);
    fieldAt<be<u32>>(self, 0x38u) = 0xfu;
    fieldAt<be<u32>>(self, 0x3cu) = 0xfu;
    return true;
}

void enter_AssassinCallSelect(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x025987b4u, self, params);
}

void calc_AssassinCallSelect(ksys::act::ai::Ai* self) { botw::abi::call<void>(0x02598820u, self); }

void enter_AssassinFieldShooterBattle(ksys::act::ai::Ai* self,
                                      ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02501fe4u, self, params);
}

void enter_AssassinMiddleAzitoDlcRoot(ksys::act::ai::Ai* self,
                                      ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x024fb54cu, self, params);
}

void enter_AssassinMiddleAzitoRootAccept(ksys::act::ai::Ai* self,
                                         ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x025008d4u, self, params);
}

void calc_AssassinMiddleAzitoRootAccept(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x025008e8u, self);
}

void calc_AssassinMiddleDlcGrabAdapter(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x02918b54u, self);
}

void enter_AssassinMiddleRoot(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x025e754cu, self, params);
}

void enter_AssassinRoot(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x027b8bccu, self, params);
}

void enter_AssassinShooterJuniorAzitoRoot(ksys::act::ai::Ai* self,
                                          ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x028711a4u, self, params);
    botw::abi::call<void>(0x02503570u, self, 0x0u);
}

void calc_ASWeaponRoot(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x0327d5acu, self);
    botw::abi::call<void>(0x02504258u, self);
}

void enter_BeamExplode(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x028a1fb8u, self, params);
}

void calc_BeamExplodeEitherHit(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x0250c7dcu, self);
}

void enter_BeamosCarried(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x024bdc68u, self, params);
}

void calc_BeamosCarried(ksys::act::ai::Ai* self) { botw::abi::call<void>(0x024be49cu, self); }

void enter_BeeBattle(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02596638u, self, params);
}

void calc_BeeBattle(ksys::act::ai::Ai* self) { botw::abi::call<void>(0x02596facu, self); }

void enter_BeeSwarmFindPlayer(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02618910u, self, params);
}

void calc_BeeSwarmFindPlayer(ksys::act::ai::Ai* self) { botw::abi::call<void>(0x02618914u, self); }

void calc_BeeSwarmRoot(ksys::act::ai::Ai* self) { botw::abi::call<void>(0x0290e218u, self); }

void leave_BigCannon(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x0378c734u, reinterpret_cast<u8*>(self) + 0x60u);
}

void enter_BlownOff(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02514fccu, self, params);
}

void enter_BokoblinHoldArrow(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x0251ac44u, self, params);
}

void enter_BowlPin(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    aiChangeChildRaw(self, rodataStr<0x100d6860u>(""), nullptr);
}

void calc_BoxWaterRoot(ksys::act::ai::Ai* self) { botw::abi::call<void>(0x0252d8c0u, self); }

void leave_BreathAttackEnemyBattle(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x0378c734u, reinterpret_cast<u8*>(self) + 0x4cu);
    botw::abi::call<void>(0x0252e338u, self);
}

void enter_BreathEnemyRangeKeepMove(ksys::act::ai::Ai* self,
                                    ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x025d9580u, self, params);
    botw::abi::call<void>(0x025300a4u, self);
}

void leave_BreathEnemyRangeKeepMove(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x025daec8u, self);
    botw::abi::call<void>(0x025306a0u, self);
}

void enter_CastleLynelBattle(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x0273d5fcu, self, params);
}

void calc_CastleLynelBattle(ksys::act::ai::Ai* self) { botw::abi::call<void>(0x0273da78u, self); }

void enter_ChemicalEnemyFindPlayer(ksys::act::ai::Ai* self,
                                   ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x026f7c30u, self, params);
}

void enter_ChemicalGiantArmorRoot(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02652514u, self, params);
    fieldAt<u8>(self, 0x28u) = 0x0u;
    fieldAt<be<f32>>(self, 0x2cu) = 0.0f;
}

void leave_ChemicalGiantArmorRoot(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x02652834u, self);
    botw::abi::call<void>(0x0253d4f0u, self, 0x0u);
}

void enter_ChemicalStayObjectRoot(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    aiChangeChildRaw(self, rodataStr<0x100d9aa8u>(""), nullptr);
}

void calc_ChemicalWeaponRoot(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x0327d5acu, self);
    botw::abi::call<void>(0x0253de78u, self);
    botw::abi::call<void>(0x0253e2b8u, self);
    botw::abi::call<void>(0x0253e3e4u, self);
}

void enter_ChildDeviceReflectArrow(ksys::act::ai::Ai* self,
                                   ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x0297c6a0u, self, params);
    fieldAt<be<f32>>(self, 0xf4u) = 0.0f;
    fieldAt<be<f32>>(self, 0xfcu) = -1.0f;
    fieldAt<u8>(self, 0xcdu) = 0x0u;
    fieldAt<be<u32>>(self, 0xd0u) = 0x0u;
    fieldAt<u8>(self, 0xccu) = 0x0u;
    fieldAt<be<f32>>(self, 0xd8u) = 0.0f;
    fieldAt<be<f32>>(self, 0xf8u) = 0.0f;
    fieldAt<be<f32>>(self, 0xd4u) = 0.0f;
    fieldAt<u8>(self, 0xceu) = 0x0u;
}

void enter_ChildFavoriteSelector(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02540ed8u, self, params);
}

void calc_ChildFavoriteSelector(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x02540fb4u, self);
}

void enter_ChuchuDieSelect(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02563de4u, self, params);
}

void calc_ChuchuDieSelect(ksys::act::ai::Ai* self) { botw::abi::call<void>(0x02563de8u, self); }

void enter_CircleMoveFlying(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02548018u, self, params);
}

void calc_CircleMoveFlying(ksys::act::ai::Ai* self) { botw::abi::call<void>(0x0254807cu, self); }

void enter_CircleMoveInWater(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02548018u, self, params);
}

void enter_CircleMovePos(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02546d70u, self, params);
}

void calc_CircleMovePos(ksys::act::ai::Ai* self) { botw::abi::call<void>(0x02546dfcu, self); }

void enter_CircleMoveTarget(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02546d70u, self, params);
}

void calc_CircleMoveTarget(ksys::act::ai::Ai* self) { botw::abi::call<void>(0x02546dfcu, self); }

void enter_CliffCheckToTargetPosDirSelect(ksys::act::ai::Ai* self,
                                          ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x0254a44cu, self, params);
}

void calc_CliffCheckToTargetPosDirSelect(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x0254a4b4u, self);
}

void calc_CliffDistanceSelectThreeAction(ksys::act::ai::Ai* self) {}

void leave_CollaborationShootingStarRoot(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x0383f67cu, reinterpret_cast<u8*>(self) + 0x30u);
}

void enter_ConditionMoveActionSelect(ksys::act::ai::Ai* self,
                                     ksys::act::ai::InlineParamPack* params) {
    fieldAt<u8>(self, 0x30u) = 0x0u;
    aiChangeChildRaw(self, rodataStr<0x100dd520u>(""), params);
}

bool init_CountSelect(ksys::act::ai::Ai* self, sead::Heap* heap) {
    fieldAt<be<u32>>(self, 0x24u) = 0x0u;
    return true;
}

void enter_CreateActor(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02557c20u, self, 0x0u);
}

void enter_CreateCarryActor(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02557de0u, self, params);
}

void calc_CreateCarryActor(ksys::act::ai::Ai* self) { botw::abi::call<void>(0x02557e94u, self); }

void leave_CreationNestOnTree(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x02b3f620u, reinterpret_cast<u8*>(self) + 0x74u);
    botw::abi::call<void>(0x026dbf3cu, self);
}

void calc_DamageAttrSelect(ksys::act::ai::Ai* self) {}

void calc_DeadlyBlowWeaponRoot(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x0327d5acu, self);
    botw::abi::call<void>(0x0255d2a0u, self);
    botw::abi::call<void>(0x0255d854u, self);
}

void calc_DgnObj_DLC_CogWheel_Physics_Ctr(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x02560ce4u, self);
}

void enter_DgnObj_DLC_CWRotDirSwitch(ksys::act::ai::Ai* self,
                                     ksys::act::ai::InlineParamPack* params) {
    aiChangeChildRaw(self, rodataStr<0x100dfe44u>(""), nullptr);
}

void calc_DgnObj_DLC_CW_WithEntityBody00(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x025600c0u, self);
}

void enter_DgnObj_DLC_DungeonRotateTag(ksys::act::ai::Ai* self,
                                       ksys::act::ai::InlineParamPack* params) {
    aiChangeChildRaw(self, rodataStr<0x100e02d8u>(""), nullptr);
}

void enter_DieSelectBombPlus(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x0256349cu, self, params);
}

void calc_DieSelectBombPlus(ksys::act::ai::Ai* self) { botw::abi::call<void>(0x02563590u, self); }

void enter_DieSelectChemicalPlus(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x0256349cu, self, params);
}

void calc_DieSelectChemicalPlus(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x02563590u, self);
}

void enter_DieSelectChemShockPlus(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02563de4u, self, params);
}

void calc_DieSelectChemShockPlus(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x02563de8u, self);
}

void enter_DisplaySelect(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x0256473cu, self, params);
}

bool handleMessage_DoChangeOneTime(ksys::act::ai::Ai* self, const ksys::Message* msg) {
    return botw::abi::call<bool>(0x02b344f4u, reinterpret_cast<u8*>(self) + 0x20u, msg);
}

void enter_DomesticNormal(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x027f1fe0u, self, params);
}

void enter_DragonElecRoot(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x025796c8u, self, params);
}

void enter_DragonFireRoot(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x025796c8u, self, params);
    botw::abi::call<void>(0x0256e300u, self);
}

void leave_DragonReturn(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x0383f67cu, reinterpret_cast<u8*>(self) + 0x6cu);
}

void enter_DrawnWeaponSelector(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02581c68u, self, params);
}

void enter_DuckRoot(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x027fb254u, self, params);
}

void enter_DungeonMoveTagCont(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    fieldAt<u8>(self, 0x2cu) = 0x0u;
    botw::abi::call<void>(0x02583cecu, self, params);
    fieldAt<u8>(self, 0x2du) = 0x0u;
}

void enter_DungeonResetPosTag(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02585cd8u, self, params);
}

void enter_DungeonRotateTag4ElecApp(ksys::act::ai::Ai* self,
                                    ksys::act::ai::InlineParamPack* params) {
    fieldAt<be<u32>>(self, 0x30u) = 0x0u;
    fieldAt<be<f32>>(self, 0x28u) = 0.0f;
    fieldAt<be<u32>>(self, 0x2cu) = 0x0u;
    botw::abi::call<void>(0x025878b8u, self, params);
}

void calc_DungeonRotateTag4FireApp(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x02589b48u, self);
}

void calc_DungeonRotateTag4WindApp(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x02589b48u, self);
}

void enter_DungeonRotateTagWaterChemical(ksys::act::ai::Ai* self,
                                         ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x0258afacu, self, params);
}

void enter_DynTargetStoneShootEnemyBattle(ksys::act::ai::Ai* self,
                                          ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02902418u, self, params);
}

void calc_DynTargetStoneShootEnemyBattle(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x02902458u, self);
}

void enter_DynTgBreathAttackEnemyBattle(ksys::act::ai::Ai* self,
                                        ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x0252e298u, self, params);
}

void calc_DynTgBreathAttackEnemyBattle(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x0252e3e0u, self);
}

void enter_EarthReleaseAttack(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x0258cb70u, self, params);
    botw::abi::call<void>(0x0258cd88u, self);
}

void leave_EarthReleaseAttack(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x0378c734u, reinterpret_cast<u8*>(self) + 0x44u);
}

void enter_ElectricBall(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x028a4cb0u, self, params);
}

void enter_EnemyBaseArrowAttack(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x025909e4u, self, params);
}

void enter_EnemyBattleWithAreaCheck(ksys::act::ai::Ai* self,
                                    ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02596638u, self, params);
}

void calc_EnemyBattleWithAreaCheck(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x02596facu, self);
}

void calc_EnemyChemicalSelect(ksys::act::ai::Ai* self) {}

void enter_EnemyChemTargetAction(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x025f7e38u, self, params);
}

void calc_EnemyChemTargetAction(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x025f7eccu, self);
}

void calc_EnemyDemoSumonRecgTgt(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x025e0194u, self);
}

void enter_EnemyFindBadStatusFriend(ksys::act::ai::Ai* self,
                                    ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x025a9384u, self, params);
}

void enter_EnemyFortressChat(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0x28u, params);
    botw::abi::call<void>(0x025acf00u, self);
}

void leave_EnemyFortressWait(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x025ae7a4u, self);
    botw::abi::call<void>(0x025b1c10u, reinterpret_cast<u8*>(self) + 0x3cu);
    botw::abi::call<void>(0x025ff1a0u, self);
}

bool handleMessage_EnemyFortressWait(ksys::act::ai::Ai* self, const ksys::Message* msg) {
    return botw::abi::call<bool>(0x025b21d4u, reinterpret_cast<u8*>(self) + 0x3cu, msg);
}

void enter_EnemyFortressWatchKeepingWait(ksys::act::ai::Ai* self,
                                         ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x025afff4u, reinterpret_cast<u8*>(self) + 0x50u, params);
    botw::abi::call<void>(0x02603858u, self, params);
}

void leave_EnemyFortressWatchKeepingWait(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x02603e70u, self);
    botw::abi::call<void>(0x025b1c10u, reinterpret_cast<u8*>(self) + 0x50u);
}

bool handleMessage_EnemyFortressWatchKeepingWait(ksys::act::ai::Ai* self,
                                                 const ksys::Message* msg) {
    return botw::abi::call<bool>(0x025b21d4u, reinterpret_cast<u8*>(self) + 0x50u, msg);
}

void enter_EnemyHideShootingBattle(ksys::act::ai::Ai* self,
                                   ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x025b574cu, self, params);
}

bool init_EnemyNoticeActiveEnemy(ksys::act::ai::Ai* self, sead::Heap* heap) {
    fieldAt<be<u32>>(self, 0x2cu) = 0xfu;
    fieldAt<be<u32>>(self, 0x30u) = 0x1eu;
    return true;
}

void enter_EnemyNoticeFearfulLastAttacker(ksys::act::ai::Ai* self,
                                          ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x025d18e4u, self, params);
}

void calc_EnemyNoticeFearfulLastAttacker(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x025d1f08u, self);
}

void enter_EnemyNoticeFearfulTarget(ksys::act::ai::Ai* self,
                                    ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x025d18e4u, self, params);
}

void calc_EnemyNoticeFearfulTarget(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x025d1f08u, self);
}

bool handleMessage_EnemyRecognizeTargetBase(ksys::act::ai::Ai* self, const ksys::Message* msg) {
    return botw::abi::call<bool>(0x02b37994u, reinterpret_cast<u8*>(self) + 0x78u, msg);
}

void enter_EnemySearchHorse(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x025eeb5cu, self, params);
}

void enter_EnemySkyArrowAttack(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02590b24u, self, params);
}

void calc_EnemySkyArrowAttack(ksys::act::ai::Ai* self) { botw::abi::call<void>(0x02590b28u, self); }

void enter_EnemySomeIgniteBattle(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x0252e298u, self, params);
}

void enter_EnemySyncAttack(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x025f6c48u, self, params);
    botw::abi::call<void>(0x025f6c9cu, self);
    fieldAt<u8>(self, 0x69u) = 0x0u;
}

void leave_EnemySyncAttack(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x025f7144u, self);
    botw::abi::call<void>(0x025f778cu, self);
}

void enter_EnemyTargetInAreaSelect(ksys::act::ai::Ai* self,
                                   ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x029221e0u, self, params);
}

void calc_EnemyTargetInAreaSelect(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x02922240u, self);
}

void enter_EnemyVacuumBombSelect(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x025fd418u, self, params);
}

void calc_EnemyVacuumBombSelect(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x025fd480u, self);
}

void enter_EnemyVacuumChangeItemSelect(ksys::act::ai::Ai* self,
                                       ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x025fcc10u, self, params);
}

void calc_EnemyVacuumChangeItemSelect(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x025fcc14u, self);
}

void enter_EnemyWaitViewItem(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x025fec54u, self, 0x1u);
}

void enter_EnemyWarnNoticeEndChase(ksys::act::ai::Ai* self,
                                   ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02601254u, self, params);
    fieldAt<u8>(self, 0xe0u) = 0x0u;
}

void enter_EquipShieldEnemySearchWeapon(ksys::act::ai::Ai* self,
                                        ksys::act::ai::InlineParamPack* params) {
    fieldAt<u8>(self, 0x5c4u) = 0x0u;
    botw::abi::call<void>(0x025e97c0u, self, params);
}

void enter_EscapeFromTargetFrontRandomDir(ksys::act::ai::Ai* self,
                                          ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02606a5cu, self, params);
}

void calc_EscapeFromTargetFrontRandomDir(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x02606ea8u, self);
}

void calc_EscapeOrWaitSelect(ksys::act::ai::Ai* self) {}

void enter_EternalPlayerTarget(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02609758u, self, 0x1u);
}

void enter_EventTimeRoot(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    aiChangeChildRaw(self, rodataStr<0x100f5e50u>(""), nullptr);
}

void calc_EventTimeRoot(ksys::act::ai::Ai* self) {}

void enter_ExceededImpulseCheck(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x0260a328u, self, params);
}

bool init_FirstSelect(ksys::act::ai::Ai* self, sead::Heap* heap) {
    fieldAt<u8>(self, 0x24u) = 0x1u;
    return true;
}

void calc_FirstSelect(ksys::act::ai::Ai* self) {}

void calc_FishRoot(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x0260e940u, self);
    botw::abi::call<void>(0x025348c4u, self);
    botw::abi::call<void>(0x0260ebc0u, self);
    botw::abi::call<void>(0x0260fb00u, self);
}

void enter_FixableLiftable(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x028a4cb0u, self, params);
}

void enter_FlyingEnemyBackKeepMove(ksys::act::ai::Ai* self,
                                   ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02616934u, self, params);
}

void calc_FlyingEnemyBackKeepMove(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x02617c88u, self);
}

void enter_FlyingEnemyDiagonallyKeepMove(ksys::act::ai::Ai* self,
                                         ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x0261963cu, self, params);
}

void calc_FlyingEnemyDiagonallyKeepMove(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x0261976cu, self);
}

void enter_FlyingEnemyFindPlayer(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02592a30u, self, params);
}

void calc_FlyingEnemyFindPlayer(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x02593bd4u, self);
}

void enter_FlyingEnemyFrontKeepMove(ksys::act::ai::Ai* self,
                                    ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02616934u, self, params);
}

void calc_FlyingEnemyFrontKeepMove(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x02617c88u, self);
}

void enter_FlyInsectRoam(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    fieldAt<u8>(self, 0x5cu) = 0x0u;
    botw::abi::call<void>(0x02619c98u, self, params);
    fieldAt<be<f32>>(self, 0x54u) = -1.0f;
    fieldAt<be<f32>>(self, 0x50u) = 30.0f;
    fieldAt<be<f32>>(self, 0x4cu) = 30.0f;
}

void enter_ForestGiantBattle(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02596638u, self, params);
}

void calc_ForestGiantBattle(ksys::act::ai::Ai* self) { botw::abi::call<void>(0x02596facu, self); }

void enter_ForestGiantBattleMove(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    fieldAt<be<u32>>(self, 0x44u) = 0xau;
    fieldAt<be<u32>>(self, 0x48u) = 0xau;
    fieldAt<be<f32>>(self, 0x40u) = 10.0f;
    botw::abi::call<void>(0x029665e8u, self, params);
}

void calc_ForestGiantClosestAttackSelect(ksys::act::ai::Ai* self) {}

void enter_ForestGiantFindPlayer(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02653028u, self, params);
}

void enter_ForestGiantNoticeSound(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x025cf1c8u, self, params);
}

void calc_ForestGiantNoticeSound(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x025cf360u, self);
}

void enter_ForestGiantReaction(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x025a1ce8u, self, params);
}

void calc_ForestGiantReaction(ksys::act::ai::Ai* self) { botw::abi::call<void>(0x025a0444u, self); }

void leave_ForestGiantRoot(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x02b30174u, reinterpret_cast<u8*>(self) + 0x15cu);
    botw::abi::call<void>(0x025e83d8u, self);
}

void enter_ForestGiantStoneShootBattle(ksys::act::ai::Ai* self,
                                       ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02902418u, self, params);
}

void enter_Fork2AIUpperLowerBody(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x0315a3b0u, self, params);
}

void enter_ForkActionAndJoin(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    aiChangeChildRaw(self, rodataStr<0x100fa4d0u>(""), params);
}

void enter_ForkBeastGanonRoot(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x0315a3b0u, self, params);
}

void calc_GameDataFlagSelector(ksys::act::ai::Ai* self) {}

bool init_GanonBattleOnFloorRoot(ksys::act::ai::Ai* self, sead::Heap* heap) {
    fieldAt<be<f32>>(self, 0x30u) = 900.0f;
    fieldAt<u8>(self, 0x38u) = 0x0u;
    fieldAt<be<f32>>(self, 0x2cu) = 900.0f;
    fieldAt<be<f32>>(self, 0x34u) = -1.0f;
    return true;
}

bool init_GanonBattleOnWallRoot(ksys::act::ai::Ai* self, sead::Heap* heap) {
    fieldAt<be<f32>>(self, 0x44u) = 900.0f;
    fieldAt<be<f32>>(self, 0x48u) = -1.0f;
    fieldAt<be<f32>>(self, 0x40u) = 900.0f;
    return true;
}

void calc_GanonBeamOnWall(ksys::act::ai::Ai* self) { botw::abi::call<void>(0x0272470cu, self); }

void enter_GanonBeastDying(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x0263b030u, self, params);
}

void enter_GanonFarAttackRootOnWall(ksys::act::ai::Ai* self,
                                    ksys::act::ai::InlineParamPack* params) {
    fieldAt<be<u32>>(self, 0x2cu) = 0x0u;
    botw::abi::call<void>(0x0263c7f8u, self, params);
}

void enter_GanonGrudgeNormal(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x025c2408u, self, params);
}

void enter_GanonRecognizeRoot(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    aiChangeChildRaw(self, rodataStr<0x100fea1cu>(""), nullptr);
}

void enter_GanonThrowMultiActorRoot(ksys::act::ai::Ai* self,
                                    ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02647d90u, self, params);
}

void calc_GanonThrowMultiActorRoot(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x02647fd8u, self);
}

void enter_GanonWeaponAttackOnFloor(ksys::act::ai::Ai* self,
                                    ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x0264b7a4u, self, params);
}

void enter_GetItemBrightBow(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x026513a0u, self, params);
}

void calc_GetItemBrightBow(ksys::act::ai::Ai* self) { botw::abi::call<void>(0x02651434u, self); }

void enter_GetItemNormal(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02651340u, self, params);
    fieldAt<u8>(self, 0x20u) = 0x1u;
}

void calc_GiantArmorAsWeakPoint(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x02652634u, self);
}

void enter_GiantEscapeFromDamageWater(ksys::act::ai::Ai* self,
                                      ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02653568u, self, params);
    fieldAt<be<f32>>(self, 0x24u) = 60.0f;
    fieldAt<be<f32>>(self, 0x20u) = 60.0f;
    fieldAt<be<f32>>(self, 0x28u) = -1.0f;
    aiChangeChildRaw(self, rodataStr<0x10100de4u>(""), nullptr);
}

void enter_GiantNavMoveWithFirstAction(ksys::act::ai::Ai* self,
                                       ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02654838u, self, params);
}

void calc_GiantRoamSelect(ksys::act::ai::Ai* self) {}

void enter_GiantSleepReaction(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    fieldAt<u8>(self, 0x20u) = 0x0u;
    aiChangeChildRaw(self, rodataStr<0x1010179cu>(""), nullptr);
}

void calc_GiantStoneShootAngrySelect(ksys::act::ai::Ai* self) {}

void enter_GolemFindPlayer(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02653028u, self, params);
}

void enter_GolemFireREnemyBattle(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02596638u, self, params);
}

void enter_GolemNormal(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x025c2408u, self, params);
}

void leave_GolemNormal(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x0265b648u, self);
    botw::abi::call<void>(0x025c6c00u, self);
}

void calc_GolemPartRoot(ksys::act::ai::Ai* self) { botw::abi::call<void>(0x02874f5cu, self); }

void enter_GolemRWeakPointRoot(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02666568u, self, params);
}

void calc_GolemRWeakPointRoot(ksys::act::ai::Ai* self) { botw::abi::call<void>(0x02666644u, self); }

void enter_GoronCannon(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x025124b4u, self, params);
    botw::abi::call<void>(0x02669a8cu, self);
}

void enter_GoronHeroSoulGiftRoot(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    fieldAt<be<f32>>(self, 0x68u) = 0.0f;
    fieldAt<be<f32>>(self, 0x6cu) = 0.3333333432674408f;
    fieldAt<be<f32>>(self, 0x64u) = 0.0f;
    botw::abi::call<void>(0x026a801cu, self, params);
}

void leave_GrudgeEyeball(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x02670c0cu, self);
    botw::abi::call<void>(0x02671288u, self);
}

void enter_GuardianBattleBeamAttack(ksys::act::ai::Ai* self,
                                    ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02674a80u, self, params);
    botw::abi::call<void>(0x030ea2e0u, self);
}

void calc_GuardianBattleBeamAttack(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x02674a84u, self);
}

void calc_GuardianBezierRailMove(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x0284bd88u, self);
}

void leave_GuardianCloseBattle(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x02674a88u, self);
    botw::abi::call<void>(0x02674fb8u, self, 0x0u);
}

void enter_GuardianDown(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02674a80u, self, params);
}

void calc_GuardianDown(ksys::act::ai::Ai* self) { botw::abi::call<void>(0x02674a84u, self); }

void enter_GuardianMini2ndBattle(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x0267e758u, self, params);
}

bool init_GuardianMini2ndBattleAttack(ksys::act::ai::Ai* self, sead::Heap* heap) {
    botw::abi::call<void>(0x0267d10cu, self, heap);
    return true;
}

void enter_GuardianMini2ndBattleAttack(ksys::act::ai::Ai* self,
                                       ksys::act::ai::InlineParamPack* params) {
    fieldAt<be<f32>>(self, 0x4cu) = 0.0f;
    fieldAt<be<f32>>(self, 0x50u) = -1.0f;
    fieldAt<be<f32>>(self, 0x48u) = 0.0f;
    botw::abi::call<void>(0x0267d304u, self, params);
}

void leave_GuardianMini2ndBattleAttack(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x0267da64u, self);
    botw::abi::call<void>(0x0267da74u, self);
    botw::abi::call<void>(0x0267d5dcu, self);
}

bool init_GuardianMiniBattle(ksys::act::ai::Ai* self, sead::Heap* heap) {
    fieldAt<be<u32>>(self, 0xa8u) = 0x64u;
    return true;
}

bool handleMessage_GuardianMiniBattle(ksys::act::ai::Ai* self, const ksys::Message* msg) {
    return botw::abi::call<bool>(0x02b35adcu, reinterpret_cast<u8*>(self) + 0xacu, msg);
}

void enter_GuardianMiniBeam(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x028a1fb8u, self, params);
}

void enter_GuardianMiniBeamAttackMove(ksys::act::ai::Ai* self,
                                      ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02685324u, self, params);
}

void enter_GuardianMiniBeamAttackNoWait(ksys::act::ai::Ai* self,
                                        ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02683048u, self, params);
    fieldAt<u8>(self, 0x1b4u) = 0x1u;
}

void enter_GuardianMiniBlownOff(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02688770u, self, params);
}

void calc_GuardianMiniBlownOff(ksys::act::ai::Ai* self) {}

void enter_GuardianMiniChangeWeapon(ksys::act::ai::Ai* self,
                                    ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02688f6cu, self, params);
    botw::abi::call<void>(0x02688fb8u, self);
}

void leave_GuardianMiniChangeWeapon(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x02689a84u, self);
    botw::abi::call<void>(0x02689a94u, self);
}

void enter_GuardianMiniGroggy(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    fieldAt<u8>(self, 0x45u) = 0x0u;
    botw::abi::call<void>(0x0268ba6cu, self, params);
}

void leave_GuardianMiniOnNoNavMesh(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0x24u);
}

void enter_GuardianMiniRangeKeepMove(ksys::act::ai::Ai* self,
                                     ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x025d9580u, self, params);
}

void enter_GuardianMiniReaction(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    fieldAt<be<u32>>(self, 0x88u) = 0xffffffffu;
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0x8cu, params);
    botw::abi::call<void>(0x025a1ce8u, self, params);
}

void enter_GuardianMiniRollingAttackMove(ksys::act::ai::Ai* self,
                                         ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x025d9580u, self, params);
    fieldAt<u8>(self, 0x156u) = 0x0u;
    fieldAt<u8>(self, 0x155u) = 0x0u;
    fieldAt<be<f32>>(self, 0x134u) = 0.0f;
    fieldAt<be<f32>>(self, 0x140u) = 0.0f;
    fieldAt<u8>(self, 0x218u) = 0x0u;
    fieldAt<be<f32>>(self, 0x13cu) = 0.0f;
    fieldAt<u8>(self, 0x1cdu) = 0x0u;
    fieldAt<be<f32>>(self, 0x144u) = -1.0f;
    fieldAt<u8>(self, 0x154u) = 0x0u;
    fieldAt<u8>(self, 0x1ccu) = 0x0u;
    fieldAt<be<f32>>(self, 0x130u) = 0.0f;
    fieldAt<be<f32>>(self, 0x138u) = -1.0f;
    botw::abi::call<void>(0x02693accu, self);
    botw::abi::call<void>(0x02693c04u, self);
    botw::abi::call<void>(0x02693d1cu, self);
}

void enter_GuardianMiniTargetOnScalffold(ksys::act::ai::Ai* self,
                                         ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x0269eb38u, self, 0x1u);
}

void enter_GuardianMiniViewWait(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x0295f628u, self, params);
}

void calc_GuardianMiniViewWait(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x0295f69cu, self);
}

void calc_GuardianWait(ksys::act::ai::Ai* self) { botw::abi::call<void>(0x02674a84u, self); }

void enter_GyroActivateTerminal(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x026a5cc0u, self, params);
    fieldAt<u8>(self, 0x4cu) = 0x0u;
}

void leave_HiddenOctarockFindPlayer(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x026abcd0u, self, 0x0u);
}

void enter_HiddenOctarockSearchTarget(ksys::act::ai::Ai* self,
                                      ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x026ae7e8u, self, params);
}

void enter_HorseCheckLineOfSightSelector(ksys::act::ai::Ai* self,
                                         ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x0253b478u, self, params);
}

void calc_HorseCheckLineOfSightSelector(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x0253b674u, self);
}

void enter_HorsePrevRiddenStatusSelector(ksys::act::ai::Ai* self,
                                         ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x026bd0ecu, self, params);
}

void enter_HorseRideChargeAttack(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    fieldAt<u8>(self, 0x58u) = 0x0u;
    fieldAt<be<f32>>(self, 0x5cu) = 8.0f;
    fieldAt<be<f32>>(self, 0x60u) = 8.0f;
    fieldAt<be<f32>>(self, 0x64u) = -1.0f;
    botw::abi::call<void>(0x026c11ccu, self, params);
}

void enter_HorseRideChaseBattleAttackMove(ksys::act::ai::Ai* self,
                                          ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x026c32d8u, self, params);
}

void enter_HorseRideChaseBattleMove(ksys::act::ai::Ai* self,
                                    ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x026c32d8u, self, params);
}

void enter_HorseRideEnemyBattle(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02596638u, self, params);
}

void enter_HorseRideEnemyFindPlayer(ksys::act::ai::Ai* self,
                                    ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02592a30u, self, params);
}

void enter_HorseRideShooterFindPlayer(ksys::act::ai::Ai* self,
                                      ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x028a68a8u, self, params);
}

void calc_HorseRideShooterFindPlayer(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x028a68acu, self);
}

void enter_IncredibleAction(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x026d0460u, self, 0x1u);
    fieldAt<u8>(self, 0x50u) = 0x0u;
    aiChangeChildRaw(self, rodataStr<0x10113158u>(""), params);
}

void leave_IncredibleAction(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x026d0460u, self, 0x0u);
}

void calc_InitFromInCarryBoxSelect(ksys::act::ai::Ai* self) {}

void enter_InsectEscape(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x026d21d4u, self, params);
}

void enter_InsectFairyRoot(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x026d438cu, self, params);
}

void leave_InvisibleKorokRailMove(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x026ef160u, self);
    botw::abi::call<void>(0x0383f67cu, reinterpret_cast<u8*>(self) + 0x7cu);
}

void calc_InWaterKeepSelect(ksys::act::ai::Ai* self) { botw::abi::call<void>(0x026d8500u, self); }

void enter_JustAvoidFinishWait(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    aiChangeChildRaw(self, rodataStr<0x1011598cu>(""), params);
}

void calc_KakarikoKokkoTimeline(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x026ddcdcu, self);
    botw::abi::call<void>(0x024deb18u, self);
}

void enter_KeeseDieSelect(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x025643acu, self, params);
}

void calc_KeeseDieSelect(ksys::act::ai::Ai* self) { botw::abi::call<void>(0x025643b0u, self); }

void enter_KeeseHangOnCeil(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x026df904u, self, params);
}

void enter_KeeseSwarmNormal(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x025c2408u, self, params);
}

void calc_KeeseSwarmNormal(ksys::act::ai::Ai* self) { botw::abi::call<void>(0x025c6a20u, self); }

void enter_KeeseSwarmRoam(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02546d70u, self, params);
}

void enter_KokkoEscapeAI(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    fieldAt<u8>(self, 0xd8u) = 0x1u;
    botw::abi::call<void>(0x024d2088u, self, params);
    fieldAt<u8>(self, 0xd8u) = 0x0u;
}

void calc_KokkoEscapeAI(ksys::act::ai::Ai* self) { botw::abi::call<void>(0x024d3050u, self); }

void enter_KorokAnswerResponceRoot(ksys::act::ai::Ai* self,
                                   ksys::act::ai::InlineParamPack* params) {
    fieldAt<u8>(self, 0x40u) = 0x0u;
    fieldAt<u8>(self, 0x41u) = 0x0u;
}

void enter_KorokStartStandRoot(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    fieldAt<u8>(self, 0x20u) = 0x0u;
}

void calc_KorokTargetRailMove(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x026f215cu, self);
    botw::abi::call<void>(0x026f2360u, self);
    botw::abi::call<void>(0x026f23c0u, self);
}

void enter_LandHumEnemyFindBaitWeapon(ksys::act::ai::Ai* self,
                                      ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x026f66f8u, self, params);
}

void leave_LandHumEnemyFindPlayer(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x02592d54u, self);
    botw::abi::call<void>(0x026f8144u, self);
}

void enter_LandHumEnemyNormal(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x025c2408u, self, params);
}

void calc_LandHumEnemyNormal(ksys::act::ai::Ai* self) { botw::abi::call<void>(0x025c6a20u, self); }

bool init_Arrow(ksys::act::ai::Ai* self, sead::Heap* heap) {
    botw::abi::call<void>(0x026fcaecu, self, heap);
    return true;
}

void enter_LandHumGourmandEnemyNormal(ksys::act::ai::Ai* self,
                                      ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x026fb108u, self, params);
    botw::abi::call<void>(0x02711fb8u, self);
    fieldAt<be<f32>>(self, 0x2d0u) = 0.0f;
    fieldAt<be<f32>>(self, 0x2d4u) = -1.0f;
    fieldAt<be<f32>>(self, 0x2ccu) = 0.0f;
}

void calc_LandHumGourmandEnemyNormal(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x026fb10cu, self);
}

void enter_LargeCannonRoot(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    aiChangeChildRaw(self, rodataStr<0x1011bbf8u>(""), nullptr);
    fieldAt<u8>(self, 0x2cu) = 0x1u;
}

bool handleMessage_LargeCannonRoot(ksys::act::ai::Ai* self, const ksys::Message* msg) {
    return false;
}

void calc_LastAttackerSpecialActionSelect(ksys::act::ai::Ai* self) {}

void enter_LastBossThunderRoot(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    aiChangeChildRaw(self, rodataStr<0x1011e2a4u>(""), nullptr);
    fieldAt<u8>(self, 0x20u) = 0x0u;
}

void enter_LeaderDistanceSelector(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02728bfcu, self, params);
}

void enter_LeadToTarget(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    fieldAt<u8>(self, 0x5cu) = 0x0u;
    fieldAt<be<f32>>(self, 0x40u) = 0.0f;
    fieldAt<be<f32>>(self, 0x44u) = 0.0f;
    botw::abi::call<void>(0x02729af0u, self, params);
}

void enter_LimitedTimeredActorCreator(ksys::act::ai::Ai* self,
                                      ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x0272ed3cu, self, params);
}

void enter_LinkageEnemyNormal(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x025c2408u, self, params);
}

void enter_LizalfosBreathAttack(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02730f44u, self, params);
}

void enter_LynelArrowAttackSelect(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x027393b8u, self, params);
}

void enter_LynelArrowAttackSelectOnce(ksys::act::ai::Ai* self,
                                      ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x027393b8u, self, params);
}

void calc_LynelArrowAttackSelectOnce(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x0273943cu, self);
}

void calc_LynelArrowBattle(ksys::act::ai::Ai* self) { botw::abi::call<void>(0x02596facu, self); }

void calc_LynelBackStepFromTarget(ksys::act::ai::Ai* self) {}

void enter_LynelDistanceLostCheck(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02565508u, self, params);
}

void calc_LynelDistanceLostCheck(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x02565944u, self);
}

void enter_LynelFindPlayer(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02592a30u, self, params);
}

void calc_LynelFindPlayer(ksys::act::ai::Ai* self) { botw::abi::call<void>(0x02593bd4u, self); }

void enter_LynelNavMoveTarget(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02744ac0u, self, params);
}

void enter_LynelNormal(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x026fb108u, self, params);
}

void enter_LynelNoticeTerror(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x025d18e4u, self, params);
}

void calc_LynelNoticeTerror(ksys::act::ai::Ai* self) { botw::abi::call<void>(0x025d1f08u, self); }

void enter_LynelRepeatAttack(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    fieldAt<be<u32>>(self, 0x2cu) = 0x0u;
    fieldAt<u8>(self, 0x28u) = 0x0u;
    botw::abi::call<void>(0x0274d104u, self, params);
}

void enter_LynelThreeBreathAttack(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02754938u, self, params);
}

void leave_MagicBattle(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x02596e60u, self);
    botw::abi::call<void>(0x0378c734u, reinterpret_cast<u8*>(self) + 0x68u);
}

void enter_MagneGearRoot(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    aiChangeChildRaw(self, rodataStr<0x10124fc0u>(""), nullptr);
}

void enter_MagneGrabbedPartsRangeSelector(ksys::act::ai::Ai* self,
                                          ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02787eecu, self, params);
}

void calc_MagneGrabbedPartsRangeSelector(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x02787ef0u, self);
}

void calc_MagneShaftRoot(ksys::act::ai::Ai* self) { botw::abi::call<void>(0x027594c0u, self); }

void calc_MagneSliderBlockRootThunder(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x027594c0u, self);
}

bool handleMessage_MasterSwordBase100EnemyRoot(ksys::act::ai::Ai* self, const ksys::Message* msg) {
    return botw::abi::call<bool>(0x02b344f4u, reinterpret_cast<u8*>(self) + 0x24u, msg);
}

void leave_MasterSwordRoot(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x02760590u, self);
    botw::abi::call<void>(0x0327d844u, self);
}

void enter_MergedDungeonPartsRoot(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    aiChangeChildRaw(self, rodataStr<0x10126dd0u>(""), nullptr);
}

void calc_MergedDungeonPartsRoot(ksys::act::ai::Ai* self) {}

void calc_MessageReceiveCheck(ksys::act::ai::Ai* self) { botw::abi::call<void>(0x02761eb0u, self); }

void enter_MessageReceiveCheckEveryFrame(ksys::act::ai::Ai* self,
                                         ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02761e2cu, self, params);
}

bool init_MetalObjectFixed(ksys::act::ai::Ai* self, sead::Heap* heap) {
    fieldAt<u8>(self, 0x24u) = 0x1u;
    return true;
}

void enter_MimicEnemyNormal(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x025c2408u, self, params);
}

void enter_MimicryResetCheck(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    aiChangeChildRaw(self, rodataStr<0x101284a0u>(""), params);
}

void enter_MiniGolemReaction(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x025a1ce8u, self, params);
}

void calc_MiniGolemReaction(ksys::act::ai::Ai* self) { botw::abi::call<void>(0x025a0444u, self); }

void enter_MiniGolemRoot(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    fieldAt<u8>(self, 0x1d4u) = 0x0u;
    fieldAt<be<f32>>(self, 0x1dcu) = 0.0f;
    fieldAt<be<f32>>(self, 0x1d8u) = 0.0f;
    fieldAt<be<f32>>(self, 0x1e0u) = 1.0f;
    botw::abi::call<void>(0x02663550u, self, params);
}

void calc_MiniGolemSleep(ksys::act::ai::Ai* self) { botw::abi::call<void>(0x028e8150u, self); }

bool handleMessage_MiniGolemSleep(ksys::act::ai::Ai* self, const ksys::Message* msg) {
    return botw::abi::call<bool>(0x02b33a1cu, reinterpret_cast<u8*>(self) + 0x40u, msg);
}

bool init_MoveLOSFeedback(ksys::act::ai::Ai* self, sead::Heap* heap) {
    fieldAt<be<f32>>(self, 0x30u) = 0.0f;
    fieldAt<be<f32>>(self, 0x34u) = -1.0f;
    fieldAt<be<f32>>(self, 0x2cu) = 0.0f;
    return true;
}

void enter_MoveLOSFeedback(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    fieldAt<be<f32>>(self, 0x2cu) = 0.0f;
    fieldAt<be<f32>>(self, 0x30u) = 0.0f;
    botw::abi::call<void>(0x02775950u, self, params);
}

void enter_NavMoveTargetWithJumpWater(ksys::act::ai::Ai* self,
                                      ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02782028u, self, params);
}

void calc_NearCreateAppearTypeSelect(ksys::act::ai::Ai* self) {}

void enter_NewRangeSelect(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02787d48u, self, params);
}

void enter_NoticePartsRangeSelector(ksys::act::ai::Ai* self,
                                    ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02787eecu, self, params);
}

void calc_NoticePartsRangeSelector(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x02787ef0u, self);
}

void enter_NPCChasePlayerBlueFire(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x027945bcu, self, params);
}

void calc_NPCClerkRoot(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x027ba8d0u, self);
    botw::abi::call<void>(0x02795c88u, self);
}

void enter_NPCGerudoQueenRoot(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x027b8bccu, self, params);
}

void calc_NPCHeartsRoot(ksys::act::ai::Ai* self) { botw::abi::call<void>(0x027ba8d0u, self); }

void enter_NPCTimeline(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x03276d64u, self, params);
}

void enter_OctarockHideEscape(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x027d9428u, self, params);
}

void calc_OctarockHideEscape(ksys::act::ai::Ai* self) { botw::abi::call<void>(0x027d98ecu, self); }

void enter_OctarockReaction(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x025a1ce8u, self, params);
}

void calc_OctarockReaction(ksys::act::ai::Ai* self) { botw::abi::call<void>(0x025a0444u, self); }

void leave_OctarockServiceHideWait(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x027dd9b8u, self);
    botw::abi::call<void>(0x027ddca0u, self);
    botw::abi::call<void>(0x027ddc70u, self, 0x0u);
}

void enter_OffsetTargetPos(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x0291990cu, self, params);
}

void enter_OnCliffViewWait(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x0295f628u, self, params);
}

void calc_OnCliffViewWait(ksys::act::ai::Ai* self) { botw::abi::call<void>(0x0295f69cu, self); }

void enter_OneMemoryMagicBattle(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x027568f4u, self, params);
}

void enter_PartHaveSelect(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x027e56acu, self, params);
}

void enter_PickShootItemRoot(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x027e792cu, self, params);
}

void enter_PipeDrawing(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x027e8240u, self, params);
}

void enter_PrevASSkipSeq(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x0289849cu, self, params);
}

void calc_PrevASSkipSeq(ksys::act::ai::Ai* self) { botw::abi::call<void>(0x02898520u, self); }

void enter_PreyDefWanderAI(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x032c2238u, self, params);
    fieldAt<be<u32>>(self, 0x60u) = 0x0u;
}

void enter_PriestBossActorCloneRoot(ksys::act::ai::Ai* self,
                                    ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x0280b278u, self, params);
}

bool handleMessage_PriestBossActorEnemyRoot(ksys::act::ai::Ai* self, const ksys::Message* msg) {
    botw::abi::call<void>(0x025e85f0u, self, msg);
    return false;
}

void calc_PriestBossActorGiantFouthRoot(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x028047d8u, self);
}

void leave_PriestBossActorNormalMode(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x02807050u, self);
    botw::abi::call<void>(0x028070acu, self);
    botw::abi::call<void>(0x027fea38u, self);
}

void enter_PriestBossActorPhaseSecondStart(ksys::act::ai::Ai* self,
                                           ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x0280bdb8u, self, params);
}

bool init_PriestBossAfterImageRoot(ksys::act::ai::Ai* self, sead::Heap* heap) {
    fieldAt<u8>(self, 0x20u) = 0x0u;
    return true;
}

void enter_PriestBossAttackGrave(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02504eb4u, self, params);
}

void enter_PriestBossBeamExplode(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x0250cbc0u, self, params);
}

void enter_PriestBossBlowoffReadyReaction(ksys::act::ai::Ai* self,
                                          ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x0280f708u, self, params);
}

void calc_PriestBossBlowoffReadyReaction(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x030ea2ccu, self);
}

void enter_PriestBossBowEquiped(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02524174u, self, params);
}

void enter_PriestBossEyeBeamFourth(ksys::act::ai::Ai* self,
                                   ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02815a20u, self, params);
    fieldAt<u8>(self, 0xa0u) = 0x0u;
    fieldAt<u8>(self, 0xa1u) = 0x0u;
    botw::abi::call<void>(0x02817770u, self);
}

void enter_PriestBossEyeBeamStandAim(ksys::act::ai::Ai* self,
                                     ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02818e0cu, self, params);
}

void enter_PriestBossEyeBeamThird(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02815a20u, self, params);
}

void calc_PriestBossFastWarpAttack(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x028da730u, self);
}

void enter_PriestBossIAIAttack(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x026ca048u, self, params);
}

void calc_PriestBossIronBallStageRotate(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x02825decu, self);
}

void enter_PriestBossLineFormationAppear(ksys::act::ai::Ai* self,
                                         ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x0289849cu, self, params);
}

void calc_PriestBossMeta(ksys::act::ai::Ai* self) {}

void calc_PriestBossMetaAIRoot(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x028303d0u, self);
    botw::abi::call<void>(0x02830a00u, self);
    botw::abi::call<void>(0x02830c44u, self);
    botw::abi::call<void>(0x02830f1cu, self);
    botw::abi::call<void>(0x02830facu, self);
    botw::abi::call<void>(0x0283129cu, self);
}

void leave_PriestBossPhase(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x028303d4u, self);
    botw::abi::call<void>(0x02834c08u, self, 0x0u);
}

bool handleMessage_PriestBossPhaseFourth(ksys::act::ai::Ai* self, const ksys::Message* msg) {
    return botw::abi::call<bool>(0x02b4e794u, reinterpret_cast<u8*>(self) + 0x2f8u, msg);
}

void calc_PriestBossPhaseThird(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x028351a8u, self);
}

void calc_PriestBossShadowCloneEnemyRoot(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x02800598u, self);
}

void enter_PriestBossShadowClonesReaction(ksys::act::ai::Ai* self,
                                          ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x025a1ce8u, self, params);
    botw::abi::call<void>(0x0283c854u, self);
}

void calc_PriestBossShadowClonesReaction(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x025a0444u, self);
}

void calc_RailMoveRandomIgnoreStop(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x0284bd88u, self);
}

void enter_RailMoveRndIgnrStopPlayAS(ksys::act::ai::Ai* self,
                                     ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x028488f4u, self, params);
}

void enter_RailMoveWithClose(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x025109d8u, self, params);
}

void enter_RandomSelectThreeAction(ksys::act::ai::Ai* self,
                                   ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x0284cb94u, self, params);
}

void calc_RandomSelectThreeAction(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x0284cce4u, self);
}

bool init_RandomSelectTwoActionBase(ksys::act::ai::Ai* self, sead::Heap* heap) {
    fieldAt<be<u32>>(self, 0x28u) = 0x0u;
    return true;
}

void calc_RangeCheckSeqTwoAction(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x02895950u, self);
}

void enter_RangeHeightSelectTwoAction(ksys::act::ai::Ai* self,
                                      ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02850714u, self, params);
}

void calc_RangeHeightSelectTwoAction(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x02850724u, self);
}

void enter_RangeLineReachSelectTwoAction(ksys::act::ai::Ai* self,
                                         ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02850714u, self, params);
}

void calc_RangeLineReachSelectTwoAction(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x02850724u, self);
}

void enter_ReflectableBulletThrown(ksys::act::ai::Ai* self,
                                   ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02857908u, self, params);
}

void calc_ReflectableBulletThrown(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x02857ec4u, self);
}

void enter_ReflectableIgnitedThrown(ksys::act::ai::Ai* self,
                                    ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02857908u, self, params);
}

void calc_ReflectableIgnitedThrown(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x02857ec4u, self);
}

void enter_RegistedActorNumTwoSelect(ksys::act::ai::Ai* self,
                                     ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x0285843cu, self, params);
}

void calc_RegistedActorNumTwoSelect(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x02858518u, self);
}

void enter_RemainElectricCannonRoot(ksys::act::ai::Ai* self,
                                    ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02714f44u, self, params);
}

void calc_RemainElectricCannonRoot(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x02714f84u, self);
}

void enter_RemainsElectricRoot(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02862ffcu, self, params);
}

void enter_RemainsFireBattleStepSelector(ksys::act::ai::Ai* self,
                                         ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x0285db10u, self, params);
    botw::abi::call<void>(0x0285dbf0u, self);
}

void leave_RemainsWaterBattleRoot(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x02b27174u, reinterpret_cast<u8*>(self) + 0x74u);
}

void enter_RemainsWaterRoot(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02862ffcu, self, params);
}

void enter_RemainsWindBatteryAttack(ksys::act::ai::Ai* self,
                                    ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x0267ac68u, self, params);
    aiChangeChildRaw(self, rodataStr<0x10149f98u>(""), nullptr);
}

void enter_RemainsWindRoot(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02862ffcu, self, params);
}

void enter_RememberMesOneActorEnemyRoot(ksys::act::ai::Ai* self,
                                        ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x025e754cu, self, params);
}

void calc_RememberMesOneActorEnemyRoot(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x025e7950u, self);
}

void enter_RepeatByLargeDamage(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    fieldAt<u8>(self, 0x20u) = 0x1u;
    aiChangeChildRaw(self, rodataStr<0x1014aabcu>(""), params);
}

void enter_RestreintTired(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02873810u, self, params);
}

void calc_RodRoot(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x0327d5acu, self);
    botw::abi::call<void>(0x02878150u, self);
    botw::abi::call<void>(0x02877314u, self);
    botw::abi::call<void>(0x02878408u, self);
}

void leave_RodRoot(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x028785ecu, self);
    botw::abi::call<void>(0x0327d844u, self);
    fieldAt<be<u32>>(self, 0xbcu) = 0xffffffffu;
}

void enter_RuinGuardianRoot(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    fieldAt<u8>(self, 0x28u) = 0x0u;
}

void calc_SandfallWithSound(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x0287bbbcu, self);
    botw::abi::call<void>(0x0287be14u, self);
}

void enter_SandwormLost(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    fieldAt<u8>(self, 0x38u) = 0x0u;
    botw::abi::call<void>(0x025ba6d4u, self, params);
}

void enter_SandwormNavSearchWait(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02883f48u, self, params);
}

void enter_SandwormNormal(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02507c28u, self, params);
}

void calc_SandwormNormal(ksys::act::ai::Ai* self) { botw::abi::call<void>(0x02507d14u, self); }

void enter_SandwormNoticeSound(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x028858bcu, self, params);
    botw::abi::call<void>(0x02885950u, self);
}

void calc_SandwormReaction(ksys::act::ai::Ai* self) { botw::abi::call<void>(0x025a0444u, self); }

void enter_SandwormRNormal(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02884bf8u, self, params);
}

void calc_SandwormRNormal(ksys::act::ai::Ai* self) { botw::abi::call<void>(0x02884bfcu, self); }

void enter_SandwormStun(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x0288c78cu, self, params);
}

void enter_SeqAtHitAction(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x0289849cu, self, params);
    fieldAt<u8>(self, 0x2cu) = 0x0u;
}

void enter_SeqCloseDistTwoAction(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x0289849cu, self, params);
    fieldAt<u8>(self, 0x38u) = 0x0u;
}

void enter_SeqGroundHit(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    aiChangeChildRaw(self, rodataStr<0x1014f750u>(""), params);
}

void enter_SeqGroundHitAssassinBoss(ksys::act::ai::Ai* self,
                                    ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02890c14u, self, params);
    fieldAt<be<u32>>(self, 0x2cu) = 0x0u;
}

void enter_SeqIfElseAction(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    aiChangeChildRaw(self, rodataStr<0x1014fbe8u>(""), params);
}

void enter_SeqIfFailAction(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    aiChangeChildRaw(self, rodataStr<0x1014fda4u>(""), params);
}

void enter_SeqOctarockAttack(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x028964bcu, self, params);
    botw::abi::call<void>(0x02892f64u, self, 0x1u);
}

void calc_SeqOctarockWigReaction(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x02896510u, self);
}

void leave_SeqPredictOctarockAttack(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x028937fcu, self, 0x0u);
}

void enter_SeqTimeredAction(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    aiChangeChildRaw(self, rodataStr<0x10150df8u>(""), params);
    fieldAt<be<f32>>(self, 0x24u) = 0.0f;
}

void enter_SeqTimeredPlusRandomTwoAction(ksys::act::ai::Ai* self,
                                         ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x0289750cu, self, params);
}

void calc_SeqTimeredPlusRandomTwoAction(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x028976bcu, self);
}

void enter_SeqTrgPartsNotice(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x0289849cu, self, params);
}

void enter_SeqTwoLineReachableTargetAction(ksys::act::ai::Ai* self,
                                           ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02898cb8u, self, params);
}

void calc_SeqTwoLineReachableTargetAction(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x02898cc8u, self);
}

void enter_SeqTwoWeakPointOnFirstDo(ksys::act::ai::Ai* self,
                                    ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x0289849cu, self, params);
}

void calc_SeqTwoWeakPointOnFirstDo(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x02898520u, self);
}

void enter_SetPartBind(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02899c44u, self, params);
    aiChangeChildRaw(self, rodataStr<0x10151ce0u>(""), params);
}

void enter_SetTargetPosForFlyThroughMove(ksys::act::ai::Ai* self,
                                         ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x0289b5a4u, self, params);
}

void enter_ShootingEnemyBattle(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02596638u, self, params);
    fieldAt<u8>(self, 0x60u) = 0x0u;
    fieldAt<be<u32>>(self, 0x5cu) = 0x0u;
}

void enter_ShootingEnemyFindPlayer(ksys::act::ai::Ai* self,
                                   ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x028a68a8u, self, params);
    fieldAt<be<f32>>(self, 0xecu) = 0.0f;
    fieldAt<be<f32>>(self, 0xf0u) = -1.0f;
    fieldAt<be<f32>>(self, 0xe8u) = 0.0f;
}

void enter_SignalSendingMagneStickAcceptor(ksys::act::ai::Ai* self,
                                           ksys::act::ai::InlineParamPack* params) {
    aiChangeChildRaw(self, rodataStr<0x1015303cu>(""), nullptr);
}

void enter_SimpleEnemyNormal(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x025c2408u, self, params);
}

void calc_SimpleEnemyNormal(ksys::act::ai::Ai* self) { botw::abi::call<void>(0x025c6a20u, self); }

void enter_SimpleLineBeam(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    fieldAt<be<u16>>(self, 0x68u) = 0x0u;
    aiChangeChildRaw(self, rodataStr<0x10153fa4u>(""), nullptr);
}

void enter_SimpleShootingEnemyFindPlayer(ksys::act::ai::Ai* self,
                                         ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02592a30u, self, params);
}

void calc_SimpleShootingEnemyFindPlayer(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x02593bd4u, self);
}

void enter_SiteBossArrowRainAttack(ksys::act::ai::Ai* self,
                                   ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x028c334cu, self, params);
    fieldAt<u8>(self, 0x390u) = 0x0u;
    fieldAt<be<f32>>(self, 0x39cu) = -1.0f;
    fieldAt<be<f32>>(self, 0x398u) = 25.0f;
    fieldAt<be<f32>>(self, 0x394u) = 25.0f;
}

void calc_SiteBossBigFlameBall(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x028b18a0u, self);
}

void enter_SiteBossGaleArrowRoot(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x0297c6a0u, self, params);
}

void calc_SiteBossGaleArrowRoot(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x0297cb24u, self);
}

void enter_SiteBossPierceBulletAttack(ksys::act::ai::Ai* self,
                                      ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x028caf1cu, self, params);
    fieldAt<u8>(self, 0x214u) = 0x0u;
}

void calc_SiteBossReflectArrowRoot(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x028c36c0u, self);
    botw::abi::call<void>(0x028cb23cu, self);
}

bool init_SiteBossSpearLifeSelector(ksys::act::ai::Ai* self, sead::Heap* heap) {
    fieldAt<be<u32>>(self, 0x28u) = 0x0u;
    return true;
}

void calc_SiteBossSwordRailApproach(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x028da730u, self);
}

void enter_SiteBossSwordWeapon(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x0253de28u, self, params);
    fieldAt<u8>(self, 0xb0u) = 0x0u;
}

void calc_SiteBossSwordWeapon(ksys::act::ai::Ai* self) { botw::abi::call<void>(0x0253e4a8u, self); }

void enter_SiteBossThrowIceRoot(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x028e59acu, self, params);
}

void enter_SleepBedRoot(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x028e73f8u, self, params);
}

void enter_SnowBallNormal(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02614d74u, self, params);
}

void enter_SnowOctarockBattle(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    fieldAt<be<u32>>(self, 0x5cu) = 0x0u;
    botw::abi::call<void>(0x02596638u, self, params);
}

void calc_StalEnemyReaction(ksys::act::ai::Ai* self) { botw::abi::call<void>(0x025a0444u, self); }

void leave_StalEnemySleep(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x028e8524u, self);
    fieldAt<u8>(self, 0x50u) = 0x0u;
}

void calc_StalGiantEnemyReaction(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x02622064u, self);
}

void enter_StoneOctarockBattle(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x0289d43cu, self, params);
}

void calc_StoneOctarockBattle(ksys::act::ai::Ai* self) { botw::abi::call<void>(0x0289d474u, self); }

void enter_StoneOctarockGuardNearTarget(ksys::act::ai::Ai* self,
                                        ksys::act::ai::InlineParamPack* params) {
    fieldAt<u8>(self, 0x68u) = 0x0u;
    botw::abi::call<void>(0x026d5be8u, self, params);
}

void calc_SwarmRoot(ksys::act::ai::Ai* self) { botw::abi::call<void>(0x025e7950u, self); }

void enter_SwimEnemyFindPlayer(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02592a30u, self, params);
}

void enter_SwimEnemyNormal(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x025c2408u, self, params);
    botw::abi::call<void>(0x02910b1cu, self, 0x1u);
}

void calc_SwimEnemyNormal(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x025c6a20u, self);
    botw::abi::call<void>(0x02910c0cu, self);
}

void leave_SwimEnemyNormal(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x025c6c00u, self);
    botw::abi::call<void>(0x02910b1cu, self, 0x0u);
}

void enter_SwitchDistance(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02912974u, self, params);
}

void calc_SwitchDistance(ksys::act::ai::Ai* self) { botw::abi::call<void>(0x029129e8u, self); }

void enter_SwitchElectric(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02913758u, self, params);
}

void enter_SwitchHitOnce(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02913d50u, self, params);
}

void enter_SwitchLinkTagCheck(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02912974u, self, params);
}

void calc_SwitchLinkTagCheck(ksys::act::ai::Ai* self) { botw::abi::call<void>(0x029129e8u, self); }

void enter_SwitchTimeLag(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    fieldAt<be<f32>>(self, 0x24u) = 0.0f;
}

void enter_SwitchTimeLimited(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02915a4cu, self, params);
}

void enter_TargetAbsolutePos(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x0291990cu, self, params);
}

void calc_TargetAbsolutePos(ksys::act::ai::Ai* self) { botw::abi::call<void>(0x029199ccu, self); }

void enter_TargetActorDistanceSelect(ksys::act::ai::Ai* self,
                                     ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x0291f388u, self, params);
}

void enter_TargetBaitTypeSelect(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x0291c06cu, self, params);
}

void enter_TargetBeatGetDrop(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x0291c938u, self, params);
    fieldAt<u8>(self, 0x48u) = 0x0u;
}

void enter_TargetDynamicActorPos(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x0291990cu, self, params);
}

void calc_TargetDynamicActorPos(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x029199ccu, self);
}

void calc_TargetElevationGapSelect(ksys::act::ai::Ai* self) {}

void enter_TargetHomeDir(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x0291990cu, self, params);
}

void calc_TargetHomeDir(ksys::act::ai::Ai* self) { botw::abi::call<void>(0x029199ccu, self); }

void enter_TargetHomePos(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x0291990cu, self, params);
}

void calc_TargetHomePos(ksys::act::ai::Ai* self) { botw::abi::call<void>(0x029199ccu, self); }

void enter_TargetHomeRangeSelect(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02787eecu, self, params);
}

void calc_TargetHomeRangeSelect(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x02787ef0u, self);
}

void enter_TargetInFanAreaSelect(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x029221e0u, self, params);
}

void calc_TargetInFanAreaSelect(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x02922240u, self);
}

void calc_TargetKnockBackBasePos(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x029199ccu, self);
}

void enter_TargetLastAttackedPos(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x0291990cu, self, params);
}

void calc_TargetLastAttackedPos(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x029199ccu, self);
}

void enter_TargetLastAttackerPos(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x0291990cu, self, params);
}

void calc_TargetLastAttackerPos(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x029199ccu, self);
}

void enter_TargetLastDamagedPos(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x0291990cu, self, params);
}

void calc_TargetLastDamagedPos(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x029199ccu, self);
}

void enter_TargetPartsPos(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x0291990cu, self, params);
}

void calc_TargetPartsPos(ksys::act::ai::Ai* self) { botw::abi::call<void>(0x029199ccu, self); }

void enter_TargetPickedItem(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02550c38u, self, params);
}

void enter_TargetPlayerPos(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x0291990cu, self, params);
}

void calc_TargetPlayerPos(ksys::act::ai::Ai* self) { botw::abi::call<void>(0x029199ccu, self); }

void enter_TargetPosAnchorOffsetSelf(ksys::act::ai::Ai* self,
                                     ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x0291990cu, self, params);
}

void calc_TargetPosAnchorOffsetSelf(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x029199ccu, self);
}

void enter_TargetPosAnchorOffsetTarget(ksys::act::ai::Ai* self,
                                       ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x0291990cu, self, params);
}

void calc_TargetPosAnchorOffsetTarget(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x029199ccu, self);
}

void enter_TargetPosDynParamRotFromCtrPos(ksys::act::ai::Ai* self,
                                          ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x0292bedcu, self, params);
}

void calc_TargetPosDynParamRotFromCtrPos(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x0292bee0u, self);
}

void enter_TargetPosOffsetFromMyPos(ksys::act::ai::Ai* self,
                                    ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x027e0ab8u, self, params);
}

void calc_TargetPosOffsetFromMyPos(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x027e0abcu, self);
}

void calc_TargetPosRotFromMyPos(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x029199ccu, self);
}

void enter_TargetPredictRotSpdTargetPos(ksys::act::ai::Ai* self,
                                        ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x0291990cu, self, params);
}

void calc_TargetPredictRotSpdTargetPos(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x029199ccu, self);
}

void enter_TargetTargetPos(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x0291990cu, self, params);
}

void calc_TargetTargetPos(ksys::act::ai::Ai* self) { botw::abi::call<void>(0x029199ccu, self); }

void calc_TemperatureRandSelect(ksys::act::ai::Ai* self) {}

bool handleMessage_TerminalEnduranceWarpRoot(ksys::act::ai::Ai* self, const ksys::Message* msg) {
    return botw::abi::call<bool>(0x02b344f4u, reinterpret_cast<u8*>(self) + 0x20u, msg);
}

void enter_TiredDistSelect(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02921c5cu, self, params);
}

void calc_TiredDistSelect(ksys::act::ai::Ai* self) { botw::abi::call<void>(0x02921c60u, self); }

void enter_TornadoRoot(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    aiChangeChildRaw(self, rodataStr<0x1016af24u>(""), nullptr);
    botw::abi::call<void>(0x02937c04u, self);
}

void enter_TreasureSpot(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02550c38u, self, params);
}

void enter_TwnObjDlcFlightTrainingTarget(ksys::act::ai::Ai* self,
                                         ksys::act::ai::InlineParamPack* params) {
    aiChangeChildRaw(self, rodataStr<0x1016c900u>(""), nullptr);
    botw::abi::call<void>(0x02945de8u, self);
}

void enter_UnarmedWeaponEquipableEnemyAct(ksys::act::ai::Ai* self,
                                          ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x025e97c0u, self, params);
    fieldAt<u8>(self, 0x5c4u) = 0x0u;
}

void enter_ViewWaitEndWhenAimed(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02935a40u, self, params);
}

void enter_ViewWaitRiskAvoid(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x0295f628u, self, params);
}

void calc_ViewWaitRiskAvoid(ksys::act::ai::Ai* self) { botw::abi::call<void>(0x0295f69cu, self); }

void enter_ViewWaitWithFaceView(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x0295f628u, self, params);
}

void enter_ViewWaitWithInstDynActor(ksys::act::ai::Ai* self,
                                    ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x0295f628u, self, params);
}

void calc_ViewWaitWithInstDynActor(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x0295f69cu, self);
}

void calc_WaistRotEnemyArrowAttack(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x02590b28u, self);
}

void enter_WaitForCloseOrWaterSide(ksys::act::ai::Ai* self,
                                   ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02965628u, self, params);
}

void calc_WaitForCloseOrWaterSide(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x0296562cu, self);
}

void enter_WaitForTargetClose(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x029655c0u, self, params);
}

void enter_WaitPartsSleep(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    aiChangeChildRaw(self, rodataStr<0x1016f9e8u>(""), params);
}

bool init_WarpSafeTagRoot(ksys::act::ai::Ai* self, sead::Heap* heap) {
    fieldAt<u8>(self, 0x3cu) = 0x0u;
    return true;
}

void leave_WarpSafeTagRoot(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x0383f67cu, reinterpret_cast<u8*>(self) + 0x2cu);
}

bool init_WarpTagRoot(ksys::act::ai::Ai* self, sead::Heap* heap) {
    fieldAt<u8>(self, 0x4cu) = 0x0u;
    return true;
}

void leave_WarpTagRoot(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x0383f67cu, reinterpret_cast<u8*>(self) + 0x2cu);
}

void enter_WaterFallWithSound(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x0296b4f0u, self, params);
}

void leave_WaterSurface(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x0296d3b0u, self);
    botw::abi::call<void>(0x0296d228u, self);
}

void enter_WaterSurface4RemainsLava(ksys::act::ai::Ai* self,
                                    ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x0296ba40u, self, params);
}

void calc_WaterSurface4RemainsLava(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x0296ba80u, self);
}

void enter_WeaponSubTypeSelect(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02972a8cu, self, params);
}

void calc_WetSelect(ksys::act::ai::Ai* self) {}

void enter_WillBallFollowAttackWithDynAng(ksys::act::ai::Ai* self,
                                          ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02975a0cu, self, params);
}

void calc_WillBallFollowAttackWithDynAng(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x02975b44u, self);
}

void leave_WindBoxPlace(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x03670340u, reinterpret_cast<u8*>(self) + 0x30u, 0x1u);
}

void enter_WindGeneratorSignal(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x0297bb00u, self, params);
}

void calc_WindGeneratorSignal(ksys::act::ai::Ai* self) { botw::abi::call<void>(0x0297bbb8u, self); }

void enter_WizzrobeBlownOff(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    fieldAt<u8>(self, 0x29u) = 0x0u;
    fieldAt<u8>(self, 0x28u) = 0x0u;
    botw::abi::call<void>(0x0297e644u, self, params);
}

void enter_WizzrobeRoot(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x025e754cu, self, params);
}

void calc_WizzrobeRoot(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x025e7950u, self);
    botw::abi::call<void>(0x02b8291cu, reinterpret_cast<u8*>(self) + 0x148u);
}

void enter_WolfLinkFollowWait(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    aiChangeChildRaw(self, rodataStr<0x10175980u>(""), nullptr);
}

void enter_WolfLinkGoToTarget(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x026b37d4u, self, params);
}

void enter_WolfLinkLeadToTarget(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02729cd4u, self, params);
    fieldAt<u8>(self, 0x64u) = 0x0u;
}

void calc_YunBoCannonBallRoot(ksys::act::ai::Ai* self) { botw::abi::call<void>(0x025329c0u, self); }

bool init_ZoraHeroRelicBattleNormal(ksys::act::ai::Ai* self, sead::Heap* heap) {
    fieldAt<be<u32>>(self, 0x7cu) = 0xffffffffu;
    botw::abi::call<void>(0x029a7b90u, self, heap);
    return true;
}

void enter_ZoraHeroRelicBattleRidePlayer(ksys::act::ai::Ai* self,
                                         ksys::act::ai::InlineParamPack* params) {
    fieldAt<u8>(self, 0x7cu) = 0x0u;
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0x30u, params);
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0x3cu);
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0x24u);
    botw::abi::call<void>(0x029a9f00u, self);
}

void enter_SignalFlowchartRootAI(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    fieldAt<u8>(self, 0x1f0u) = 0x0u;
    fieldAt<u8>(self, 0x1f1u) = 0x0u;
    fieldAt<be<u32>>(self, 0x1f4u) = 0x0u;
}

BOTW_EXPORT(0x024bdc68, &enter_AddCarried);
BOTW_EXPORT(0x024c0218, &enter_AddNodeNodeCarried);
BOTW_EXPORT(0x024c1804, &enter_AddPlayerLargeAttackJustGuard);
BOTW_EXPORT(0x024c3138, &enter_AddViewTargetPos);
BOTW_EXPORT(0x024c313c, &calc_AddViewTargetPos);
BOTW_EXPORT(0x024c5870, &enter_AirOctaReaction);
BOTW_EXPORT(0x024c58b4, &calc_AirOctaReaction);
BOTW_EXPORT(0x024cb0cc, &enter_AlertCreationNestOnTree);
BOTW_EXPORT(0x024cb0d0, &calc_AlertCreationNestOnTree);
BOTW_EXPORT(0x024cb4e8, &enter_AmbushableWeaponShoot);
BOTW_EXPORT(0x024cc0b0, &enter_AnchorRangeSelectTwoAction);
BOTW_EXPORT(0x024cc0b4, &calc_AnchorRangeSelectTwoAction);
BOTW_EXPORT(0x024d12cc, &enter_AnimalEscapeAfterDamage);
BOTW_EXPORT(0x024d12d0, &calc_AnimalEscapeAfterDamage);
BOTW_EXPORT(0x024d4a00, &enter_AnimalFollowTarget);
BOTW_EXPORT(0x024d4a04, &calc_AnimalFollowTarget);
BOTW_EXPORT(0x024dcc28, &enter_AnimalRoamCheckWater);
BOTW_EXPORT(0x024deb18, &calc_AnimalTimelineAI);
BOTW_EXPORT(0x024e1e0c, &enter_AppearFromTargetFrontAfterChase);
BOTW_EXPORT(0x024e2b4c, &enter_AppearFromTargetFrontGround);
BOTW_EXPORT(0x024e2b50, &calc_AppearFromTargetFrontGround);
BOTW_EXPORT(0x024e2dac, &enter_AppearNearTargetOutOfScrnGnd);
BOTW_EXPORT(0x024e2db0, &calc_AppearNearTargetOutOfScrnGnd);
BOTW_EXPORT(0x024e5ba0, &enter_ArrowStickAndPick);
BOTW_EXPORT(0x024ea6b4, &calc_AssassinBossAttackSeq);
BOTW_EXPORT(0x024ec6e4, &enter_AssassinBossEscapeFromTarget);
BOTW_EXPORT(0x024edf44, &enter_AssassinBossFirstBattle);
BOTW_EXPORT(0x024ef0d8, &init_AssassinBossFirstBattleMove);
BOTW_EXPORT(0x024f801c, &enter_AssassinCallSelect);
BOTW_EXPORT(0x024f8020, &calc_AssassinCallSelect);
BOTW_EXPORT(0x024f8bac, &enter_AssassinFieldShooterBattle);
BOTW_EXPORT(0x024f93a8, &enter_AssassinMiddleAzitoDlcRoot);
BOTW_EXPORT(0x024fe150, &enter_AssassinMiddleAzitoRootAccept);
BOTW_EXPORT(0x024fe154, &calc_AssassinMiddleAzitoRootAccept);
BOTW_EXPORT(0x024ff6f8, &calc_AssassinMiddleDlcGrabAdapter);
BOTW_EXPORT(0x025008d4, &enter_AssassinMiddleRoot);
BOTW_EXPORT(0x025018d0, &enter_AssassinRoot);
BOTW_EXPORT(0x025037b8, &enter_AssassinShooterJuniorAzitoRoot);
BOTW_EXPORT(0x025043a0, &calc_ASWeaponRoot);
BOTW_EXPORT(0x0250c7d8, &enter_BeamExplode);
BOTW_EXPORT(0x0250cbf8, &calc_BeamExplodeEitherHit);
BOTW_EXPORT(0x0250d364, &enter_BeamosCarried);
BOTW_EXPORT(0x0250d368, &calc_BeamosCarried);
BOTW_EXPORT(0x0250d83c, &enter_BeeBattle);
BOTW_EXPORT(0x0250d840, &calc_BeeBattle);
BOTW_EXPORT(0x0250dedc, &enter_BeeSwarmFindPlayer);
BOTW_EXPORT(0x0250dee0, &calc_BeeSwarmFindPlayer);
BOTW_EXPORT(0x0251032c, &calc_BeeSwarmRoot);
BOTW_EXPORT(0x02512b38, &leave_BigCannon);
BOTW_EXPORT(0x02514fdc, &enter_BlownOff);
BOTW_EXPORT(0x0251ad08, &enter_BokoblinHoldArrow);
BOTW_EXPORT(0x02525c0c, &enter_BowlPin);
BOTW_EXPORT(0x0252d998, &calc_BoxWaterRoot);
BOTW_EXPORT(0x0252e820, &leave_BreathAttackEnemyBattle);
BOTW_EXPORT(0x025300d4, &enter_BreathEnemyRangeKeepMove);
BOTW_EXPORT(0x02530b1c, &leave_BreathEnemyRangeKeepMove);
BOTW_EXPORT(0x02537b88, &enter_CastleLynelBattle);
BOTW_EXPORT(0x02537b8c, &calc_CastleLynelBattle);
BOTW_EXPORT(0x0253baf8, &enter_ChemicalEnemyFindPlayer);
BOTW_EXPORT(0x0253d300, &enter_ChemicalGiantArmorRoot);
BOTW_EXPORT(0x0253d610, &leave_ChemicalGiantArmorRoot);
BOTW_EXPORT(0x0253d98c, &enter_ChemicalStayObjectRoot);
BOTW_EXPORT(0x0253e4a8, &calc_ChemicalWeaponRoot);
BOTW_EXPORT(0x0253f058, &enter_ChildDeviceReflectArrow);
BOTW_EXPORT(0x025405e4, &enter_ChildFavoriteSelector);
BOTW_EXPORT(0x025405e8, &calc_ChildFavoriteSelector);
BOTW_EXPORT(0x0254313c, &enter_ChuchuDieSelect);
BOTW_EXPORT(0x02543140, &calc_ChuchuDieSelect);
BOTW_EXPORT(0x02548c8c, &enter_CircleMoveFlying);
BOTW_EXPORT(0x02548c90, &calc_CircleMoveFlying);
BOTW_EXPORT(0x025490c0, &enter_CircleMoveInWater);
BOTW_EXPORT(0x0254973c, &enter_CircleMovePos);
BOTW_EXPORT(0x02549740, &calc_CircleMovePos);
BOTW_EXPORT(0x02549d10, &enter_CircleMoveTarget);
BOTW_EXPORT(0x02549d14, &calc_CircleMoveTarget);
BOTW_EXPORT(0x0254b4ec, &enter_CliffCheckToTargetPosDirSelect);
BOTW_EXPORT(0x0254b4f0, &calc_CliffCheckToTargetPosDirSelect);
BOTW_EXPORT(0x0254bb58, &calc_CliffDistanceSelectThreeAction);
BOTW_EXPORT(0x0254fed8, &leave_CollaborationShootingStarRoot);
BOTW_EXPORT(0x02551e14, &enter_ConditionMoveActionSelect);
BOTW_EXPORT(0x02557880, &init_CountSelect);
BOTW_EXPORT(0x02557de0, &enter_CreateActor);
BOTW_EXPORT(0x02559e98, &enter_CreateCarryActor);
BOTW_EXPORT(0x02559e9c, &calc_CreateCarryActor);
BOTW_EXPORT(0x0255a618, &leave_CreationNestOnTree);
BOTW_EXPORT(0x0255abc4, &calc_DamageAttrSelect);
BOTW_EXPORT(0x0255d930, &calc_DeadlyBlowWeaponRoot);
BOTW_EXPORT(0x02560d38, &calc_DgnObj_DLC_CogWheel_Physics_Ctr);
BOTW_EXPORT(0x025610c0, &enter_DgnObj_DLC_CWRotDirSwitch);
BOTW_EXPORT(0x025617d8, &calc_DgnObj_DLC_CW_WithEntityBody00);
BOTW_EXPORT(0x02561b5c, &enter_DgnObj_DLC_DungeonRotateTag);
BOTW_EXPORT(0x02563b20, &enter_DieSelectBombPlus);
BOTW_EXPORT(0x02563b24, &calc_DieSelectBombPlus);
BOTW_EXPORT(0x02563de4, &enter_DieSelectChemicalPlus);
BOTW_EXPORT(0x02563de8, &calc_DieSelectChemicalPlus);
BOTW_EXPORT(0x025643ac, &enter_DieSelectChemShockPlus);
BOTW_EXPORT(0x025643b0, &calc_DieSelectChemShockPlus);
BOTW_EXPORT(0x02564854, &enter_DisplaySelect);
BOTW_EXPORT(0x02566b70, &handleMessage_DoChangeOneTime);
BOTW_EXPORT(0x0256921c, &enter_DomesticNormal);
BOTW_EXPORT(0x0256d928, &enter_DragonElecRoot);
BOTW_EXPORT(0x0256e314, &enter_DragonFireRoot);
BOTW_EXPORT(0x025788a0, &leave_DragonReturn);
BOTW_EXPORT(0x02581ea8, &enter_DrawnWeaponSelector);
BOTW_EXPORT(0x02582410, &enter_DuckRoot);
BOTW_EXPORT(0x02583cfc, &enter_DungeonMoveTagCont);
BOTW_EXPORT(0x02585ce8, &enter_DungeonResetPosTag);
BOTW_EXPORT(0x02587900, &enter_DungeonRotateTag4ElecApp);
BOTW_EXPORT(0x02588228, &calc_DungeonRotateTag4FireApp);
BOTW_EXPORT(0x02589388, &calc_DungeonRotateTag4WindApp);
BOTW_EXPORT(0x0258afd0, &enter_DungeonRotateTagWaterChemical);
BOTW_EXPORT(0x0258bdb0, &enter_DynTargetStoneShootEnemyBattle);
BOTW_EXPORT(0x0258bdb4, &calc_DynTargetStoneShootEnemyBattle);
BOTW_EXPORT(0x0258c44c, &enter_DynTgBreathAttackEnemyBattle);
BOTW_EXPORT(0x0258c450, &calc_DynTgBreathAttackEnemyBattle);
BOTW_EXPORT(0x0258cf98, &enter_EarthReleaseAttack);
BOTW_EXPORT(0x0258d14c, &leave_EarthReleaseAttack);
BOTW_EXPORT(0x0258d760, &enter_ElectricBall);
BOTW_EXPORT(0x02590b24, &enter_EnemyBaseArrowAttack);
BOTW_EXPORT(0x0259828c, &enter_EnemyBattleWithAreaCheck);
BOTW_EXPORT(0x02598290, &calc_EnemyBattleWithAreaCheck);
BOTW_EXPORT(0x0259d394, &calc_EnemyChemicalSelect);
BOTW_EXPORT(0x0259d6ec, &enter_EnemyChemTargetAction);
BOTW_EXPORT(0x0259d6f0, &calc_EnemyChemTargetAction);
BOTW_EXPORT(0x025a2bb8, &calc_EnemyDemoSumonRecgTgt);
BOTW_EXPORT(0x025a9540, &enter_EnemyFindBadStatusFriend);
BOTW_EXPORT(0x025ad1d8, &enter_EnemyFortressChat);
BOTW_EXPORT(0x025aebe4, &leave_EnemyFortressWait);
BOTW_EXPORT(0x025aece4, &handleMessage_EnemyFortressWait);
BOTW_EXPORT(0x025b342c, &enter_EnemyFortressWatchKeepingWait);
BOTW_EXPORT(0x025b357c, &leave_EnemyFortressWatchKeepingWait);
BOTW_EXPORT(0x025b35e4, &handleMessage_EnemyFortressWatchKeepingWait);
BOTW_EXPORT(0x025b5810, &enter_EnemyHideShootingBattle);
BOTW_EXPORT(0x025cc924, &init_EnemyNoticeActiveEnemy);
BOTW_EXPORT(0x025cde88, &enter_EnemyNoticeFearfulLastAttacker);
BOTW_EXPORT(0x025cde8c, &calc_EnemyNoticeFearfulLastAttacker);
BOTW_EXPORT(0x025ce30c, &enter_EnemyNoticeFearfulTarget);
BOTW_EXPORT(0x025ce310, &calc_EnemyNoticeFearfulTarget);
BOTW_EXPORT(0x025e0c54, &handleMessage_EnemyRecognizeTargetBase);
BOTW_EXPORT(0x025eebe8, &enter_EnemySearchHorse);
BOTW_EXPORT(0x025f517c, &enter_EnemySkyArrowAttack);
BOTW_EXPORT(0x025f5180, &calc_EnemySkyArrowAttack);
BOTW_EXPORT(0x025f5974, &enter_EnemySomeIgniteBattle);
BOTW_EXPORT(0x025f6dc0, &enter_EnemySyncAttack);
BOTW_EXPORT(0x025f77f4, &leave_EnemySyncAttack);
BOTW_EXPORT(0x025f9424, &enter_EnemyTargetInAreaSelect);
BOTW_EXPORT(0x025f9428, &calc_EnemyTargetInAreaSelect);
BOTW_EXPORT(0x025fcc10, &enter_EnemyVacuumBombSelect);
BOTW_EXPORT(0x025fcc14, &calc_EnemyVacuumBombSelect);
BOTW_EXPORT(0x025fcf28, &enter_EnemyVacuumChangeItemSelect);
BOTW_EXPORT(0x025fcf2c, &calc_EnemyVacuumChangeItemSelect);
BOTW_EXPORT(0x025fef10, &enter_EnemyWaitViewItem);
BOTW_EXPORT(0x025ffbc0, &enter_EnemyWarnNoticeEndChase);
BOTW_EXPORT(0x0260502c, &enter_EquipShieldEnemySearchWeapon);
BOTW_EXPORT(0x02607808, &enter_EscapeFromTargetFrontRandomDir);
BOTW_EXPORT(0x0260780c, &calc_EscapeFromTargetFrontRandomDir);
BOTW_EXPORT(0x02608f54, &calc_EscapeOrWaitSelect);
BOTW_EXPORT(0x02609928, &enter_EternalPlayerTarget);
BOTW_EXPORT(0x02609e78, &enter_EventTimeRoot);
BOTW_EXPORT(0x02609e88, &calc_EventTimeRoot);
BOTW_EXPORT(0x0260a338, &enter_ExceededImpulseCheck);
BOTW_EXPORT(0x0260ab50, &init_FirstSelect);
BOTW_EXPORT(0x0260abec, &calc_FirstSelect);
BOTW_EXPORT(0x02610a90, &calc_FishRoot);
BOTW_EXPORT(0x02614d74, &enter_FixableLiftable);
BOTW_EXPORT(0x02615fcc, &enter_FlyingEnemyBackKeepMove);
BOTW_EXPORT(0x02615fd0, &calc_FlyingEnemyBackKeepMove);
BOTW_EXPORT(0x026162d0, &enter_FlyingEnemyDiagonallyKeepMove);
BOTW_EXPORT(0x026162d4, &calc_FlyingEnemyDiagonallyKeepMove);
BOTW_EXPORT(0x02618910, &enter_FlyingEnemyFindPlayer);
BOTW_EXPORT(0x02618914, &calc_FlyingEnemyFindPlayer);
BOTW_EXPORT(0x0261908c, &enter_FlyingEnemyFrontKeepMove);
BOTW_EXPORT(0x02619090, &calc_FlyingEnemyFrontKeepMove);
BOTW_EXPORT(0x0261a528, &enter_FlyInsectRoam);
BOTW_EXPORT(0x0261d4a0, &enter_ForestGiantBattle);
BOTW_EXPORT(0x0261d4a4, &calc_ForestGiantBattle);
BOTW_EXPORT(0x0261dc4c, &enter_ForestGiantBattleMove);
BOTW_EXPORT(0x0261fcec, &calc_ForestGiantClosestAttackSelect);
BOTW_EXPORT(0x0262009c, &enter_ForestGiantFindPlayer);
BOTW_EXPORT(0x02621848, &enter_ForestGiantNoticeSound);
BOTW_EXPORT(0x0262184c, &calc_ForestGiantNoticeSound);
BOTW_EXPORT(0x02622060, &enter_ForestGiantReaction);
BOTW_EXPORT(0x02622064, &calc_ForestGiantReaction);
BOTW_EXPORT(0x026268bc, &leave_ForestGiantRoot);
BOTW_EXPORT(0x02627aac, &enter_ForestGiantStoneShootBattle);
BOTW_EXPORT(0x026283b0, &enter_Fork2AIUpperLowerBody);
BOTW_EXPORT(0x02628630, &enter_ForkActionAndJoin);
BOTW_EXPORT(0x02628af8, &enter_ForkBeastGanonRoot);
BOTW_EXPORT(0x0262c00c, &calc_GameDataFlagSelector);
BOTW_EXPORT(0x026316f8, &init_GanonBattleOnFloorRoot);
BOTW_EXPORT(0x02632b6c, &init_GanonBattleOnWallRoot);
BOTW_EXPORT(0x026365b4, &calc_GanonBeamOnWall);
BOTW_EXPORT(0x02636840, &enter_GanonBeastDying);
BOTW_EXPORT(0x0263cac8, &enter_GanonFarAttackRootOnWall);
BOTW_EXPORT(0x02642108, &enter_GanonGrudgeNormal);
BOTW_EXPORT(0x02645438, &enter_GanonRecognizeRoot);
BOTW_EXPORT(0x0264a54c, &enter_GanonThrowMultiActorRoot);
BOTW_EXPORT(0x0264a550, &calc_GanonThrowMultiActorRoot);
BOTW_EXPORT(0x0264b918, &enter_GanonWeaponAttackOnFloor);
BOTW_EXPORT(0x02650d90, &enter_GetItemBrightBow);
BOTW_EXPORT(0x02650d94, &calc_GetItemBrightBow);
BOTW_EXPORT(0x026513a0, &enter_GetItemNormal);
BOTW_EXPORT(0x02651d10, &calc_GiantArmorAsWeakPoint);
BOTW_EXPORT(0x02653bd8, &enter_GiantEscapeFromDamageWater);
BOTW_EXPORT(0x026568dc, &enter_GiantNavMoveWithFirstAction);
BOTW_EXPORT(0x02656f34, &calc_GiantRoamSelect);
BOTW_EXPORT(0x02658348, &enter_GiantSleepReaction);
BOTW_EXPORT(0x026589e4, &calc_GiantStoneShootAngrySelect);
BOTW_EXPORT(0x0265a75c, &enter_GolemFindPlayer);
BOTW_EXPORT(0x0265afc8, &enter_GolemFireREnemyBattle);
BOTW_EXPORT(0x0265b5b4, &enter_GolemNormal);
BOTW_EXPORT(0x0265b800, &leave_GolemNormal);
BOTW_EXPORT(0x0265d7e0, &calc_GolemPartRoot);
BOTW_EXPORT(0x026645d0, &enter_GolemRWeakPointRoot);
BOTW_EXPORT(0x026645d4, &calc_GolemRWeakPointRoot);
BOTW_EXPORT(0x02669a9c, &enter_GoronCannon);
BOTW_EXPORT(0x0266f9a4, &enter_GoronHeroSoulGiftRoot);
BOTW_EXPORT(0x026712b4, &leave_GrudgeEyeball);
BOTW_EXPORT(0x02675428, &enter_GuardianBattleBeamAttack);
BOTW_EXPORT(0x0267545c, &calc_GuardianBattleBeamAttack);
BOTW_EXPORT(0x02678fb0, &calc_GuardianBezierRailMove);
BOTW_EXPORT(0x0267a778, &leave_GuardianCloseBattle);
BOTW_EXPORT(0x0267b248, &enter_GuardianDown);
BOTW_EXPORT(0x0267b24c, &calc_GuardianDown);
BOTW_EXPORT(0x0267c65c, &enter_GuardianMini2ndBattle);
BOTW_EXPORT(0x0267d1f4, &init_GuardianMini2ndBattleAttack);
BOTW_EXPORT(0x0267d3d8, &enter_GuardianMini2ndBattleAttack);
BOTW_EXPORT(0x0267daf0, &leave_GuardianMini2ndBattleAttack);
BOTW_EXPORT(0x0267e3c4, &init_GuardianMiniBattle);
BOTW_EXPORT(0x0268154c, &handleMessage_GuardianMiniBattle);
BOTW_EXPORT(0x02682a2c, &enter_GuardianMiniBeam);
BOTW_EXPORT(0x02685444, &enter_GuardianMiniBeamAttackMove);
BOTW_EXPORT(0x02686954, &enter_GuardianMiniBeamAttackNoWait);
BOTW_EXPORT(0x026887c4, &enter_GuardianMiniBlownOff);
BOTW_EXPORT(0x02688a84, &calc_GuardianMiniBlownOff);
BOTW_EXPORT(0x02688fc8, &enter_GuardianMiniChangeWeapon);
BOTW_EXPORT(0x02689ae4, &leave_GuardianMiniChangeWeapon);
BOTW_EXPORT(0x0268bb48, &enter_GuardianMiniGroggy);
BOTW_EXPORT(0x0268eb98, &leave_GuardianMiniOnNoNavMesh);
BOTW_EXPORT(0x0268f0ec, &enter_GuardianMiniRangeKeepMove);
BOTW_EXPORT(0x0268fabc, &enter_GuardianMiniReaction);
BOTW_EXPORT(0x02693dc8, &enter_GuardianMiniRollingAttackMove);
BOTW_EXPORT(0x0269ecf4, &enter_GuardianMiniTargetOnScalffold);
BOTW_EXPORT(0x0269fc84, &enter_GuardianMiniViewWait);
BOTW_EXPORT(0x0269fc88, &calc_GuardianMiniViewWait);
BOTW_EXPORT(0x026a43ac, &calc_GuardianWait);
BOTW_EXPORT(0x026a5d5c, &enter_GyroActivateTerminal);
BOTW_EXPORT(0x026ac298, &leave_HiddenOctarockFindPlayer);
BOTW_EXPORT(0x026ae7f8, &enter_HiddenOctarockSearchTarget);
BOTW_EXPORT(0x026b2ea4, &enter_HorseCheckLineOfSightSelector);
BOTW_EXPORT(0x026b2ea8, &calc_HorseCheckLineOfSightSelector);
BOTW_EXPORT(0x026bd2a0, &enter_HorsePrevRiddenStatusSelector);
BOTW_EXPORT(0x026c129c, &enter_HorseRideChargeAttack);
BOTW_EXPORT(0x026c2454, &enter_HorseRideChaseBattleAttackMove);
BOTW_EXPORT(0x026c2aac, &enter_HorseRideChaseBattleMove);
BOTW_EXPORT(0x026c4600, &enter_HorseRideEnemyBattle);
BOTW_EXPORT(0x026c53e8, &enter_HorseRideEnemyFindPlayer);
BOTW_EXPORT(0x026c7d68, &enter_HorseRideShooterFindPlayer);
BOTW_EXPORT(0x026c7d6c, &calc_HorseRideShooterFindPlayer);
BOTW_EXPORT(0x026d06ac, &enter_IncredibleAction);
BOTW_EXPORT(0x026d0890, &leave_IncredibleAction);
BOTW_EXPORT(0x026d1b68, &calc_InitFromInCarryBoxSelect);
BOTW_EXPORT(0x026d2384, &enter_InsectEscape);
BOTW_EXPORT(0x026d2bc4, &enter_InsectFairyRoot);
BOTW_EXPORT(0x026d7c58, &leave_InvisibleKorokRailMove);
BOTW_EXPORT(0x026d7fe8, &calc_InWaterKeepSelect);
BOTW_EXPORT(0x026dd7cc, &enter_JustAvoidFinishWait);
BOTW_EXPORT(0x026ddf4c, &calc_KakarikoKokkoTimeline);
BOTW_EXPORT(0x026df060, &enter_KeeseDieSelect);
BOTW_EXPORT(0x026df064, &calc_KeeseDieSelect);
BOTW_EXPORT(0x026df96c, &enter_KeeseHangOnCeil);
BOTW_EXPORT(0x026e3ab0, &enter_KeeseSwarmNormal);
BOTW_EXPORT(0x026e3ab4, &calc_KeeseSwarmNormal);
BOTW_EXPORT(0x026e40c4, &enter_KeeseSwarmRoam);
BOTW_EXPORT(0x026e6bbc, &enter_KokkoEscapeAI);
BOTW_EXPORT(0x026e6bf8, &calc_KokkoEscapeAI);
BOTW_EXPORT(0x026e9208, &enter_KorokAnswerResponceRoot);
BOTW_EXPORT(0x026effc4, &enter_KorokStartStandRoot);
BOTW_EXPORT(0x026f2a1c, &calc_KorokTargetRailMove);
BOTW_EXPORT(0x026f67a0, &enter_LandHumEnemyFindBaitWeapon);
BOTW_EXPORT(0x026f9748, &leave_LandHumEnemyFindPlayer);
BOTW_EXPORT(0x026fb108, &enter_LandHumEnemyNormal);
BOTW_EXPORT(0x026fb10c, &calc_LandHumEnemyNormal);
BOTW_EXPORT(0x026fcce8, &init_Arrow);
BOTW_EXPORT(0x02712070, &enter_LandHumGourmandEnemyNormal);
BOTW_EXPORT(0x027120c0, &calc_LandHumGourmandEnemyNormal);
BOTW_EXPORT(0x02714f44, &enter_LargeCannonRoot);
BOTW_EXPORT(0x02715c64, &handleMessage_LargeCannonRoot);
BOTW_EXPORT(0x02716960, &calc_LastAttackerSpecialActionSelect);
BOTW_EXPORT(0x02726e3c, &enter_LastBossThunderRoot);
BOTW_EXPORT(0x02728e04, &enter_LeaderDistanceSelector);
BOTW_EXPORT(0x02729cd4, &enter_LeadToTarget);
BOTW_EXPORT(0x0272ee24, &enter_LimitedTimeredActorCreator);
BOTW_EXPORT(0x0272ffe4, &enter_LinkageEnemyNormal);
BOTW_EXPORT(0x02730f70, &enter_LizalfosBreathAttack);
BOTW_EXPORT(0x02738f84, &enter_LynelArrowAttackSelect);
BOTW_EXPORT(0x027396e4, &enter_LynelArrowAttackSelectOnce);
BOTW_EXPORT(0x027396e8, &calc_LynelArrowAttackSelectOnce);
BOTW_EXPORT(0x02739a58, &calc_LynelArrowBattle);
BOTW_EXPORT(0x0273c1d4, &calc_LynelBackStepFromTarget);
BOTW_EXPORT(0x02741f78, &enter_LynelDistanceLostCheck);
BOTW_EXPORT(0x02741f7c, &calc_LynelDistanceLostCheck);
BOTW_EXPORT(0x02743348, &enter_LynelFindPlayer);
BOTW_EXPORT(0x0274334c, &calc_LynelFindPlayer);
BOTW_EXPORT(0x02746508, &enter_LynelNavMoveTarget);
BOTW_EXPORT(0x02747444, &enter_LynelNormal);
BOTW_EXPORT(0x02748f14, &enter_LynelNoticeTerror);
BOTW_EXPORT(0x02748f18, &calc_LynelNoticeTerror);
BOTW_EXPORT(0x0274d11c, &enter_LynelRepeatAttack);
BOTW_EXPORT(0x027549e0, &enter_LynelThreeBreathAttack);
BOTW_EXPORT(0x02756d44, &leave_MagicBattle);
BOTW_EXPORT(0x02757bc0, &enter_MagneGearRoot);
BOTW_EXPORT(0x02758218, &enter_MagneGrabbedPartsRangeSelector);
BOTW_EXPORT(0x0275821c, &calc_MagneGrabbedPartsRangeSelector);
BOTW_EXPORT(0x02759084, &calc_MagneShaftRoot);
BOTW_EXPORT(0x02759eb4, &calc_MagneSliderBlockRootThunder);
BOTW_EXPORT(0x0275efd4, &handleMessage_MasterSwordBase100EnemyRoot);
BOTW_EXPORT(0x027605bc, &leave_MasterSwordRoot);
BOTW_EXPORT(0x02760fd8, &enter_MergedDungeonPartsRoot);
BOTW_EXPORT(0x02760fe8, &calc_MergedDungeonPartsRoot);
BOTW_EXPORT(0x027618c8, &calc_MessageReceiveCheck);
BOTW_EXPORT(0x027622e8, &enter_MessageReceiveCheckEveryFrame);
BOTW_EXPORT(0x02763b80, &init_MetalObjectFixed);
BOTW_EXPORT(0x02765d4c, &enter_MimicEnemyNormal);
BOTW_EXPORT(0x027678dc, &enter_MimicryResetCheck);
BOTW_EXPORT(0x02768764, &enter_MiniGolemReaction);
BOTW_EXPORT(0x02768768, &calc_MiniGolemReaction);
BOTW_EXPORT(0x02768c44, &enter_MiniGolemRoot);
BOTW_EXPORT(0x02769638, &calc_MiniGolemSleep);
BOTW_EXPORT(0x02769808, &handleMessage_MiniGolemSleep);
BOTW_EXPORT(0x0277592c, &init_MoveLOSFeedback);
BOTW_EXPORT(0x027759f8, &enter_MoveLOSFeedback);
BOTW_EXPORT(0x027847f0, &enter_NavMoveTargetWithJumpWater);
BOTW_EXPORT(0x02786ea4, &calc_NearCreateAppearTypeSelect);
BOTW_EXPORT(0x02787eec, &enter_NewRangeSelect);
BOTW_EXPORT(0x02788b28, &enter_NoticePartsRangeSelector);
BOTW_EXPORT(0x02788b2c, &calc_NoticePartsRangeSelector);
BOTW_EXPORT(0x02794660, &enter_NPCChasePlayerBlueFire);
BOTW_EXPORT(0x02795dec, &calc_NPCClerkRoot);
BOTW_EXPORT(0x027a0064, &enter_NPCGerudoQueenRoot);
BOTW_EXPORT(0x027a0b10, &calc_NPCHeartsRoot);
BOTW_EXPORT(0x027cc244, &enter_NPCTimeline);
BOTW_EXPORT(0x027d89b8, &enter_OctarockHideEscape);
BOTW_EXPORT(0x027d89bc, &calc_OctarockHideEscape);
BOTW_EXPORT(0x027daffc, &enter_OctarockReaction);
BOTW_EXPORT(0x027db000, &calc_OctarockReaction);
BOTW_EXPORT(0x027de588, &leave_OctarockServiceHideWait);
BOTW_EXPORT(0x027e0ab8, &enter_OffsetTargetPos);
BOTW_EXPORT(0x027e2f50, &enter_OnCliffViewWait);
BOTW_EXPORT(0x027e2f54, &calc_OnCliffViewWait);
BOTW_EXPORT(0x027e3754, &enter_OneMemoryMagicBattle);
BOTW_EXPORT(0x027e580c, &enter_PartHaveSelect);
BOTW_EXPORT(0x027e7980, &enter_PickShootItemRoot);
BOTW_EXPORT(0x027e84a8, &enter_PipeDrawing);
BOTW_EXPORT(0x027ebf5c, &enter_PrevASSkipSeq);
BOTW_EXPORT(0x027ebf60, &calc_PrevASSkipSeq);
BOTW_EXPORT(0x027ee6a8, &enter_PreyDefWanderAI);
BOTW_EXPORT(0x027ff044, &enter_PriestBossActorCloneRoot);
BOTW_EXPORT(0x027ff718, &handleMessage_PriestBossActorEnemyRoot);
BOTW_EXPORT(0x02800ee0, &calc_PriestBossActorGiantFouthRoot);
BOTW_EXPORT(0x02809e10, &leave_PriestBossActorNormalMode);
BOTW_EXPORT(0x0280bf5c, &enter_PriestBossActorPhaseSecondStart);
BOTW_EXPORT(0x0280c6c4, &init_PriestBossAfterImageRoot);
BOTW_EXPORT(0x0280ccd8, &enter_PriestBossAttackGrave);
BOTW_EXPORT(0x0280e8b0, &enter_PriestBossBeamExplode);
BOTW_EXPORT(0x0280f86c, &enter_PriestBossBlowoffReadyReaction);
BOTW_EXPORT(0x0280f870, &calc_PriestBossBlowoffReadyReaction);
BOTW_EXPORT(0x0280fbf0, &enter_PriestBossBowEquiped);
BOTW_EXPORT(0x028177cc, &enter_PriestBossEyeBeamFourth);
BOTW_EXPORT(0x02818e68, &enter_PriestBossEyeBeamStandAim);
BOTW_EXPORT(0x0281a008, &enter_PriestBossEyeBeamThird);
BOTW_EXPORT(0x0281b2d8, &calc_PriestBossFastWarpAttack);
BOTW_EXPORT(0x0282412c, &enter_PriestBossIAIAttack);
BOTW_EXPORT(0x0282aff0, &calc_PriestBossIronBallStageRotate);
BOTW_EXPORT(0x0282ba18, &enter_PriestBossLineFormationAppear);
BOTW_EXPORT(0x028303d0, &calc_PriestBossMeta);
BOTW_EXPORT(0x028315d4, &calc_PriestBossMetaAIRoot);
BOTW_EXPORT(0x02835490, &leave_PriestBossPhase);
BOTW_EXPORT(0x028388fc, &handleMessage_PriestBossPhaseFourth);
BOTW_EXPORT(0x0283b74c, &calc_PriestBossPhaseThird);
BOTW_EXPORT(0x0283bd98, &calc_PriestBossShadowCloneEnemyRoot);
BOTW_EXPORT(0x0283c9d4, &enter_PriestBossShadowClonesReaction);
BOTW_EXPORT(0x0283ca08, &calc_PriestBossShadowClonesReaction);
BOTW_EXPORT(0x028488f8, &calc_RailMoveRandomIgnoreStop);
BOTW_EXPORT(0x0284b5e4, &enter_RailMoveRndIgnrStopPlayAS);
BOTW_EXPORT(0x0284bc74, &enter_RailMoveWithClose);
BOTW_EXPORT(0x0284c5b4, &enter_RandomSelectThreeAction);
BOTW_EXPORT(0x0284c5b8, &calc_RandomSelectThreeAction);
BOTW_EXPORT(0x0284d3cc, &init_RandomSelectTwoActionBase);
BOTW_EXPORT(0x0284e990, &calc_RangeCheckSeqTwoAction);
BOTW_EXPORT(0x0284edb8, &enter_RangeHeightSelectTwoAction);
BOTW_EXPORT(0x0284edbc, &calc_RangeHeightSelectTwoAction);
BOTW_EXPORT(0x0284f230, &enter_RangeLineReachSelectTwoAction);
BOTW_EXPORT(0x0284f234, &calc_RangeLineReachSelectTwoAction);
BOTW_EXPORT(0x028550b4, &enter_ReflectableBulletThrown);
BOTW_EXPORT(0x028550b8, &calc_ReflectableBulletThrown);
BOTW_EXPORT(0x02857494, &enter_ReflectableIgnitedThrown);
BOTW_EXPORT(0x02857498, &calc_ReflectableIgnitedThrown);
BOTW_EXPORT(0x02858880, &enter_RegistedActorNumTwoSelect);
BOTW_EXPORT(0x02858884, &calc_RegistedActorNumTwoSelect);
BOTW_EXPORT(0x0285ac6c, &enter_RemainElectricCannonRoot);
BOTW_EXPORT(0x0285ac70, &calc_RemainElectricCannonRoot);
BOTW_EXPORT(0x0285c284, &enter_RemainsElectricRoot);
BOTW_EXPORT(0x0285dc18, &enter_RemainsFireBattleStepSelector);
BOTW_EXPORT(0x02864680, &leave_RemainsWaterBattleRoot);
BOTW_EXPORT(0x0286b4ac, &enter_RemainsWaterRoot);
BOTW_EXPORT(0x0286ce5c, &enter_RemainsWindBatteryAttack);
BOTW_EXPORT(0x028709e0, &enter_RemainsWindRoot);
BOTW_EXPORT(0x028711a4, &enter_RememberMesOneActorEnemyRoot);
BOTW_EXPORT(0x028711a8, &calc_RememberMesOneActorEnemyRoot);
BOTW_EXPORT(0x02872cf8, &enter_RepeatByLargeDamage);
BOTW_EXPORT(0x028738c8, &enter_RestreintTired);
BOTW_EXPORT(0x028785a8, &calc_RodRoot);
BOTW_EXPORT(0x028786ec, &leave_RodRoot);
BOTW_EXPORT(0x0287923c, &enter_RuinGuardianRoot);
BOTW_EXPORT(0x0287bf74, &calc_SandfallWithSound);
BOTW_EXPORT(0x02883754, &enter_SandwormLost);
BOTW_EXPORT(0x02883f58, &enter_SandwormNavSearchWait);
BOTW_EXPORT(0x02884bf8, &enter_SandwormNormal);
BOTW_EXPORT(0x02884bfc, &calc_SandwormNormal);
BOTW_EXPORT(0x028859f8, &enter_SandwormNoticeSound);
BOTW_EXPORT(0x02887a48, &calc_SandwormReaction);
BOTW_EXPORT(0x02887d18, &enter_SandwormRNormal);
BOTW_EXPORT(0x02887d1c, &calc_SandwormRNormal);
BOTW_EXPORT(0x0288c79c, &enter_SandwormStun);
BOTW_EXPORT(0x0288ecb8, &enter_SeqAtHitAction);
BOTW_EXPORT(0x0288f180, &enter_SeqCloseDistTwoAction);
BOTW_EXPORT(0x02890c14, &enter_SeqGroundHit);
BOTW_EXPORT(0x0289126c, &enter_SeqGroundHitAssassinBoss);
BOTW_EXPORT(0x02891bac, &enter_SeqIfElseAction);
BOTW_EXPORT(0x0289227c, &enter_SeqIfFailAction);
BOTW_EXPORT(0x02892f98, &enter_SeqOctarockAttack);
BOTW_EXPORT(0x0289346c, &calc_SeqOctarockWigReaction);
BOTW_EXPORT(0x028941ac, &leave_SeqPredictOctarockAttack);
BOTW_EXPORT(0x02896c58, &enter_SeqTimeredAction);
BOTW_EXPORT(0x02896ff4, &enter_SeqTimeredPlusRandomTwoAction);
BOTW_EXPORT(0x02896ff8, &calc_SeqTimeredPlusRandomTwoAction);
BOTW_EXPORT(0x02897b94, &enter_SeqTrgPartsNotice);
BOTW_EXPORT(0x02899240, &enter_SeqTwoLineReachableTargetAction);
BOTW_EXPORT(0x02899244, &calc_SeqTwoLineReachableTargetAction);
BOTW_EXPORT(0x02899728, &enter_SeqTwoWeakPointOnFirstDo);
BOTW_EXPORT(0x0289972c, &calc_SeqTwoWeakPointOnFirstDo);
BOTW_EXPORT(0x02899e14, &enter_SetPartBind);
BOTW_EXPORT(0x0289b64c, &enter_SetTargetPosForFlyThroughMove);
BOTW_EXPORT(0x0289d43c, &enter_ShootingEnemyBattle);
BOTW_EXPORT(0x0289e7ac, &enter_ShootingEnemyFindPlayer);
BOTW_EXPORT(0x028a13f4, &enter_SignalSendingMagneStickAcceptor);
BOTW_EXPORT(0x028a2b2c, &enter_SimpleEnemyNormal);
BOTW_EXPORT(0x028a2b30, &calc_SimpleEnemyNormal);
BOTW_EXPORT(0x028a634c, &enter_SimpleLineBeam);
BOTW_EXPORT(0x028a68a8, &enter_SimpleShootingEnemyFindPlayer);
BOTW_EXPORT(0x028a68ac, &calc_SimpleShootingEnemyFindPlayer);
BOTW_EXPORT(0x028a9a98, &enter_SiteBossArrowRainAttack);
BOTW_EXPORT(0x028ab6f4, &calc_SiteBossBigFlameBall);
BOTW_EXPORT(0x028b29cc, &enter_SiteBossGaleArrowRoot);
BOTW_EXPORT(0x028b29d0, &calc_SiteBossGaleArrowRoot);
BOTW_EXPORT(0x028be9c4, &enter_SiteBossPierceBulletAttack);
BOTW_EXPORT(0x028c3bac, &calc_SiteBossReflectArrowRoot);
BOTW_EXPORT(0x028d2d70, &init_SiteBossSpearLifeSelector);
BOTW_EXPORT(0x028e2b50, &calc_SiteBossSwordRailApproach);
BOTW_EXPORT(0x028e5478, &enter_SiteBossSwordWeapon);
BOTW_EXPORT(0x028e54ac, &calc_SiteBossSwordWeapon);
BOTW_EXPORT(0x028e5a58, &enter_SiteBossThrowIceRoot);
BOTW_EXPORT(0x028e7408, &enter_SleepBedRoot);
BOTW_EXPORT(0x028e98d8, &enter_SnowBallNormal);
BOTW_EXPORT(0x028ea7c4, &enter_SnowOctarockBattle);
BOTW_EXPORT(0x028efd38, &calc_StalEnemyReaction);
BOTW_EXPORT(0x028f64ac, &leave_StalEnemySleep);
BOTW_EXPORT(0x028f6ac8, &calc_StalGiantEnemyReaction);
BOTW_EXPORT(0x02900ae8, &enter_StoneOctarockBattle);
BOTW_EXPORT(0x02900aec, &calc_StoneOctarockBattle);
BOTW_EXPORT(0x02900fb4, &enter_StoneOctarockGuardNearTarget);
BOTW_EXPORT(0x0290e218, &calc_SwarmRoot);
BOTW_EXPORT(0x0290f31c, &enter_SwimEnemyFindPlayer);
BOTW_EXPORT(0x02910bd4, &enter_SwimEnemyNormal);
BOTW_EXPORT(0x02910c54, &calc_SwimEnemyNormal);
BOTW_EXPORT(0x02910c88, &leave_SwimEnemyNormal);
BOTW_EXPORT(0x02912e0c, &enter_SwitchDistance);
BOTW_EXPORT(0x02912e10, &calc_SwitchDistance);
BOTW_EXPORT(0x02913768, &enter_SwitchElectric);
BOTW_EXPORT(0x02914468, &enter_SwitchHitOnce);
BOTW_EXPORT(0x029147fc, &enter_SwitchLinkTagCheck);
BOTW_EXPORT(0x02914800, &calc_SwitchLinkTagCheck);
BOTW_EXPORT(0x029155f4, &enter_SwitchTimeLag);
BOTW_EXPORT(0x02915a68, &enter_SwitchTimeLimited);
BOTW_EXPORT(0x02917e44, &enter_TargetAbsolutePos);
BOTW_EXPORT(0x02917e48, &calc_TargetAbsolutePos);
BOTW_EXPORT(0x029181b0, &enter_TargetActorDistanceSelect);
BOTW_EXPORT(0x0291c254, &enter_TargetBaitTypeSelect);
BOTW_EXPORT(0x0291d168, &enter_TargetBeatGetDrop);
BOTW_EXPORT(0x02920110, &enter_TargetDynamicActorPos);
BOTW_EXPORT(0x02920114, &calc_TargetDynamicActorPos);
BOTW_EXPORT(0x029209b8, &calc_TargetElevationGapSelect);
BOTW_EXPORT(0x02921570, &enter_TargetHomeDir);
BOTW_EXPORT(0x02921574, &calc_TargetHomeDir);
BOTW_EXPORT(0x02921958, &enter_TargetHomePos);
BOTW_EXPORT(0x0292195c, &calc_TargetHomePos);
BOTW_EXPORT(0x02921c5c, &enter_TargetHomeRangeSelect);
BOTW_EXPORT(0x02921c60, &calc_TargetHomeRangeSelect);
BOTW_EXPORT(0x02922814, &enter_TargetInFanAreaSelect);
BOTW_EXPORT(0x02922818, &calc_TargetInFanAreaSelect);
BOTW_EXPORT(0x02924320, &calc_TargetKnockBackBasePos);
BOTW_EXPORT(0x02924648, &enter_TargetLastAttackedPos);
BOTW_EXPORT(0x0292464c, &calc_TargetLastAttackedPos);
BOTW_EXPORT(0x0292594c, &enter_TargetLastAttackerPos);
BOTW_EXPORT(0x02925950, &calc_TargetLastAttackerPos);
BOTW_EXPORT(0x0292603c, &enter_TargetLastDamagedPos);
BOTW_EXPORT(0x02926040, &calc_TargetLastDamagedPos);
BOTW_EXPORT(0x02928a44, &enter_TargetPartsPos);
BOTW_EXPORT(0x02928a48, &calc_TargetPartsPos);
BOTW_EXPORT(0x02929138, &enter_TargetPickedItem);
BOTW_EXPORT(0x02929c48, &enter_TargetPlayerPos);
BOTW_EXPORT(0x02929c4c, &calc_TargetPlayerPos);
BOTW_EXPORT(0x02929fd8, &enter_TargetPosAnchorOffsetSelf);
BOTW_EXPORT(0x02929fdc, &calc_TargetPosAnchorOffsetSelf);
BOTW_EXPORT(0x0292a6b0, &enter_TargetPosAnchorOffsetTarget);
BOTW_EXPORT(0x0292a6b4, &calc_TargetPosAnchorOffsetTarget);
BOTW_EXPORT(0x0292b818, &enter_TargetPosDynParamRotFromCtrPos);
BOTW_EXPORT(0x0292b81c, &calc_TargetPosDynParamRotFromCtrPos);
BOTW_EXPORT(0x0292d634, &enter_TargetPosOffsetFromMyPos);
BOTW_EXPORT(0x0292d638, &calc_TargetPosOffsetFromMyPos);
BOTW_EXPORT(0x0292e984, &calc_TargetPosRotFromMyPos);
BOTW_EXPORT(0x029300bc, &enter_TargetPredictRotSpdTargetPos);
BOTW_EXPORT(0x029300c0, &calc_TargetPredictRotSpdTargetPos);
BOTW_EXPORT(0x02932388, &enter_TargetTargetPos);
BOTW_EXPORT(0x0293238c, &calc_TargetTargetPos);
BOTW_EXPORT(0x02933538, &calc_TemperatureRandSelect);
BOTW_EXPORT(0x02933cd0, &handleMessage_TerminalEnduranceWarpRoot);
BOTW_EXPORT(0x029375d8, &enter_TiredDistSelect);
BOTW_EXPORT(0x029375dc, &calc_TiredDistSelect);
BOTW_EXPORT(0x02937d78, &enter_TornadoRoot);
BOTW_EXPORT(0x0293f12c, &enter_TreasureSpot);
BOTW_EXPORT(0x02945e3c, &enter_TwnObjDlcFlightTrainingTarget);
BOTW_EXPORT(0x0294aadc, &enter_UnarmedWeaponEquipableEnemyAct);
BOTW_EXPORT(0x02960ad4, &enter_ViewWaitEndWhenAimed);
BOTW_EXPORT(0x02961080, &enter_ViewWaitRiskAvoid);
BOTW_EXPORT(0x02961084, &calc_ViewWaitRiskAvoid);
BOTW_EXPORT(0x02962cc4, &enter_ViewWaitWithFaceView);
BOTW_EXPORT(0x0296312c, &enter_ViewWaitWithInstDynActor);
BOTW_EXPORT(0x02963130, &calc_ViewWaitWithInstDynActor);
BOTW_EXPORT(0x02963908, &calc_WaistRotEnemyArrowAttack);
BOTW_EXPORT(0x02965048, &enter_WaitForCloseOrWaterSide);
BOTW_EXPORT(0x0296504c, &calc_WaitForCloseOrWaterSide);
BOTW_EXPORT(0x02965628, &enter_WaitForTargetClose);
BOTW_EXPORT(0x029689d8, &enter_WaitPartsSleep);
BOTW_EXPORT(0x02969ea8, &init_WarpSafeTagRoot);
BOTW_EXPORT(0x0296a3e4, &leave_WarpSafeTagRoot);
BOTW_EXPORT(0x0296a84c, &init_WarpTagRoot);
BOTW_EXPORT(0x0296adec, &leave_WarpTagRoot);
BOTW_EXPORT(0x0296b594, &enter_WaterFallWithSound);
BOTW_EXPORT(0x0296bac0, &leave_WaterSurface);
BOTW_EXPORT(0x0296c5bc, &enter_WaterSurface4RemainsLava);
BOTW_EXPORT(0x0296c5c0, &calc_WaterSurface4RemainsLava);
BOTW_EXPORT(0x02972c88, &enter_WeaponSubTypeSelect);
BOTW_EXPORT(0x02974cf0, &calc_WetSelect);
BOTW_EXPORT(0x029769e8, &enter_WillBallFollowAttackWithDynAng);
BOTW_EXPORT(0x029769ec, &calc_WillBallFollowAttackWithDynAng);
BOTW_EXPORT(0x0297b830, &leave_WindBoxPlace);
BOTW_EXPORT(0x0297c24c, &enter_WindGeneratorSignal);
BOTW_EXPORT(0x0297c250, &calc_WindGeneratorSignal);
BOTW_EXPORT(0x0297e65c, &enter_WizzrobeBlownOff);
BOTW_EXPORT(0x0298859c, &enter_WizzrobeRoot);
BOTW_EXPORT(0x029885a0, &calc_WizzrobeRoot);
BOTW_EXPORT(0x02992c70, &enter_WolfLinkFollowWait);
BOTW_EXPORT(0x029937c8, &enter_WolfLinkGoToTarget);
BOTW_EXPORT(0x02993fa4, &enter_WolfLinkLeadToTarget);
BOTW_EXPORT(0x029a46c4, &calc_YunBoCannonBallRoot);
BOTW_EXPORT(0x029a7db4, &init_ZoraHeroRelicBattleNormal);
BOTW_EXPORT(0x029a9fd8, &enter_ZoraHeroRelicBattleRidePlayer);
BOTW_EXPORT(0x032756dc, &enter_SignalFlowchartRootAI);

} // namespace uking::ai
