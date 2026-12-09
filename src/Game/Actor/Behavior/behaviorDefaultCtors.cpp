// Verified against Wii U v208.
#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

template <u32 Size> struct SizedBehavior : public ksys::act::ai::Behavior {
    u8 mFields[Size - sizeof(ksys::act::ai::Behavior)];
};
template <>
struct SizedBehavior<sizeof(ksys::act::ai::Behavior)> : public ksys::act::ai::Behavior {};

BOTW_EXPORT(0x029ad1b8,
            (&ksys::act::ai::Behavior::constructBehavior<SizedBehavior<28>, 0x10178750u,
                                                         8u>)); // ActorFlagSetterAttensionNotice
BOTW_EXPORT(0x029ae600, (&ksys::act::ai::Behavior::constructBehavior<SizedBehavior<24>, 0x10178b58u,
                                                                     4u>)); // AnimalCounterFlagOn
BOTW_EXPORT(0x029af44c,
            (&ksys::act::ai::Behavior::constructBehavior<SizedBehavior<20>, 0x10178d88u,
                                                         0u>)); // AnimalUnitIgnoreStickXLimit
BOTW_EXPORT(0x029af5cc,
            (&ksys::act::ai::Behavior::constructBehavior<SizedBehavior<20>, 0x10178e10u,
                                                         0u>)); // AssassinBossBgmControl
BOTW_EXPORT(0x029af6f8,
            (&ksys::act::ai::Behavior::constructBehavior<SizedBehavior<20>, 0x10178e98u,
                                                         0u>)); // AssassinBossBgmOnDelete
BOTW_EXPORT(0x029af850, (&ksys::act::ai::Behavior::constructBehavior<SizedBehavior<20>, 0x10178f20u,
                                                                     0u>)); // AssassinBossBgmRegist
BOTW_EXPORT(0x029af94c, (&ksys::act::ai::Behavior::constructBehavior<SizedBehavior<20>, 0x10178fa8u,
                                                                     0u>)); // AssassinBossBgmStop
BOTW_EXPORT(0x029afc70,
            (&ksys::act::ai::Behavior::constructBehavior<SizedBehavior<20>, 0x10179094u,
                                                         0u>)); // AwarenessDarkAreaIgnore
BOTW_EXPORT(0x029afd98, (&ksys::act::ai::Behavior::constructBehavior<SizedBehavior<36>, 0x10179140u,
                                                                     0u>)); // AwarenessScale
BOTW_EXPORT(0x029b03f8, (&ksys::act::ai::Behavior::constructBehavior<SizedBehavior<20>, 0x1017929cu,
                                                                     0u>)); // BattleTensionUp
BOTW_EXPORT(0x029b0524, (&ksys::act::ai::Behavior::constructBehavior<SizedBehavior<28>, 0x10179330u,
                                                                     5u>)); // BeastGanonBgmCtrl
BOTW_EXPORT(0x029b07a0, (&ksys::act::ai::Behavior::constructBehavior<SizedBehavior<20>, 0x101793bcu,
                                                                     0u>)); // BeastGanonBgmStop
BOTW_EXPORT(
    0x029b1d90,
    (&ksys::act::ai::Behavior::constructBehavior<SizedBehavior<24>, 0x10179704u, 4u>)); // BossBgm
BOTW_EXPORT(0x029b1f7c, (&ksys::act::ai::Behavior::constructBehavior<SizedBehavior<24>, 0x10179794u,
                                                                     4u>)); // BossBgmDamaged
BOTW_EXPORT(0x029b22cc,
            (&ksys::act::ai::Behavior::constructBehavior<SizedBehavior<20>, 0x10179834u,
                                                         0u>)); // BreakIceBlockAtAttackHit
BOTW_EXPORT(0x029b2574, (&ksys::act::ai::Behavior::constructBehavior<SizedBehavior<20>, 0x101798dcu,
                                                                     0u>)); // CameraIndoorFlag
BOTW_EXPORT(0x029b275c, (&ksys::act::ai::Behavior::constructBehavior<SizedBehavior<20>, 0x10179984u,
                                                                     0u>)); // CameraTalkFlag
BOTW_EXPORT(0x029b3338,
            (&ksys::act::ai::Behavior::constructBehavior<SizedBehavior<28>, 0x10179cb8u,
                                                         8u>)); // ChangeCharacterStandingOnFlag
