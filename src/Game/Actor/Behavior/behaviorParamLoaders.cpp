// Verified against Wii U v208.
#include "KingSystem/ActorSystem/actAiBehavior.h"
#include "prim/seadSafeString.h"

namespace uking::behavior {

struct BehaviorParam {
    u32 fn_addr;
    u32 field_off;
    u32 key_addr;
};

template <BehaviorParam... Params> static void loadBehaviorParams(ksys::act::ai::Behavior* self) {
#if BOTW_GUEST_LAYOUT
    (void)self;
    ((botw::abi::call<bool>(
         Params.fn_addr, self,
         botw::guest_to_host<void>(botw::host_to_guest(self) + Params.field_off),
         botw::GuestLocal<sead::SafeString>(sead::SafeString::fromGuestAddr(Params.key_addr))
             .ptr())),
     ...);
#else
    (void)self;
#endif
}

BOTW_EXPORT(0x029ad33c,
            (&loadBehaviorParams<BehaviorParam{0x030ff774u, 0x14u, 0x10178734u},
                                 BehaviorParam{0x030ff810u, 0x18u,
                                               0x1017873cu}>)); // ActorFlagSetterAttensionNotice
BOTW_EXPORT(
    0x029ad614,
    (&loadBehaviorParams<BehaviorParam{0x030ff810u, 0x14u, 0x101787d0u},
                         BehaviorParam{0x030ff740u, 0x18u, 0x101787e4u}>)); // AddRigidBodyToWorld
BOTW_EXPORT(0x029ae52c,
            (&loadBehaviorParams<BehaviorParam{0x030ff810u, 0x14u, 0x10178a90u},
                                 BehaviorParam{0x030ff740u, 0x18u, 0x10178aa8u}>)); // AnimalAttack
BOTW_EXPORT(
    0x029af0bc,
    (&loadBehaviorParams<BehaviorParam{0x030ff7a8u, 0x14u, 0x10178cb8u},
                         BehaviorParam{0x030ff7a8u, 0x18u, 0x10178cb0u},
                         BehaviorParam{0x030ff7a8u, 0x1cu, 0x10178cc8u},
                         BehaviorParam{0x030ff810u, 0x20u, 0x10178cd8u}>)); // AnimalNeckRotate
BOTW_EXPORT(
    0x029affc0,
    (&loadBehaviorParams<BehaviorParam{0x030ff7a8u, 0x14u, 0x10179120u},
                         BehaviorParam{0x030ff7a8u, 0x18u, 0x10179118u},
                         BehaviorParam{0x030ff7a8u, 0x1cu, 0x10179130u},
                         BehaviorParam{0x030ff7a8u, 0x20u, 0x10179128u}>)); // AwarenessScale
BOTW_EXPORT(
    0x029b02ac,
    (&loadBehaviorParams<BehaviorParam{0x030ff7a8u, 0x14u, 0x101791f4u},
                         BehaviorParam{0x030ff7a8u, 0x18u, 0x10179200u}>)); // AwnHearingParamChange
BOTW_EXPORT(
    0x029b06d0,
    (&loadBehaviorParams<BehaviorParam{0x030ff774u, 0x14u, 0x1017931cu}>)); // BeastGanonBgmCtrl
BOTW_EXPORT(0x029b1edc,
            (&loadBehaviorParams<BehaviorParam{0x030ff774u, 0x14u, 0x101796f0u}>)); // BossBgm
BOTW_EXPORT(
    0x029b2218,
    (&loadBehaviorParams<BehaviorParam{0x030ff774u, 0x14u, 0x10179784u}>)); // BossBgmDamaged
BOTW_EXPORT(0x029b343c,
            (&loadBehaviorParams<BehaviorParam{0x030ff7a8u, 0x14u, 0x10179c90u},
                                 BehaviorParam{0x030ff810u, 0x18u,
                                               0x10179ca4u}>)); // ChangeCharacterStandingOnFlag
BOTW_EXPORT(0x029b35d0, (&loadBehaviorParams<BehaviorParam{
                             0x030ff774u, 0x14u, 0x10179d3cu}>)); // ChangeEnemyNoticeUIState
BOTW_EXPORT(0x029b38a8,
            (&loadBehaviorParams<BehaviorParam{0x030ff774u, 0x14u, 0x10179de8u},
                                 BehaviorParam{0x030ff810u, 0x18u,
                                               0x10179df4u}>)); // CharacterControllerFormChange
BOTW_EXPORT(0x029b3cdc,
            (&loadBehaviorParams<BehaviorParam{0x030ff740u, 0x14u, 0x10179f78u},
                                 BehaviorParam{0x030ff740u, 0x1cu, 0x10179f5cu},
                                 BehaviorParam{0x030ff7dcu, 0x24u, 0x10179f6cu}>)); // CloseEye
BOTW_EXPORT(
    0x029b416c,
    (&loadBehaviorParams<BehaviorParam{0x030ff810u, 0x14u, 0x1017a058u},
                         BehaviorParam{0x030ff810u, 0x18u, 0x1017a064u},
                         BehaviorParam{0x030ff810u, 0x1cu, 0x1017a048u}>)); // ConditionReset
BOTW_EXPORT(0x029b4a84,
            (&loadBehaviorParams<BehaviorParam{0x030ff740u, 0x14u, 0x1017a410u}>)); // CreateBgm
BOTW_EXPORT(0x029b58e8,
            (&loadBehaviorParams<BehaviorParam{0x030ff7a8u, 0x14u, 0x1017a760u},
                                 BehaviorParam{0x030ff7a8u, 0x18u, 0x1017a754u},
                                 BehaviorParam{0x030ff810u, 0x1cu, 0x1017a76cu}>)); // CutGrass
BOTW_EXPORT(0x029b5de8,
            (&loadBehaviorParams<BehaviorParam{0x030ff740u, 0x14u, 0x1017a8fcu},
                                 BehaviorParam{0x030ff740u, 0x1cu, 0x1017a8e0u},
                                 BehaviorParam{0x030ff7dcu, 0x24u, 0x1017a8f0u}>)); // DieEye
BOTW_EXPORT(
    0x029b6968,
    (&loadBehaviorParams<BehaviorParam{0x030ff740u, 0x18u, 0x1017aeb4u},
                         BehaviorParam{0x030ff810u, 0x14u, 0x1017aec8u}>)); // DisableContactLayer
BOTW_EXPORT(0x029b6f44, (&loadBehaviorParams<BehaviorParam{
                             0x030ff774u, 0x14u, 0x1017b004u}>)); // DisableGiantArmorWeakPoint
BOTW_EXPORT(
    0x029b7400,
    (&loadBehaviorParams<BehaviorParam{0x030ff740u, 0x14u, 0x1017b1acu}>)); // DisableWeakPointActor
BOTW_EXPORT(0x029b847c, (&loadBehaviorParams<BehaviorParam{
                             0x030ff740u, 0x14u, 0x1017b560u}>)); // EmitCreateDeleteEffect
BOTW_EXPORT(0x029b8b30,
            (&loadBehaviorParams<BehaviorParam{0x030ff774u, 0x14u, 0x1017b734u},
                                 BehaviorParam{0x030ff810u, 0x18u, 0x1017b73cu}>)); // EmitInterest
BOTW_EXPORT(
    0x029b96d4,
    (&loadBehaviorParams<BehaviorParam{0x030ff740u, 0x14u, 0x1017b9e0u}>)); // EnemyKeepAnimeDriven
BOTW_EXPORT(0x029ba0a0,
            (&loadBehaviorParams<BehaviorParam{0x030ff774u, 0x14u, 0x1017bc24u},
                                 BehaviorParam{0x030ff810u, 0x18u,
                                               0x1017bc2cu}>)); // EnemyNoticeMasqueradeFlagSetter
BOTW_EXPORT(0x029bb0fc,
            (&loadBehaviorParams<BehaviorParam{0x030ff7a8u, 0x14u, 0x1017be88u},
                                 BehaviorParam{0x030ff7a8u, 0x18u, 0x1017be94u}>)); // FadeLeaf
BOTW_EXPORT(
    0x029bb8dc,
    (&loadBehaviorParams<BehaviorParam{0x030ff810u, 0x14u, 0x1017c020u}>)); // ForceDispLifeGage
BOTW_EXPORT(0x029bbcdc, (&loadBehaviorParams<BehaviorParam{
                             0x030ff810u, 0x14u, 0x1017c0c4u}>)); // ForceFallCliffEdgeChanger
BOTW_EXPORT(
    0x029bd000,
    (&loadBehaviorParams<BehaviorParam{0x030ff810u, 0x14u, 0x1017c470u}>)); // GelDisableEyeControl
BOTW_EXPORT(0x029c02bc, (&loadBehaviorParams<BehaviorParam{
                             0x030ff740u, 0x14u, 0x1017cb04u}>)); // GreatGoddesStatueLightEffect
BOTW_EXPORT(
    0x029c0b54,
    (&loadBehaviorParams<BehaviorParam{0x030ff740u, 0x14u, 0x1017cc48u}>)); // GuardTgtControl
BOTW_EXPORT(
    0x029c15e4,
    (&loadBehaviorParams<BehaviorParam{0x030ff740u, 0x14u, 0x1017ce68u}>)); // HitIceBlockBreak
BOTW_EXPORT(
    0x029c23fc,
    (&loadBehaviorParams<BehaviorParam{0x030ff7a8u, 0x14u, 0x1017cf54u},
                         BehaviorParam{0x030ff810u, 0x18u, 0x1017cf68u},
                         BehaviorParam{0x030ff740u, 0x1cu, 0x1017cf84u}>)); // HorseAttackBehavior
BOTW_EXPORT(0x029c2c04,
            (&loadBehaviorParams<BehaviorParam{0x030ff7a8u, 0x14u, 0x1017d030u},
                                 BehaviorParam{0x030ff7a8u, 0x18u, 0x1017d04cu},
                                 BehaviorParam{0x030ff7a8u, 0x1cu, 0x1017d024u},
                                 BehaviorParam{0x030ff7a8u, 0x20u, 0x1017d05cu},
                                 BehaviorParam{0x030ff7a8u, 0x24u, 0x1017d03cu},
                                 BehaviorParam{0x030ff7a8u, 0x28u, 0x1017d06cu},
                                 BehaviorParam{0x030ff7a8u, 0x2cu, 0x1017d078u},
                                 BehaviorParam{0x030ff7a8u, 0x30u, 0x1017d084u},
                                 BehaviorParam{0x030ff7a8u, 0x34u, 0x1017d090u}>)); // HorseNoise
BOTW_EXPORT(
    0x029c36d8,
    (&loadBehaviorParams<BehaviorParam{0x030ff810u, 0x14u, 0x1017d234u}>)); // InterestNeckControl
BOTW_EXPORT(
    0x029c3d94,
    (&loadBehaviorParams<BehaviorParam{0x030ff810u, 0x14u, 0x1017d324u},
                         BehaviorParam{0x030ff810u, 0x18u, 0x1017d330u},
                         BehaviorParam{0x030ff810u, 0x1cu, 0x1017d314u}>)); // InvalidateCondition
BOTW_EXPORT(
    0x029c4e7c,
    (&loadBehaviorParams<BehaviorParam{0x030ff7a8u, 0x14u, 0x1017d6a0u},
                         BehaviorParam{0x030ff7a8u, 0x18u, 0x1017d6b8u},
                         BehaviorParam{0x030ff740u, 0x1cu, 0x1017d6acu}>)); // LowCeilingController
BOTW_EXPORT(
    0x029caa70,
    (&loadBehaviorParams<BehaviorParam{0x030ff740u, 0x18u, 0x1017ea30u},
                         BehaviorParam{0x030ff810u, 0x14u, 0x1017ea34u}>)); // OnChangeXLinkCreate
BOTW_EXPORT(
    0x029ccb88,
    (&loadBehaviorParams<BehaviorParam{0x030ff810u, 0x14u, 0x1017ee88u},
                         BehaviorParam{0x030ff810u, 0x18u, 0x1017ee94u},
                         BehaviorParam{0x030ff740u, 0x1cu, 0x1017ee7cu},
                         BehaviorParam{0x030ff740u, 0x24u, 0x1017ee80u}>)); // OnStateXLinkCreate
BOTW_EXPORT(0x029cd640,
            (&loadBehaviorParams<BehaviorParam{0x030ff7a8u, 0x14u, 0x1017f0f8u},
                                 BehaviorParam{0x030ff740u, 0x18u,
                                               0x1017f100u}>)); // PartsMagneFollowRatioChanger
BOTW_EXPORT(
    0x029ce124,
    (&loadBehaviorParams<BehaviorParam{0x030ff774u, 0x14u, 0x1017f2bcu},
                         BehaviorParam{0x030ff774u, 0x18u, 0x1017f2c8u},
                         BehaviorParam{0x030ff810u, 0x1cu, 0x1017f2b0u}>)); // PlayerEmitInterest
BOTW_EXPORT(
    0x029ce46c,
    (&loadBehaviorParams<BehaviorParam{0x030ff7a8u, 0x14u, 0x1017f3a8u}>)); // PlayerHoldNoise
BOTW_EXPORT(
    0x029ced10,
    (&loadBehaviorParams<BehaviorParam{0x030ff7a8u, 0x14u, 0x1017f56cu},
                         BehaviorParam{0x030ff7a8u, 0x18u, 0x1017f578u},
                         BehaviorParam{0x030ff7a8u, 0x1cu, 0x1017f584u},
                         BehaviorParam{0x030ff810u, 0x20u, 0x1017f564u}>)); // PlayerMoveNoise
BOTW_EXPORT(
    0x029cf764,
    (&loadBehaviorParams<BehaviorParam{0x030ff7a8u, 0x14u, 0x1017f704u}>)); // PlayerTriggerNoise
BOTW_EXPORT(0x029cfcbc,
            (&loadBehaviorParams<BehaviorParam{0x030ff7a8u, 0x14u, 0x1017f7a8u}>)); // PosControl
BOTW_EXPORT(0x029d0178,
            (&loadBehaviorParams<BehaviorParam{0x030ff810u, 0x14u, 0x1017f914u},
                                 BehaviorParam{0x030ff740u, 0x18u,
                                               0x1017f90cu}>)); // RagdollSmallDamageIdxChanger
BOTW_EXPORT(
    0x029d03f8,
    (&loadBehaviorParams<BehaviorParam{0x030ff7a8u, 0x14u, 0x1017f9b0u},
                         BehaviorParam{0x030ff7a8u, 0x18u, 0x1017f9c0u}>)); // ReduceUpwardVelocity
BOTW_EXPORT(
    0x029d0998,
    (&loadBehaviorParams<BehaviorParam{0x030ff740u, 0x14u, 0x1017fb34u},
                         BehaviorParam{0x030ff740u, 0x1cu, 0x1017fb40u}>)); // RequestEventResident
BOTW_EXPORT(
    0x029d113c,
    (&loadBehaviorParams<BehaviorParam{0x030ff7a8u, 0x14u, 0x1017fc14u}>)); // RumbleController
BOTW_EXPORT(
    0x029d1338,
    (&loadBehaviorParams<BehaviorParam{0x030ff774u, 0x14u, 0x1017fcf8u},
                         BehaviorParam{0x030ff810u, 0x18u, 0x1017fd00u}>)); // SandwormBgmControl
BOTW_EXPORT(
    0x029d1c90,
    (&loadBehaviorParams<BehaviorParam{0x030ff740u, 0x14u, 0x1017fdf8u}>)); // SandwormTeraPach
BOTW_EXPORT(0x029d21f0,
            (&loadBehaviorParams<BehaviorParam{0x030ff774u, 0x14u, 0x1017fee0u},
                                 BehaviorParam{0x030ff774u, 0x18u, 0x1017fef0u},
                                 BehaviorParam{0x030ff810u, 0x1cu,
                                               0x1017ff00u}>)); // SandwormTeraShapeChanger
BOTW_EXPORT(0x029d269c, (&loadBehaviorParams<BehaviorParam{
                             0x030ff774u, 0x14u, 0x1017fff8u}>)); // SandwormTeraUpdateTypeSetter
BOTW_EXPORT(0x029d2e50, (&loadBehaviorParams<BehaviorParam{
                             0x030ff810u, 0x14u, 0x101801dcu}>)); // SendControlFireMessage
BOTW_EXPORT(0x029d3720,
            (&loadBehaviorParams<BehaviorParam{0x030ff7a8u, 0x14u, 0x10180554u},
                                 BehaviorParam{0x030ff7a8u, 0x18u, 0x10180564u},
                                 BehaviorParam{0x030ff7dcu, 0x1cu, 0x10180540u},
                                 BehaviorParam{0x030ff7dcu, 0x20u,
                                               0x10180530u}>)); // SetAnimalSupportNormalCalc
BOTW_EXPORT(0x029d3b50,
            (&loadBehaviorParams<BehaviorParam{0x030ff774u, 0x14u, 0x10180610u},
                                 BehaviorParam{0x030ff740u, 0x18u, 0x10180608u}>)); // SetAttension
BOTW_EXPORT(
    0x029d3e54,
    (&loadBehaviorParams<BehaviorParam{0x030ff740u, 0x14u, 0x101806a4u}>)); // SetAttensionASEvent
BOTW_EXPORT(0x029d4414, (&loadBehaviorParams<BehaviorParam{
                             0x030ff774u, 0x14u, 0x10180834u}>)); // SetBattleNodeBasisSelfPosBattle
BOTW_EXPORT(0x029d4b78, (&loadBehaviorParams<BehaviorParam{
                             0x030ff7a8u, 0x14u, 0x10180a9cu}>)); // SetCollisionImpulseScale
BOTW_EXPORT(0x029d69d8,
            (&loadBehaviorParams<BehaviorParam{0x030ff810u, 0x14u, 0x1018140cu},
                                 BehaviorParam{0x030ff810u, 0x18u, 0x101813f8u},
                                 BehaviorParam{0x030ff810u, 0x1cu,
                                               0x1018141cu}>)); // SetIgnoreReboundDCCallback
BOTW_EXPORT(0x029d6e08, (&loadBehaviorParams<BehaviorParam{
                             0x030ff7a8u, 0x14u, 0x10181574u}>)); // SetInfRotSpeedToSpineController
BOTW_EXPORT(
    0x029d7180,
    (&loadBehaviorParams<BehaviorParam{0x030ff810u, 0x14u, 0x10181638u}>)); // SetIsAffectWeak
BOTW_EXPORT(
    0x029d7930,
    (&loadBehaviorParams<BehaviorParam{0x030ff740u, 0x14u, 0x10181898u},
                         BehaviorParam{0x030ff7dcu, 0x1cu, 0x10181880u},
                         BehaviorParam{0x030ff7dcu, 0x20u, 0x1018188cu}>)); // SetLocalBoneOffset
BOTW_EXPORT(0x029d944c, (&loadBehaviorParams<BehaviorParam{
                             0x030ff7a8u, 0x14u, 0x10181fb0u}>)); // SetReceivedImpulseRate
BOTW_EXPORT(0x029d9804,
            (&loadBehaviorParams<BehaviorParam{0x030ff774u, 0x14u, 0x10182074u},
                                 BehaviorParam{0x030ff810u, 0x18u,
                                               0x1018207cu}>)); // SetStaticSystemGroupHandler
BOTW_EXPORT(0x029da25c, (&loadBehaviorParams<BehaviorParam{
                             0x030ff740u, 0x14u, 0x101822d0u}>)); // SetTransBoneForAnimeDriven
BOTW_EXPORT(
    0x029da3d4,
    (&loadBehaviorParams<BehaviorParam{0x030ff7a8u, 0x14u, 0x10182368u}>)); // SetWindForceScale
BOTW_EXPORT(
    0x029da590,
    (&loadBehaviorParams<BehaviorParam{0x030ff774u, 0x14u, 0x10182404u},
                         BehaviorParam{0x030ff7a8u, 0x18u, 0x101823fcu},
                         BehaviorParam{0x030ff7a8u, 0x1cu, 0x10182414u}>)); // SetXLinkProperty
BOTW_EXPORT(0x029da8f8,
            (&loadBehaviorParams<BehaviorParam{0x030ff774u, 0x14u, 0x101824b4u},
                                 BehaviorParam{0x030ff7a8u, 0x18u,
                                               0x101824acu}>)); // ShortRangeBattleAlignment
BOTW_EXPORT(0x029db5b4,
            (&loadBehaviorParams<BehaviorParam{0x030ff774u, 0x14u, 0x10182764u},
                                 BehaviorParam{0x030ff810u, 0x18u, 0x10182758u},
                                 BehaviorParam{0x030ff810u, 0x1cu, 0x10182770u}>)); // SignalControl
BOTW_EXPORT(
    0x029de2c4,
    (&loadBehaviorParams<BehaviorParam{0x030ff774u, 0x14u, 0x10183178u},
                         BehaviorParam{0x030ff7a8u, 0x18u, 0x10183180u},
                         BehaviorParam{0x030ff810u, 0x1cu, 0x10183188u}>)); // SpeedEmitInterest
BOTW_EXPORT(0x029e1dcc,
            (&loadBehaviorParams<BehaviorParam{0x030ff774u, 0x14u, 0x10183ca4u},
                                 BehaviorParam{0x030ff774u, 0x18u,
                                               0x10183cacu}>)); // SyncASFrameToAnimalUnit
BOTW_EXPORT(
    0x029e2f04,
    (&loadBehaviorParams<BehaviorParam{0x030ff740u, 0x14u, 0x10183f34u}>)); // TargetFindSpreadToTag
BOTW_EXPORT(0x029e51f8,
            (&loadBehaviorParams<BehaviorParam{0x030ff774u, 0x14u, 0x101846d8u},
                                 BehaviorParam{0x030ff810u, 0x18u, 0x101846d0u}>)); // YunBoIconInfo
BOTW_EXPORT(
    0x02c02a80,
    (&loadBehaviorParams<BehaviorParam{0x030ff774u, 0x14u, 0x101bee80u}>)); // CameraNotify2Sound
BOTW_EXPORT(
    0x0329cf6c,
    (&loadBehaviorParams<BehaviorParam{0x030ff774u, 0x14u, 0x102a2b6cu},
                         BehaviorParam{0x030ff740u, 0x18u, 0x102a2b60u}>)); // FootstepChanger
BOTW_EXPORT(0x032ded30, (&loadBehaviorParams<BehaviorParam{
                             0x030ff774u, 0x14u, 0x102aaff4u}>)); // HorseSetCollarBehavior

BOTW_EXPORT(
    0x029ae6bc,
    (&loadBehaviorParams<BehaviorParam{0x030ff8e4u, 0x14u, 0x10178b40u}>)); // AnimalCounterFlagOn
BOTW_EXPORT(0x029ba874,
            (&loadBehaviorParams<BehaviorParam{0x030ff774u, 0x14u, 0x1017bd38u},
                                 BehaviorParam{0x030ff774u, 0x18u, 0x1017bd44u},
                                 BehaviorParam{0x030ff774u, 0x1cu, 0x1017bd50u},
                                 BehaviorParam{0x030ff740u, 0x20u, 0x1017bd5cu},
                                 BehaviorParam{0x030ff740u, 0x28u, 0x1017bd1cu},
                                 BehaviorParam{0x030ff7dcu, 0x30u, 0x1017bd2cu}>)); // EyeBlink
BOTW_EXPORT(
    0x029bc1b0,
    (&loadBehaviorParams<BehaviorParam{0x030ff89cu, 0x14u, 0x1017c1f4u}>)); // ForceSealSilentKill
BOTW_EXPORT(0x029bcb18,
            (&loadBehaviorParams<BehaviorParam{0x030ff774u, 0x14u, 0x1017c314u},
                                 BehaviorParam{0x030ff774u, 0x18u, 0x1017c338u},
                                 BehaviorParam{0x030ff774u, 0x1cu, 0x1017c304u},
                                 BehaviorParam{0x030ff774u, 0x20u, 0x1017c344u},
                                 BehaviorParam{0x030ff810u, 0x24u, 0x1017c30cu},
                                 BehaviorParam{0x030ff740u, 0x28u, 0x1017c320u},
                                 BehaviorParam{0x030ff740u, 0x30u, 0x1017c32cu},
                                 BehaviorParam{0x030ff740u, 0x38u, 0x1017c350u},
                                 BehaviorParam{0x030ff740u, 0x40u, 0x1017c35cu},
                                 BehaviorParam{0x030ff89cu, 0x48u, 0x1017c368u},
                                 BehaviorParam{0x030ff92cu, 0x4cu,
                                               0x1017c388u}>)); // GanonBeastFirstMessage
BOTW_EXPORT(
    0x029be7f8,
    (&loadBehaviorParams<BehaviorParam{0x030ff774u, 0x14u, 0x1017c840u},
                         BehaviorParam{0x030ff774u, 0x18u, 0x1017c80cu},
                         BehaviorParam{0x030ff774u, 0x1cu, 0x1017c818u},
                         BehaviorParam{0x030ff7a8u, 0x20u, 0x1017c7d4u},
                         BehaviorParam{0x030ff7a8u, 0x24u, 0x1017c84cu},
                         BehaviorParam{0x030ff740u, 0x28u, 0x1017c85cu},
                         BehaviorParam{0x030ff740u, 0x30u, 0x1017c7f4u},
                         BehaviorParam{0x030ff740u, 0x38u, 0x1017c86cu},
                         BehaviorParam{0x030ff740u, 0x40u, 0x1017c800u},
                         BehaviorParam{0x030ff740u, 0x48u, 0x1017c7e4u},
                         BehaviorParam{0x030ff92cu, 0x50u, 0x1017c82cu}>)); // GiantGuardWeakPoint
BOTW_EXPORT(
    0x029bfa8c,
    (&loadBehaviorParams<BehaviorParam{0x030ff774u, 0x14u, 0x1017c9e0u},
                         BehaviorParam{0x030ff774u, 0x18u, 0x1017c9a4u},
                         BehaviorParam{0x030ff774u, 0x1cu, 0x1017c9ecu},
                         BehaviorParam{0x030ff7a8u, 0x20u, 0x1017c9b0u},
                         BehaviorParam{0x030ff7a8u, 0x24u, 0x1017c9c0u},
                         BehaviorParam{0x030ff7a8u, 0x28u, 0x1017c998u},
                         BehaviorParam{0x030ff7a8u, 0x2cu, 0x1017c9fcu},
                         BehaviorParam{0x030ff740u, 0x30u, 0x1017c990u},
                         BehaviorParam{0x030ff740u, 0x38u, 0x1017ca08u},
                         BehaviorParam{0x030ff740u, 0x40u, 0x1017ca18u},
                         BehaviorParam{0x030ff740u, 0x48u, 0x1017ca28u},
                         BehaviorParam{0x030ff740u, 0x50u, 0x1017ca38u},
                         BehaviorParam{0x030ff740u, 0x58u, 0x1017ca4cu},
                         BehaviorParam{0x030ff740u, 0x60u, 0x1017ca60u},
                         BehaviorParam{0x030ff92cu, 0x68u, 0x1017c9ccu}>)); // GiantWeaponGrabAS
BOTW_EXPORT(0x029c2e78, (&loadBehaviorParams<BehaviorParam{
                             0x030ff8e4u, 0x14u, 0x1017d128u}>)); // IgnoreGiantArmorCondition
BOTW_EXPORT(0x029c5150,
            (&loadBehaviorParams<BehaviorParam{0x030ff7a8u, 0x14u, 0x1017d760u},
                                 BehaviorParam{0x030ff92cu, 0x18u,
                                               0x1017d770u}>)); // LynelBodyFitToGroundNormal
BOTW_EXPORT(0x029c5acc,
            (&loadBehaviorParams<BehaviorParam{0x030ff774u, 0x14u, 0x1017d830u},
                                 BehaviorParam{0x030ff7a8u, 0x18u, 0x1017d874u},
                                 BehaviorParam{0x030ff7a8u, 0x1cu, 0x1017d888u},
                                 BehaviorParam{0x030ff7a8u, 0x20u, 0x1017d89cu},
                                 BehaviorParam{0x030ff7a8u, 0x24u, 0x1017d8b0u},
                                 BehaviorParam{0x030ff7a8u, 0x28u, 0x1017d8c4u},
                                 BehaviorParam{0x030ff810u, 0x2cu, 0x1017d850u},
                                 BehaviorParam{0x030ff810u, 0x30u, 0x1017d860u},
                                 BehaviorParam{0x030ff810u, 0x34u, 0x1017d8d8u},
                                 BehaviorParam{0x030ff740u, 0x38u,
                                               0x1017d840u}>)); // LynelGearAttackCollision
BOTW_EXPORT(
    0x029c5e88,
    (&loadBehaviorParams<BehaviorParam{0x030ff7a8u, 0x14u, 0x1017d98cu},
                         BehaviorParam{0x030ff7a8u, 0x18u, 0x1017d99cu},
                         BehaviorParam{0x030ff92cu, 0x1cu, 0x1017d9acu}>)); // LynelStandBody
BOTW_EXPORT(
    0x029c7138,
    (&loadBehaviorParams<BehaviorParam{0x030ff7a8u, 0x14u, 0x1017dca8u},
                         BehaviorParam{0x030ff7a8u, 0x18u, 0x1017dcb0u},
                         BehaviorParam{0x030ff7a8u, 0x1cu, 0x1017dcb8u},
                         BehaviorParam{0x030ff7a8u, 0x20u, 0x1017dcc0u},
                         BehaviorParam{0x030ff7a8u, 0x24u, 0x1017dcecu},
                         BehaviorParam{0x030ff7a8u, 0x28u, 0x1017dcc8u},
                         BehaviorParam{0x030ff7a8u, 0x2cu, 0x1017dcd4u},
                         BehaviorParam{0x030ff7a8u, 0x30u, 0x1017dce0u},
                         BehaviorParam{0x030ff7a8u, 0x34u, 0x1017dcf8u},
                         BehaviorParam{0x030ff7a8u, 0x38u, 0x1017dd04u}>)); // NeckParamChange
BOTW_EXPORT(0x029c836c,
            (&loadBehaviorParams<BehaviorParam{0x030ff774u, 0x14u, 0x1017df60u},
                                 BehaviorParam{0x030ff7a8u, 0x18u, 0x1017df40u},
                                 BehaviorParam{0x030ff7a8u, 0x1cu, 0x1017df70u},
                                 BehaviorParam{0x030ff810u, 0x20u,
                                               0x1017df50u}>)); // NeckRotateToPlayerAndNPC
BOTW_EXPORT(
    0x029c9c40,
    (&loadBehaviorParams<BehaviorParam{0x030ff92cu, 0x14u, 0x1017e690u}>)); // OctarockHideForm
BOTW_EXPORT(
    0x029c9f94,
    (&loadBehaviorParams<BehaviorParam{0x030ff92cu, 0x14u, 0x1017e780u}>)); // OctarockHideHPGage
BOTW_EXPORT(
    0x029cde3c,
    (&loadBehaviorParams<BehaviorParam{0x030ff774u, 0x14u, 0x1017f1a0u},
                         BehaviorParam{0x030ff774u, 0x18u, 0x1017f1ccu},
                         BehaviorParam{0x030ff740u, 0x1cu, 0x1017f1d8u},
                         BehaviorParam{0x030ff740u, 0x24u, 0x1017f1acu},
                         BehaviorParam{0x030ff740u, 0x2cu, 0x1017f1bcu}>)); // PlayASWithBurnState
BOTW_EXPORT(0x029cfe04,
            (&loadBehaviorParams<BehaviorParam{0x030ff810u, 0x14u, 0x1017f854u},
                                 BehaviorParam{0x030ff8e4u, 0x18u,
                                               0x1017f838u}>)); // PriestBossUrbosasFuryEShock
BOTW_EXPORT(
    0x029d29d8,
    (&loadBehaviorParams<BehaviorParam{0x030ff89cu, 0x14u, 0x10180098u}>)); // SealNoPlayerNotice
BOTW_EXPORT(
    0x029d2aec,
    (&loadBehaviorParams<BehaviorParam{0x030ff89cu, 0x14u, 0x10180134u}>)); // SealNoticePlayerSound
BOTW_EXPORT(0x029d7d98,
            (&loadBehaviorParams<BehaviorParam{0x030ff740u, 0x14u, 0x10181930u},
                                 BehaviorParam{0x030ff7dcu, 0x1cu, 0x1018193cu},
                                 BehaviorParam{0x030ff7dcu, 0x20u, 0x1018194cu},
                                 BehaviorParam{0x030ff7dcu, 0x24u, 0x1018195cu},
                                 BehaviorParam{0x030ff7dcu, 0x28u,
                                               0x1018196cu}>)); // SetLocalBoneOffsetRandom
BOTW_EXPORT(0x029dac9c,
            (&loadBehaviorParams<BehaviorParam{0x030ff774u, 0x14u, 0x101825e8u},
                                 BehaviorParam{0x030ff810u, 0x18u, 0x101825c8u},
                                 BehaviorParam{0x030ff810u, 0x1cu, 0x101825f4u},
                                 BehaviorParam{0x030ff740u, 0x20u, 0x101825dcu}>)); // ShowMessage3D
BOTW_EXPORT(
    0x029dbaa8,
    (&loadBehaviorParams<BehaviorParam{0x030ff92cu, 0x14u, 0x10182870u}>)); // SimpleAtvUnitDlgStop
BOTW_EXPORT(0x029dd41c,
            (&loadBehaviorParams<BehaviorParam{0x030ff774u, 0x14u, 0x10182df0u},
                                 BehaviorParam{0x030ff774u, 0x18u, 0x10182dd8u},
                                 BehaviorParam{0x030ff774u, 0x1cu, 0x10182e14u},
                                 BehaviorParam{0x030ff774u, 0x20u, 0x10182de0u},
                                 BehaviorParam{0x030ff810u, 0x24u, 0x10182de8u},
                                 BehaviorParam{0x030ff740u, 0x28u, 0x10182dfcu},
                                 BehaviorParam{0x030ff740u, 0x30u, 0x10182e08u},
                                 BehaviorParam{0x030ff92cu, 0x38u,
                                               0x10182e20u}>)); // SimpleAtvUnitOpenSimpleDialog
BOTW_EXPORT(0x029de900,
            (&loadBehaviorParams<BehaviorParam{0x030ff774u, 0x9cu, 0x101832acu},
                                 BehaviorParam{0x030ff7a8u, 0xa0u, 0x101832b4u},
                                 BehaviorParam{0x030ff7a8u, 0xa4u, 0x101832a4u},
                                 BehaviorParam{0x030ff7a8u, 0xa8u, 0x10183328u},
                                 BehaviorParam{0x030ff810u, 0xacu, 0x101832f8u},
                                 BehaviorParam{0x030ff810u, 0xb0u, 0x10183334u},
                                 BehaviorParam{0x030ff810u, 0xb4u, 0x10183340u},
                                 BehaviorParam{0x030ff810u, 0xb8u, 0x101832bcu},
                                 BehaviorParam{0x030ff810u, 0xbcu, 0x10183350u},
                                 BehaviorParam{0x030ff810u, 0xc0u, 0x101832ecu},
                                 BehaviorParam{0x030ff810u, 0xc4u, 0x10183308u},
                                 BehaviorParam{0x030ff810u, 0xc8u, 0x10183360u},
                                 BehaviorParam{0x030ff810u, 0xccu, 0x10183318u},
                                 BehaviorParam{0x030ff810u, 0xd0u, 0x101832ccu},
                                 BehaviorParam{0x030ff810u, 0xd4u, 0x10183370u},
                                 BehaviorParam{0x030ff810u, 0xd8u, 0x101832dcu}>)); // SpeedTerror
BOTW_EXPORT(0x029deffc,
            (&loadBehaviorParams<BehaviorParam{0x030ff774u, 0x14u, 0x101834b4u},
                                 BehaviorParam{0x030ff774u, 0x18u, 0x101834a8u},
                                 BehaviorParam{0x030ff810u, 0x1cu, 0x101834c0u},
                                 BehaviorParam{0x030ff740u, 0x20u, 0x10183490u},
                                 BehaviorParam{0x030ff740u, 0x28u, 0x1018349cu}>)); // SubAS
BOTW_EXPORT(
    0x032df9ac,
    (&loadBehaviorParams<BehaviorParam{0x030ff7a8u, 0x14u, 0x102ab17cu},
                         BehaviorParam{0x030ff7a8u, 0x18u, 0x102ab130u},
                         BehaviorParam{0x030ff7a8u, 0x1cu, 0x102ab144u},
                         BehaviorParam{0x030ff7a8u, 0x20u, 0x102ab158u},
                         BehaviorParam{0x030ff7a8u, 0x24u, 0x102ab108u},
                         BehaviorParam{0x030ff7a8u, 0x28u, 0x102ab0d8u},
                         BehaviorParam{0x030ff7a8u, 0x2cu, 0x102ab0e8u},
                         BehaviorParam{0x030ff7a8u, 0x30u, 0x102ab11cu},
                         BehaviorParam{0x030ff7a8u, 0x34u, 0x102ab18cu},
                         BehaviorParam{0x030ff7a8u, 0x38u, 0x102ab1a0u},
                         BehaviorParam{0x030ff7a8u, 0x3cu, 0x102ab0f8u},
                         BehaviorParam{0x030ff7a8u, 0x40u, 0x102ab1b4u},
                         BehaviorParam{0x030ff7a8u, 0x44u, 0x102ab16cu},
                         BehaviorParam{0x030ff7a8u, 0x48u, 0x102ab1ccu}>)); // HorseSlipBehavior
BOTW_EXPORT(
    0x0332d00c,
    (&loadBehaviorParams<BehaviorParam{0x030ff774u, 0x14u, 0x102b1bf4u},
                         BehaviorParam{0x030ff7a8u, 0x18u, 0x102b1bfcu},
                         BehaviorParam{0x030ff7a8u, 0x1cu, 0x102b1c70u},
                         BehaviorParam{0x030ff810u, 0x20u, 0x102b1c40u},
                         BehaviorParam{0x030ff810u, 0x24u, 0x102b1c84u},
                         BehaviorParam{0x030ff810u, 0x28u, 0x102b1c90u},
                         BehaviorParam{0x030ff810u, 0x2cu, 0x102b1c04u},
                         BehaviorParam{0x030ff810u, 0x30u, 0x102b1ca0u},
                         BehaviorParam{0x030ff810u, 0x34u, 0x102b1c34u},
                         BehaviorParam{0x030ff810u, 0x38u, 0x102b1c50u},
                         BehaviorParam{0x030ff810u, 0x3cu, 0x102b1cb0u},
                         BehaviorParam{0x030ff810u, 0x40u, 0x102b1c60u},
                         BehaviorParam{0x030ff810u, 0x44u, 0x102b1c14u},
                         BehaviorParam{0x030ff810u, 0x48u, 0x102b1cc0u},
                         BehaviorParam{0x030ff810u, 0x4cu, 0x102b1c24u}>)); // TerrorBehavior

} // namespace uking::behavior