BOTW_EXPORT(0x029b3510,
            (&ksys::act::ai::Behavior::constructBehavior<SizedBehavior<24>, 0x10179d48u,
                                                         4u>)); // ChangeEnemyNoticeUIState
BOTW_EXPORT(0x029b397c, (&ksys::act::ai::Behavior::constructBehavior<SizedBehavior<20>, 0x10179e98u,
                                                                     0u>)); // ClearFadeInCreate
BOTW_EXPORT(0x029b59dc,
            (&ksys::act::ai::Behavior::constructBehavior<SizedBehavior<20>, 0x1017a81cu,
                                                         0u>)); // DeleteConnectedCalcChild
BOTW_EXPORT(0x029b60c4, (&ksys::act::ai::Behavior::constructBehavior<SizedBehavior<20>, 0x1017a9a4u,
                                                                     0u>)); // DisableBoneController
BOTW_EXPORT(0x029b61cc, (&ksys::act::ai::Behavior::constructBehavior<SizedBehavior<20>, 0x1017aa2cu,
                                                                     0u>)); // DisableCloth
BOTW_EXPORT(0x029b6c78, (&ksys::act::ai::Behavior::constructBehavior<SizedBehavior<20>, 0x1017af84u,
                                                                     0u>)); // DisableForbidJob
BOTW_EXPORT(0x029b6d80,
            (&ksys::act::ai::Behavior::constructBehavior<SizedBehavior<24>, 0x1017b01cu,
                                                         4u>)); // DisableGiantArmorWeakPoint
BOTW_EXPORT(0x029b6ff8, (&ksys::act::ai::Behavior::constructBehavior<SizedBehavior<20>, 0x1017b0a4u,
                                                                     0u>)); // DisableSkipCalcCloth
BOTW_EXPORT(0x029b78c0,
            (&ksys::act::ai::Behavior::constructBehavior<SizedBehavior<24>, 0x1017b4e0u,
                                                         1u>)); // ElevatorBaseEmitPassingSe
BOTW_EXPORT(0x029b851c,
            (&ksys::act::ai::Behavior::constructBehavior<SizedBehavior<24>, 0x1017b618u,
                                                         1u>)); // EmitGanonHalfLifeDamageSe
BOTW_EXPORT(0x029b88a8, (&ksys::act::ai::Behavior::constructBehavior<SizedBehavior<24>, 0x1017b6b4u,
                                                                     1u>)); // EmitHalfLifeDamageSe
BOTW_EXPORT(0x029b8a5c, (&ksys::act::ai::Behavior::constructBehavior<SizedBehavior<28>, 0x1017b750u,
                                                                     8u>)); // EmitInterest
BOTW_EXPORT(0x029b93a0, (&ksys::act::ai::Behavior::constructBehavior<SizedBehavior<24>, 0x1017b920u,
                                                                     1u>)); // EnemyGanonBgmStop
BOTW_EXPORT(0x029b9f18,
            (&ksys::act::ai::Behavior::constructBehavior<SizedBehavior<28>, 0x1017bc48u,
                                                         8u>)); // EnemyNoticeMasqueradeFlagSetter
BOTW_EXPORT(0x029bb3a0, (&ksys::act::ai::Behavior::constructBehavior<SizedBehavior<20>, 0x1017bf40u,
                                                                     0u>)); // ForceConfront
BOTW_EXPORT(0x029bb560, (&ksys::act::ai::Behavior::constructBehavior<SizedBehavior<24>, 0x1017c044u,
                                                                     4u>)); // ForceDispLifeGage
BOTW_EXPORT(0x029bbb64,
            (&ksys::act::ai::Behavior::constructBehavior<SizedBehavior<28>, 0x1017c0d4u,
                                                         5u>)); // ForceFallCliffEdgeChanger
BOTW_EXPORT(0x029bc0fc, (&ksys::act::ai::Behavior::constructBehavior<SizedBehavior<24>, 0x1017c210u,
                                                                     4u>)); // ForceSealSilentKill
BOTW_EXPORT(0x029bce14, (&ksys::act::ai::Behavior::constructBehavior<SizedBehavior<24>, 0x1017c48cu,
                                                                     4u>)); // GelDisableEyeControl
BOTW_EXPORT(0x029c0e48, (&ksys::act::ai::Behavior::constructBehavior<SizedBehavior<24>, 0x1017cdd8u,
                                                                     4u>)); // HideLifeGage
BOTW_EXPORT(0x029c2dcc,
            (&ksys::act::ai::Behavior::constructBehavior<SizedBehavior<24>, 0x1017d144u,
                                                         4u>)); // IgnoreGiantArmorCondition
BOTW_EXPORT(0x029c3e88, (&ksys::act::ai::Behavior::constructBehavior<SizedBehavior<20>, 0x1017d40cu,
                                                                     0u>)); // Invincible
BOTW_EXPORT(0x029c4f84,
            (&ksys::act::ai::Behavior::constructBehavior<SizedBehavior<28>, 0x1017d790u,
                                                         8u>)); // LynelBodyFitToGroundNormal
BOTW_EXPORT(0x029c5cd4, (&ksys::act::ai::Behavior::constructBehavior<SizedBehavior<32>, 0x1017d9ccu,
                                                                     12u>)); // LynelStandBody
BOTW_EXPORT(0x029c6950, (&ksys::act::ai::Behavior::constructBehavior<SizedBehavior<20>, 0x1017dc24u,
                                                                     0u>)); // NeckBattleMode
BOTW_EXPORT(0x029c94a0, (&ksys::act::ai::Behavior::constructBehavior<SizedBehavior<20>, 0x1017e4b0u,
                                                                     0u>)); // NpcClerkCheck
BOTW_EXPORT(0x029c9868, (&ksys::act::ai::Behavior::constructBehavior<SizedBehavior<20>, 0x1017e600u,
                                                                     0u>)); // OctarockConstraint
BOTW_EXPORT(0x029c99d4, (&ksys::act::ai::Behavior::constructBehavior<SizedBehavior<24>, 0x1017e6b0u,
                                                                     4u>)); // OctarockHideForm
BOTW_EXPORT(0x029c9cf4, (&ksys::act::ai::Behavior::constructBehavior<SizedBehavior<24>, 0x1017e7acu,
                                                                     4u>)); // OctarockHideHPGage
BOTW_EXPORT(0x029ca21c, (&ksys::act::ai::Behavior::constructBehavior<SizedBehavior<20>, 0x1017e834u,
                                                                     0u>)); // OffOcculutionCulling
BOTW_EXPORT(0x029ca59c,
            (&ksys::act::ai::Behavior::constructBehavior<SizedBehavior<20>, 0x1017e9b0u,
                                                         0u>)); // OnAnimalSupportNrmCalcFrontRay
BOTW_EXPORT(0x029cc520,
            (&ksys::act::ai::Behavior::constructBehavior<SizedBehavior<20>, 0x1017edccu,
                                                         0u>)); // OnLeaveResetAttackInterval
BOTW_EXPORT(0x029ce400, (&ksys::act::ai::Behavior::constructBehavior<SizedBehavior<24>, 0x1017f3c8u,
                                                                     4u>)); // PlayerHoldNoise
BOTW_EXPORT(0x029cfb1c, (&ksys::act::ai::Behavior::constructBehavior<SizedBehavior<24>, 0x1017f7b8u,
                                                                     4u>)); // PosControl
BOTW_EXPORT(0x029cfd5c,
            (&ksys::act::ai::Behavior::constructBehavior<SizedBehavior<28>, 0x1017f864u,
                                                         8u>)); // PriestBossUrbosasFuryEShock
BOTW_EXPORT(0x029d024c, (&ksys::act::ai::Behavior::constructBehavior<SizedBehavior<28>, 0x1017f9d8u,
                                                                     8u>)); // ReduceUpwardVelocity
BOTW_EXPORT(0x029d04cc, (&ksys::act::ai::Behavior::constructBehavior<SizedBehavior<20>, 0x1017fa60u,
                                                                     0u>)); // RemoveNavMeshObj
BOTW_EXPORT(0x029d0a2c, (&ksys::act::ai::Behavior::constructBehavior<SizedBehavior<24>, 0x1017fc28u,
                                                                     4u>)); // RumbleController
BOTW_EXPORT(0x029d11f0, (&ksys::act::ai::Behavior::constructBehavior<SizedBehavior<28>, 0x1017fd20u,
                                                                     8u>)); // SandwormBgmControl
BOTW_EXPORT(0x029d24cc,
            (&ksys::act::ai::Behavior::constructBehavior<SizedBehavior<24>, 0x10180018u,
                                                         4u>)); // SandwormTeraUpdateTypeSetter
BOTW_EXPORT(0x029d2924, (&ksys::act::ai::Behavior::constructBehavior<SizedBehavior<24>, 0x101800b4u,
                                                                     4u>)); // SealNoPlayerNotice
BOTW_EXPORT(0x029d2a38, (&ksys::act::ai::Behavior::constructBehavior<SizedBehavior<24>, 0x1018014cu,
                                                                     4u>)); // SealNoticePlayerSound
BOTW_EXPORT(0x029d4278,
            (&ksys::act::ai::Behavior::constructBehavior<SizedBehavior<24>, 0x10180858u,
                                                         4u>)); // SetBattleNodeBasisSelfPosBattle
BOTW_EXPORT(0x029d4538, (&ksys::act::ai::Behavior::constructBehavior<SizedBehavior<20>, 0x101808e8u,
                                                                     0u>)); // SetBoneControlNoSlow
BOTW_EXPORT(0x029d5834, (&ksys::act::ai::Behavior::constructBehavior<SizedBehavior<20>, 0x10180f5cu,
                                                                     0u>)); // SetForceSmallRagdoll
BOTW_EXPORT(0x029d6cb0,
            (&ksys::act::ai::Behavior::constructBehavior<SizedBehavior<24>, 0x10181598u,
                                                         4u>)); // SetInfRotSpeedToSpineController
BOTW_EXPORT(0x029d7220,
            (&ksys::act::ai::Behavior::constructBehavior<SizedBehavior<20>, 0x101816d4u,
                                                         0u>)); // SetIsCalcSkipProhibited
BOTW_EXPORT(0x029d7ecc, (&ksys::act::ai::Behavior::constructBehavior<SizedBehavior<20>, 0x10181a0cu,
                                                                     0u>)); // SetMotionType
BOTW_EXPORT(0x029d9674,
            (&ksys::act::ai::Behavior::constructBehavior<SizedBehavior<28>, 0x10182094u,
                                                         8u>)); // SetStaticSystemGroupHandler
BOTW_EXPORT(0x029da684,
            (&ksys::act::ai::Behavior::constructBehavior<SizedBehavior<28>, 0x101824d8u,
                                                         8u>)); // ShortRangeBattleAlignment
BOTW_EXPORT(0x029dd8c4, (&ksys::act::ai::Behavior::constructBehavior<SizedBehavior<20>, 0x10182fa4u,
                                                                     0u>)); // SiteBossSetFlinchFlag
BOTW_EXPORT(0x029de024, (&ksys::act::ai::Behavior::constructBehavior<SizedBehavior<20>, 0x101830f8u,
                                                                     0u>)); // SoundStateLoad
BOTW_EXPORT(0x029dec8c,
            (&ksys::act::ai::Behavior::constructBehavior<SizedBehavior<20>, 0x1018340cu,
                                                         0u>)); // StopUpdateAwarenessBasePos
BOTW_EXPORT(0x029e1c7c,
            (&ksys::act::ai::Behavior::constructBehavior<SizedBehavior<28>, 0x10183cc0u,
                                                         8u>)); // SyncASFrameToAnimalUnit
BOTW_EXPORT(0x029e3844, (&ksys::act::ai::Behavior::constructBehavior<SizedBehavior<20>, 0x10184248u,
                                                                     0u>)); // WeaponChemicalReset
BOTW_EXPORT(0x029e50a0, (&ksys::act::ai::Behavior::constructBehavior<SizedBehavior<28>, 0x101846f4u,
                                                                     8u>)); // YunBoIconInfo
BOTW_EXPORT(0x0329cba4,
            (&ksys::act::ai::Behavior::constructBehavior<SizedBehavior<20>, 0x102a2ae0u,
                                                         0u>)); // AwarenessScaleByASEvent
BOTW_EXPORT(0x032dea64,
            (&ksys::act::ai::Behavior::constructBehavior<SizedBehavior<24>, 0x102ab00cu,
                                                         4u>)); // HorseSetCollarBehavior
BOTW_EXPORT(0x032dfc00,
            (&ksys::act::ai::Behavior::constructBehavior<SizedBehavior<20>, 0x102ab298u,
                                                         0u>)); // HorseSwitchAttRideBehavior
BOTW_EXPORT(0x0332bcb8, (&ksys::act::ai::Behavior::constructBehavior<SizedBehavior<20>, 0x102b1a4cu,
                                                                     0u>)); // BalloonBehavior

} // namespace uking::behavior
