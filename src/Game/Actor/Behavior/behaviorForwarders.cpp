// Verified against Wii U v208.
#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

namespace {

template <u32 TargetAddr> [[maybe_unused]] void forwardBehaviorVoid(ksys::act::ai::Behavior* self) {
    botw::abi::tail_call<void>(TargetAddr, self);
}

template <u32 TargetAddr>
[[maybe_unused]] bool forwardBehaviorInit(ksys::act::ai::Behavior* self, sead::Heap* heap) {
    return botw::abi::tail_call<bool>(TargetAddr, self, heap);
}

template <u32 TargetAddr> [[maybe_unused]] bool forwardBehaviorBool(ksys::act::ai::Behavior* self) {
    return botw::abi::tail_call<bool>(TargetAddr, self);
}

} // namespace

BOTW_EXPORT(0x029ad908,
            &forwardBehaviorVoid<0x029ad7ccu>); // uking::behavior::AirWallCollisionSpecify::calc
BOTW_EXPORT(0x029b0a80,
            &forwardBehaviorVoid<0x029dc940u>); // uking::behavior::BeastGanonLastBlowOffMes::enter
BOTW_EXPORT(0x029b0bcc,
            &forwardBehaviorVoid<0x029dc948u>); // uking::behavior::BeastGanonLastBlowOffMes::leave
BOTW_EXPORT(0x029b1760,
            &forwardBehaviorInit<0x029dd06cu>); // uking::behavior::BeastGanonWPPrincessShout::init_
BOTW_EXPORT(0x029b1764,
            &forwardBehaviorVoid<0x029dd1dcu>); // uking::behavior::BeastGanonWPPrincessShout::enter
BOTW_EXPORT(0x029b1768,
            &forwardBehaviorVoid<0x029dd380u>); // uking::behavior::BeastGanonWPPrincessShout::calc
BOTW_EXPORT(0x029b176c,
            &forwardBehaviorVoid<0x029dd418u>); // uking::behavior::BeastGanonWPPrincessShout::leave
BOTW_EXPORT(0x029b2acc,
            &forwardBehaviorInit<0x029c604cu>); // uking::behavior::CancelMessageSendToParts::init_
BOTW_EXPORT(0x029b2ad0,
            &forwardBehaviorVoid<0x029c612cu>); // uking::behavior::CancelMessageSendToParts::enter
BOTW_EXPORT(0x029b2ad4,
            &forwardBehaviorVoid<0x029c6180u>); // uking::behavior::CancelMessageSendToParts::calc
BOTW_EXPORT(0x029b2ad8,
            &forwardBehaviorVoid<0x029c6184u>); // uking::behavior::CancelMessageSendToParts::leave
BOTW_EXPORT(
    0x029b2adc,
    &forwardBehaviorVoid<0x029c61d8u>); // uking::behavior::CancelMessageSendToParts::loadParams
BOTW_EXPORT(0x029b2cfc,
            &forwardBehaviorInit<0x0332cdb4u>); // uking::behavior::CanRideAnimalTerror::init_
BOTW_EXPORT(0x029b2f80,
            &forwardBehaviorVoid<0x0332cf80u>); // uking::behavior::CanRideAnimalTerror::leave
BOTW_EXPORT(
    0x029b3210,
    &forwardBehaviorVoid<0x029b3208u>); // uking::behavior::CastleBarrierCollisionSpecify::enter
BOTW_EXPORT(
    0x029b321c,
    &forwardBehaviorVoid<0x029b3214u>); // uking::behavior::CastleBarrierCollisionSpecify::leave
BOTW_EXPORT(0x029b54c4, &forwardBehaviorInit<0x029b5334u>); // uking::behavior::CreateEasel::init_
BOTW_EXPORT(0x029b54c8, &forwardBehaviorVoid<0x029b5338u>); // uking::behavior::CreateEasel::enter
BOTW_EXPORT(0x029b54cc, &forwardBehaviorVoid<0x029b533cu>); // uking::behavior::CreateEasel::calc
BOTW_EXPORT(0x029b54d0, &forwardBehaviorVoid<0x029b5340u>); // uking::behavior::CreateEasel::leave
BOTW_EXPORT(0x029b54d4,
            &forwardBehaviorVoid<0x029b5344u>); // uking::behavior::CreateEasel::loadParams
BOTW_EXPORT(0x029b62b4, &forwardBehaviorVoid<0x029b624cu>); // uking::behavior::DisableCloth::enter
BOTW_EXPORT(0x029b6324, &forwardBehaviorVoid<0x029b62bcu>); // uking::behavior::DisableCloth::leave
BOTW_EXPORT(0x029b90f8,
            &forwardBehaviorInit<0x029b9a14u>); // uking::behavior::EnemyFrontNeckRotate::init_
BOTW_EXPORT(0x029b90fc,
            &forwardBehaviorVoid<0x029b9a18u>); // uking::behavior::EnemyFrontNeckRotate::enter
BOTW_EXPORT(0x029b9100,
            &forwardBehaviorVoid<0x029b9a1cu>); // uking::behavior::EnemyFrontNeckRotate::calc
BOTW_EXPORT(0x029b9104,
            &forwardBehaviorVoid<0x029b9a20u>); // uking::behavior::EnemyFrontNeckRotate::leave
BOTW_EXPORT(0x029b9a14,
            &forwardBehaviorInit<0x029c7414u>); // uking::behavior::EnemyNeckRotate::init_
BOTW_EXPORT(0x029b9a18,
            &forwardBehaviorVoid<0x029c741cu>); // uking::behavior::EnemyNeckRotate::enter
BOTW_EXPORT(0x029b9a1c,
            &forwardBehaviorVoid<0x029c7464u>); // uking::behavior::EnemyNeckRotate::calc
BOTW_EXPORT(0x029b9a20,
            &forwardBehaviorVoid<0x029c760cu>); // uking::behavior::EnemyNeckRotate::leave
BOTW_EXPORT(0x029b9a24,
            &forwardBehaviorVoid<0x029c7614u>); // uking::behavior::EnemyNeckRotate::loadParams
BOTW_EXPORT(
    0x029b9cd4,
    &forwardBehaviorInit<0x029b9a14u>); // uking::behavior::EnemyNeckRotateToOffsetAng::init_
BOTW_EXPORT(
    0x029b9cd8,
    &forwardBehaviorVoid<0x029b9a18u>); // uking::behavior::EnemyNeckRotateToOffsetAng::enter
BOTW_EXPORT(0x029b9cdc,
            &forwardBehaviorVoid<0x029b9a1cu>); // uking::behavior::EnemyNeckRotateToOffsetAng::calc
BOTW_EXPORT(
    0x029b9ce0,
    &forwardBehaviorVoid<0x029b9a20u>); // uking::behavior::EnemyNeckRotateToOffsetAng::leave
BOTW_EXPORT(0x029bb0f4, &forwardBehaviorVoid<0x029bad94u>); // uking::behavior::FadeLeaf::calc
BOTW_EXPORT(0x029bdb48, &forwardBehaviorInit<0x029ba500u>); // uking::behavior::GiantEyeBlink::init_
BOTW_EXPORT(0x029bdb4c, &forwardBehaviorVoid<0x029ba61cu>); // uking::behavior::GiantEyeBlink::enter
BOTW_EXPORT(0x029bdb50, &forwardBehaviorVoid<0x029ba75cu>); // uking::behavior::GiantEyeBlink::calc
BOTW_EXPORT(0x029bdb54, &forwardBehaviorVoid<0x029ba6a4u>); // uking::behavior::GiantEyeBlink::leave
BOTW_EXPORT(0x029bdb58,
            &forwardBehaviorVoid<0x029ba874u>); // uking::behavior::GiantEyeBlink::loadParams
BOTW_EXPORT(0x029c0438,
            &forwardBehaviorInit<0x029e482cu>); // uking::behavior::GuardFrontBarrier::init_
BOTW_EXPORT(0x029c0cc8,
            &forwardBehaviorInit<0x029c0438u>); // uking::behavior::GuardToTargetBarrier::init_
BOTW_EXPORT(0x029c0ccc,
            &forwardBehaviorVoid<0x029c043cu>); // uking::behavior::GuardToTargetBarrier::enter
BOTW_EXPORT(0x029c0cd0,
            &forwardBehaviorVoid<0x029c0580u>); // uking::behavior::GuardToTargetBarrier::calc
BOTW_EXPORT(0x029c0cd4,
            &forwardBehaviorVoid<0x029c06c4u>); // uking::behavior::GuardToTargetBarrier::leave
BOTW_EXPORT(0x029c0cd8,
            &forwardBehaviorVoid<0x029c07a0u>); // uking::behavior::GuardToTargetBarrier::loadParams
BOTW_EXPORT(0x029c4270, &forwardBehaviorVoid<0x029c875cu>); // uking::behavior::InWaterNoise::enter
BOTW_EXPORT(0x029c42ec, &forwardBehaviorVoid<0x029c87b0u>); // uking::behavior::InWaterNoise::leave
BOTW_EXPORT(0x029c42f0,
            &forwardBehaviorVoid<0x029c86a0u>); // uking::behavior::InWaterNoise::loadParams
BOTW_EXPORT(0x029c4730,
            &forwardBehaviorVoid<0x029c3044u>); // uking::behavior::LookAtOwnedHorse::enter
BOTW_EXPORT(0x029c4918,
            &forwardBehaviorVoid<0x029c36a4u>); // uking::behavior::LookAtOwnedHorse::leave
BOTW_EXPORT(0x029c77c0,
            &forwardBehaviorInit<0x029c7414u>); // uking::behavior::NeckRotateToPlayer::init_
BOTW_EXPORT(0x029c77c4,
            &forwardBehaviorVoid<0x029c741cu>); // uking::behavior::NeckRotateToPlayer::enter
BOTW_EXPORT(0x029c77c8,
            &forwardBehaviorVoid<0x029c7464u>); // uking::behavior::NeckRotateToPlayer::calc
BOTW_EXPORT(0x029c77cc,
            &forwardBehaviorVoid<0x029c760cu>); // uking::behavior::NeckRotateToPlayer::leave
BOTW_EXPORT(0x029c77d0,
            &forwardBehaviorVoid<0x029c7614u>); // uking::behavior::NeckRotateToPlayer::loadParams
BOTW_EXPORT(0x029c8f1c,
            &forwardBehaviorVoid<0x029c9280u>); // uking::behavior::NoSensorBombLandNoise::leave
BOTW_EXPORT(0x029c90a4,
            &forwardBehaviorVoid<0x029c9284u>); // uking::behavior::NoSensorHoldNoise::enter
BOTW_EXPORT(0x029c97c8,
            &forwardBehaviorVoid<0x029c741cu>); // uking::behavior::NPCTerrorNeckControl::enter
BOTW_EXPORT(0x029c97cc,
            &forwardBehaviorVoid<0x029c7464u>); // uking::behavior::NPCTerrorNeckControl::calc
BOTW_EXPORT(0x029c97d0,
            &forwardBehaviorVoid<0x029c760cu>); // uking::behavior::NPCTerrorNeckControl::leave
BOTW_EXPORT(0x029c97d4,
            &forwardBehaviorVoid<0x029c7614u>); // uking::behavior::NPCTerrorNeckControl::loadParams
BOTW_EXPORT(0x029c9f90,
            &forwardBehaviorVoid<0x029c9eb4u>); // uking::behavior::OctarockHideHPGage::leave
BOTW_EXPORT(
    0x029cafe0,
    &forwardBehaviorVoid<0x029caa58u>); // uking::behavior::OnChangeXLinkCreateAtTarget::enter
BOTW_EXPORT(
    0x029cafe4,
    &forwardBehaviorVoid<0x029caa68u>); // uking::behavior::OnChangeXLinkCreateAtTarget::calc
BOTW_EXPORT(
    0x029cafe8,
    &forwardBehaviorVoid<0x029caa6cu>); // uking::behavior::OnChangeXLinkCreateAtTarget::leave
BOTW_EXPORT(
    0x029cbc7c,
    &forwardBehaviorVoid<0x029caa58u>); // uking::behavior::OnChangeXLinkCreateForLocator::enter
BOTW_EXPORT(
    0x029cbc80,
    &forwardBehaviorVoid<0x029caa68u>); // uking::behavior::OnChangeXLinkCreateForLocator::calc
BOTW_EXPORT(
    0x029cbc84,
    &forwardBehaviorVoid<0x029caa6cu>); // uking::behavior::OnChangeXLinkCreateForLocator::leave
BOTW_EXPORT(
    0x029cc3e8,
    &forwardBehaviorInit<0x029caa50u>); // uking::behavior::OnChangeXLinkCreateTrgDrop::init_
BOTW_EXPORT(
    0x029cc3ec,
    &forwardBehaviorVoid<0x029caa58u>); // uking::behavior::OnChangeXLinkCreateTrgDrop::enter
BOTW_EXPORT(0x029cc3f0,
            &forwardBehaviorVoid<0x029caa68u>); // uking::behavior::OnChangeXLinkCreateTrgDrop::calc
BOTW_EXPORT(
    0x029cc3f4,
    &forwardBehaviorVoid<0x029caa6cu>); // uking::behavior::OnChangeXLinkCreateTrgDrop::leave
BOTW_EXPORT(0x029ccb84,
            &forwardBehaviorVoid<0x029cca04u>); // uking::behavior::OnStateXLinkCreate::leave
BOTW_EXPORT(
    0x029ccd90,
    &forwardBehaviorInit<0x029cd008u>); // uking::behavior::OnTrgGuardOffTargetXLinkCreate::init_
BOTW_EXPORT(
    0x029ccd94,
    &forwardBehaviorVoid<0x029cd010u>); // uking::behavior::OnTrgGuardOffTargetXLinkCreate::enter
BOTW_EXPORT(
    0x029ccd98,
    &forwardBehaviorVoid<0x029cd014u>); // uking::behavior::OnTrgGuardOffTargetXLinkCreate::calc
BOTW_EXPORT(
    0x029ccd9c,
    &forwardBehaviorVoid<0x029cd0d0u>); // uking::behavior::OnTrgGuardOffTargetXLinkCreate::leave
BOTW_EXPORT(0x029ccda0,
            &forwardBehaviorVoid<
                0x029cd0d4u>); // uking::behavior::OnTrgGuardOffTargetXLinkCreate::loadParams
BOTW_EXPORT(0x029ce8bc,
            &forwardBehaviorInit<0x029c86fcu>); // uking::behavior::PlayerLandNoise::init_
BOTW_EXPORT(0x029ce8c0,
            &forwardBehaviorVoid<0x029c442cu>); // uking::behavior::PlayerLandNoise::enter
BOTW_EXPORT(0x029ce974,
            &forwardBehaviorVoid<0x029c87b0u>); // uking::behavior::PlayerLandNoise::leave
BOTW_EXPORT(0x029ce978,
            &forwardBehaviorVoid<0x029c86a0u>); // uking::behavior::PlayerLandNoise::loadParams
BOTW_EXPORT(
    0x029d0174,
    &forwardBehaviorVoid<0x029d0028u>); // uking::behavior::RagdollSmallDamageIdxChanger::leave
BOTW_EXPORT(0x029d1334,
            &forwardBehaviorVoid<0x029d127cu>); // uking::behavior::SandwormBgmControl::enter
BOTW_EXPORT(
    0x029d3050,
    &forwardBehaviorInit<0x029d4c98u>); // uking::behavior::SetAcceptOnlyBombDCCallback::init_
BOTW_EXPORT(
    0x029d3098,
    &forwardBehaviorVoid<0x029d4cecu>); // uking::behavior::SetAcceptOnlyBombDCCallback::calc
BOTW_EXPORT(
    0x029d309c,
    &forwardBehaviorVoid<0x029d4cf0u>); // uking::behavior::SetAcceptOnlyBombDCCallback::leave
BOTW_EXPORT(0x029d32d8,
            &forwardBehaviorInit<0x029d4c98u>); // uking::behavior::SetAllNoDamageDCCallback::init_
BOTW_EXPORT(0x029d32dc,
            &forwardBehaviorVoid<0x029d4ca0u>); // uking::behavior::SetAllNoDamageDCCallback::enter
BOTW_EXPORT(0x029d32e0,
            &forwardBehaviorVoid<0x029d4cecu>); // uking::behavior::SetAllNoDamageDCCallback::calc
BOTW_EXPORT(0x029d32e4,
            &forwardBehaviorVoid<0x029d4cf0u>); // uking::behavior::SetAllNoDamageDCCallback::leave
BOTW_EXPORT(
    0x029d32e8,
    &forwardBehaviorVoid<0x029d4d34u>); // uking::behavior::SetAllNoDamageDCCallback::loadParams
BOTW_EXPORT(0x029d3444,
            &forwardBehaviorInit<0x029d4c98u>); // uking::behavior::SetAllOneDamageDCCallback::init_
BOTW_EXPORT(0x029d3448,
            &forwardBehaviorVoid<0x029d4ca0u>); // uking::behavior::SetAllOneDamageDCCallback::enter
BOTW_EXPORT(0x029d344c,
            &forwardBehaviorVoid<0x029d4cecu>); // uking::behavior::SetAllOneDamageDCCallback::calc
BOTW_EXPORT(0x029d3450,
            &forwardBehaviorVoid<0x029d4cf0u>); // uking::behavior::SetAllOneDamageDCCallback::leave
BOTW_EXPORT(
    0x029d3454,
    &forwardBehaviorVoid<0x029d4d34u>); // uking::behavior::SetAllOneDamageDCCallback::loadParams
BOTW_EXPORT(0x029d47a8,
            &forwardBehaviorInit<0x029d4864u>); // uking::behavior::SetChemicalOffensive::init_
BOTW_EXPORT(0x029d47ac,
            &forwardBehaviorVoid<0x029d486cu>); // uking::behavior::SetChemicalOffensive::enter
BOTW_EXPORT(0x029d47b0,
            &forwardBehaviorVoid<0x029d48e4u>); // uking::behavior::SetChemicalOffensive::calc
BOTW_EXPORT(0x029d47b4,
            &forwardBehaviorVoid<0x029d48e8u>); // uking::behavior::SetChemicalOffensive::leave
BOTW_EXPORT(0x029d47b8,
            &forwardBehaviorVoid<0x029d4968u>); // uking::behavior::SetChemicalOffensive::loadParams
BOTW_EXPORT(0x029d4f20,
            &forwardBehaviorVoid<0x029d4cecu>); // uking::behavior::SetDefenselessDCCallback::calc
BOTW_EXPORT(0x029d5640,
            &forwardBehaviorInit<0x029d4864u>); // uking::behavior::SetEnemyChemicalPower::init_
BOTW_EXPORT(0x029d5644,
            &forwardBehaviorVoid<0x029d486cu>); // uking::behavior::SetEnemyChemicalPower::enter
BOTW_EXPORT(0x029d5648,
            &forwardBehaviorVoid<0x029d48e4u>); // uking::behavior::SetEnemyChemicalPower::calc
BOTW_EXPORT(0x029d564c,
            &forwardBehaviorVoid<0x029d48e8u>); // uking::behavior::SetEnemyChemicalPower::leave
BOTW_EXPORT(
    0x029d5650,
    &forwardBehaviorVoid<0x029d4968u>); // uking::behavior::SetEnemyChemicalPower::loadParams
BOTW_EXPORT(
    0x029d57f8,
    &forwardBehaviorInit<0x029d4c98u>); // uking::behavior::SetFixedNoActionDCCallBack::init_
BOTW_EXPORT(
    0x029d57fc,
    &forwardBehaviorVoid<0x029d4ca0u>); // uking::behavior::SetFixedNoActionDCCallBack::enter
BOTW_EXPORT(0x029d5800,
            &forwardBehaviorVoid<0x029d4cecu>); // uking::behavior::SetFixedNoActionDCCallBack::calc
BOTW_EXPORT(
    0x029d5804,
    &forwardBehaviorVoid<0x029d4cf0u>); // uking::behavior::SetFixedNoActionDCCallBack::leave
BOTW_EXPORT(
    0x029d5808,
    &forwardBehaviorVoid<0x029d4d34u>); // uking::behavior::SetFixedNoActionDCCallBack::loadParams
BOTW_EXPORT(0x029d5fc0,
            &forwardBehaviorInit<0x029d4c98u>); // uking::behavior::SetIgnoreDrownDCCallBack::init_
BOTW_EXPORT(0x029d5fc4,
            &forwardBehaviorVoid<0x029d4ca0u>); // uking::behavior::SetIgnoreDrownDCCallBack::enter
BOTW_EXPORT(0x029d5fc8,
            &forwardBehaviorVoid<0x029d4cecu>); // uking::behavior::SetIgnoreDrownDCCallBack::calc
BOTW_EXPORT(0x029d5fcc,
            &forwardBehaviorVoid<0x029d4cf0u>); // uking::behavior::SetIgnoreDrownDCCallBack::leave
BOTW_EXPORT(
    0x029d5fd0,
    &forwardBehaviorVoid<0x029d4d34u>); // uking::behavior::SetIgnoreDrownDCCallBack::loadParams
BOTW_EXPORT(0x029d613c,
            &forwardBehaviorInit<0x029d4c98u>); // uking::behavior::SetIgnoreGustDCCallback::init_
BOTW_EXPORT(0x029d6140,
            &forwardBehaviorVoid<0x029d4ca0u>); // uking::behavior::SetIgnoreGustDCCallback::enter
BOTW_EXPORT(0x029d6144,
            &forwardBehaviorVoid<0x029d4cecu>); // uking::behavior::SetIgnoreGustDCCallback::calc
BOTW_EXPORT(0x029d6148,
            &forwardBehaviorVoid<0x029d4cf0u>); // uking::behavior::SetIgnoreGustDCCallback::leave
BOTW_EXPORT(
    0x029d614c,
    &forwardBehaviorVoid<0x029d4d34u>); // uking::behavior::SetIgnoreGustDCCallback::loadParams
BOTW_EXPORT(0x029d62a8,
            &forwardBehaviorInit<0x029d4c98u>); // uking::behavior::SetIgnoreHorseDamage::init_
BOTW_EXPORT(0x029d62ac,
            &forwardBehaviorVoid<0x029d4ca0u>); // uking::behavior::SetIgnoreHorseDamage::enter
BOTW_EXPORT(0x029d62b0,
            &forwardBehaviorVoid<0x029d4cecu>); // uking::behavior::SetIgnoreHorseDamage::calc
BOTW_EXPORT(0x029d62b4,
            &forwardBehaviorVoid<0x029d4cf0u>); // uking::behavior::SetIgnoreHorseDamage::leave
BOTW_EXPORT(0x029d62b8,
            &forwardBehaviorVoid<0x029d4d34u>); // uking::behavior::SetIgnoreHorseDamage::loadParams
BOTW_EXPORT(
    0x029d65f8,
    &forwardBehaviorVoid<0x029d4ca0u>); // uking::behavior::SetIgnoreMultiDamageDCCallback::enter
BOTW_EXPORT(
    0x029d65fc,
    &forwardBehaviorVoid<0x029d4cecu>); // uking::behavior::SetIgnoreMultiDamageDCCallback::calc
BOTW_EXPORT(
    0x029d6600,
    &forwardBehaviorVoid<0x029d4cf0u>); // uking::behavior::SetIgnoreMultiDamageDCCallback::leave
BOTW_EXPORT(
    0x029d6c34,
    &forwardBehaviorInit<0x029d4c98u>); // uking::behavior::SetIgnoreSmallHitDCCallBack::init_
BOTW_EXPORT(
    0x029d6c38,
    &forwardBehaviorVoid<0x029d4ca0u>); // uking::behavior::SetIgnoreSmallHitDCCallBack::enter
BOTW_EXPORT(
    0x029d6c3c,
    &forwardBehaviorVoid<0x029d4cecu>); // uking::behavior::SetIgnoreSmallHitDCCallBack::calc
BOTW_EXPORT(
    0x029d6c40,
    &forwardBehaviorVoid<0x029d4cf0u>); // uking::behavior::SetIgnoreSmallHitDCCallBack::leave
BOTW_EXPORT(
    0x029d6c44,
    &forwardBehaviorVoid<0x029d4d34u>); // uking::behavior::SetIgnoreSmallHitDCCallBack::loadParams
BOTW_EXPORT(
    0x029d7478,
    &forwardBehaviorInit<0x029d4c98u>); // uking::behavior::SetJustAvoidHit1DamageDCCB::init_
BOTW_EXPORT(
    0x029d747c,
    &forwardBehaviorVoid<0x029d4ca0u>); // uking::behavior::SetJustAvoidHit1DamageDCCB::enter
BOTW_EXPORT(0x029d7480,
            &forwardBehaviorVoid<0x029d4cecu>); // uking::behavior::SetJustAvoidHit1DamageDCCB::calc
BOTW_EXPORT(
    0x029d7484,
    &forwardBehaviorVoid<0x029d4cf0u>); // uking::behavior::SetJustAvoidHit1DamageDCCB::leave
BOTW_EXPORT(
    0x029d7488,
    &forwardBehaviorVoid<0x029d4d34u>); // uking::behavior::SetJustAvoidHit1DamageDCCB::loadParams
BOTW_EXPORT(0x029d8100,
            &forwardBehaviorInit<0x029d4c98u>); // uking::behavior::SetNoReactionDCCallBack::init_
BOTW_EXPORT(0x029d8104,
            &forwardBehaviorVoid<0x029d4ca0u>); // uking::behavior::SetNoReactionDCCallBack::enter
BOTW_EXPORT(0x029d8108,
            &forwardBehaviorVoid<0x029d4cecu>); // uking::behavior::SetNoReactionDCCallBack::calc
BOTW_EXPORT(0x029d810c,
            &forwardBehaviorVoid<0x029d4cf0u>); // uking::behavior::SetNoReactionDCCallBack::leave
BOTW_EXPORT(
    0x029d8110,
    &forwardBehaviorVoid<0x029d4d34u>); // uking::behavior::SetNoReactionDCCallBack::loadParams
BOTW_EXPORT(
    0x029d826c,
    &forwardBehaviorInit<0x029d4c98u>); // uking::behavior::SetNoWeakHitReactionDCCallBack::init_
BOTW_EXPORT(
    0x029d8270,
    &forwardBehaviorVoid<0x029d4ca0u>); // uking::behavior::SetNoWeakHitReactionDCCallBack::enter
BOTW_EXPORT(
    0x029d8274,
    &forwardBehaviorVoid<0x029d4cecu>); // uking::behavior::SetNoWeakHitReactionDCCallBack::calc
BOTW_EXPORT(
    0x029d8278,
    &forwardBehaviorVoid<0x029d4cf0u>); // uking::behavior::SetNoWeakHitReactionDCCallBack::leave
BOTW_EXPORT(0x029d827c,
            &forwardBehaviorVoid<
                0x029d4d34u>); // uking::behavior::SetNoWeakHitReactionDCCallBack::loadParams
BOTW_EXPORT(
    0x029d8600,
    &forwardBehaviorInit<0x029d4c98u>); // uking::behavior::SetPlayerLargeAttackDeathDCCB::init_
BOTW_EXPORT(
    0x029d8604,
    &forwardBehaviorVoid<0x029d4ca0u>); // uking::behavior::SetPlayerLargeAttackDeathDCCB::enter
BOTW_EXPORT(
    0x029d8608,
    &forwardBehaviorVoid<0x029d4cecu>); // uking::behavior::SetPlayerLargeAttackDeathDCCB::calc
BOTW_EXPORT(
    0x029d860c,
    &forwardBehaviorVoid<0x029d4cf0u>); // uking::behavior::SetPlayerLargeAttackDeathDCCB::leave
BOTW_EXPORT(0x029d8610,
            &forwardBehaviorVoid<
                0x029d4d34u>); // uking::behavior::SetPlayerLargeAttackDeathDCCB::loadParams
BOTW_EXPORT(
    0x029d8b7c,
    &forwardBehaviorInit<0x029d4c98u>); // uking::behavior::SetPopPoolDamageAttrDCCallback::init_
BOTW_EXPORT(
    0x029d8be8,
    &forwardBehaviorVoid<0x029d4cecu>); // uking::behavior::SetPopPoolDamageAttrDCCallback::calc
BOTW_EXPORT(
    0x029d8bec,
    &forwardBehaviorVoid<0x029d4cf0u>); // uking::behavior::SetPopPoolDamageAttrDCCallback::leave
BOTW_EXPORT(0x029d9a68,
            &forwardBehaviorInit<0x029d4c98u>); // uking::behavior::SetThroughArrow::init_
BOTW_EXPORT(0x029d9c04,
            &forwardBehaviorVoid<0x029d4cecu>); // uking::behavior::SetThroughArrow::calc
BOTW_EXPORT(0x029d9da4,
            &forwardBehaviorVoid<0x029d4d34u>); // uking::behavior::SetThroughArrow::loadParams
BOTW_EXPORT(0x029db37c,
            &forwardBehaviorVoid<0x029dac94u>); // uking::behavior::ShowRandomMessage3D::calc
BOTW_EXPORT(
    0x029dbd8c,
    &forwardBehaviorInit<0x029dc130u>); // uking::behavior::SimpleAtvUnitOpDlgRestWpTimeR3::init_
BOTW_EXPORT(
    0x029dbd90,
    &forwardBehaviorVoid<0x029dc290u>); // uking::behavior::SimpleAtvUnitOpDlgRestWpTimeR3::enter
BOTW_EXPORT(
    0x029dbd94,
    &forwardBehaviorVoid<0x029dc294u>); // uking::behavior::SimpleAtvUnitOpDlgRestWpTimeR3::calc
BOTW_EXPORT(
    0x029dbd98,
    &forwardBehaviorVoid<0x029dc4f8u>); // uking::behavior::SimpleAtvUnitOpDlgRestWpTimeR3::leave
BOTW_EXPORT(0x029dc93c,
            &forwardBehaviorInit<0x029dcbe8u>); // uking::behavior::SimpleAtvUnitOpenDlgRnd3::init_
BOTW_EXPORT(0x029dc940,
            &forwardBehaviorVoid<0x029dcc40u>); // uking::behavior::SimpleAtvUnitOpenDlgRnd3::enter
BOTW_EXPORT(0x029dc944,
            &forwardBehaviorVoid<0x029dcc44u>); // uking::behavior::SimpleAtvUnitOpenDlgRnd3::calc
BOTW_EXPORT(0x029dc948,
            &forwardBehaviorVoid<0x029dcc48u>); // uking::behavior::SimpleAtvUnitOpenDlgRnd3::leave
BOTW_EXPORT(0x029df740,
            &forwardBehaviorInit<0x029c8a08u>); // uking::behavior::SwarmPatternBeeAttack::init_
BOTW_EXPORT(0x029df744,
            &forwardBehaviorVoid<0x029c8a0cu>); // uking::behavior::SwarmPatternBeeAttack::enter
BOTW_EXPORT(0x029df94c,
            &forwardBehaviorVoid<0x029c8a14u>); // uking::behavior::SwarmPatternBeeAttack::leave
BOTW_EXPORT(0x029dfce0,
            &forwardBehaviorInit<0x029c8a08u>); // uking::behavior::SwarmPatternCross::init_
BOTW_EXPORT(0x029dff38,
            &forwardBehaviorVoid<0x029c8a10u>); // uking::behavior::SwarmPatternCross::calc
BOTW_EXPORT(0x029dff3c,
            &forwardBehaviorVoid<0x029c8a14u>); // uking::behavior::SwarmPatternCross::leave
BOTW_EXPORT(0x029e02a8,
            &forwardBehaviorInit<0x029c8a08u>); // uking::behavior::SwarmPatternDisc::init_
BOTW_EXPORT(0x029e0610,
            &forwardBehaviorVoid<0x029c8a10u>); // uking::behavior::SwarmPatternDisc::calc
BOTW_EXPORT(0x029e0614,
            &forwardBehaviorVoid<0x029c8a14u>); // uking::behavior::SwarmPatternDisc::leave
BOTW_EXPORT(0x029e0984,
            &forwardBehaviorInit<0x029c8a08u>); // uking::behavior::SwarmPatternDoubleRing::init_
BOTW_EXPORT(0x029e0b80,
            &forwardBehaviorVoid<0x029c8a10u>); // uking::behavior::SwarmPatternDoubleRing::calc
BOTW_EXPORT(0x029e0b84,
            &forwardBehaviorVoid<0x029c8a14u>); // uking::behavior::SwarmPatternDoubleRing::leave
BOTW_EXPORT(0x029e0f18,
            &forwardBehaviorInit<0x029df1d4u>); // uking::behavior::SwarmPatternHoldHomePos::init_
BOTW_EXPORT(0x029e0f1c,
            &forwardBehaviorVoid<0x029df1dcu>); // uking::behavior::SwarmPatternHoldHomePos::enter
BOTW_EXPORT(0x029e0f20,
            &forwardBehaviorVoid<0x029df2b0u>); // uking::behavior::SwarmPatternHoldHomePos::calc
BOTW_EXPORT(0x029e0f24,
            &forwardBehaviorVoid<0x029df2c4u>); // uking::behavior::SwarmPatternHoldHomePos::leave
BOTW_EXPORT(0x029e134c,
            &forwardBehaviorInit<0x029df1d4u>); // uking::behavior::SwarmPatternMovingSphere::init_
BOTW_EXPORT(
    0x029e335c,
    &forwardBehaviorVoid<0x029d4ca0u>); // uking::behavior::UnderSelectedReactionNoAction::enter
BOTW_EXPORT(
    0x029e3360,
    &forwardBehaviorVoid<0x029d4cecu>); // uking::behavior::UnderSelectedReactionNoAction::calc
BOTW_EXPORT(
    0x029e3364,
    &forwardBehaviorVoid<0x029d4cf0u>); // uking::behavior::UnderSelectedReactionNoAction::leave
BOTW_EXPORT(0x029e349c,
            &forwardBehaviorInit<0x029c7414u>); // uking::behavior::ViewLastAttackerPos::init_
BOTW_EXPORT(0x029e34a0,
            &forwardBehaviorVoid<0x029c741cu>); // uking::behavior::ViewLastAttackerPos::enter
BOTW_EXPORT(0x029e34a4,
            &forwardBehaviorVoid<0x029c7464u>); // uking::behavior::ViewLastAttackerPos::calc
BOTW_EXPORT(0x029e34a8,
            &forwardBehaviorVoid<0x029c760cu>); // uking::behavior::ViewLastAttackerPos::leave
BOTW_EXPORT(0x029e34ac,
            &forwardBehaviorVoid<0x029c7614u>); // uking::behavior::ViewLastAttackerPos::loadParams
BOTW_EXPORT(0x029e3d58,
            &forwardBehaviorInit<0x029cc978u>); // uking::behavior::XLinkCreateForSandworm::init_
BOTW_EXPORT(0x029e4654,
            &forwardBehaviorInit<0x029e4174u>); // uking::behavior::XLinkCreateModelTracks::init_
BOTW_EXPORT(0x029e469c,
            &forwardBehaviorVoid<0x029e44e0u>); // uking::behavior::XLinkCreateModelTracks::calc
BOTW_EXPORT(0x029e46a0,
            &forwardBehaviorVoid<0x029e4514u>); // uking::behavior::XLinkCreateModelTracks::leave
BOTW_EXPORT(
    0x029e46a4,
    &forwardBehaviorVoid<0x029e4518u>); // uking::behavior::XLinkCreateModelTracks::loadParams
BOTW_EXPORT(0x029e4ad4,
            &forwardBehaviorInit<0x029e4174u>); // uking::behavior::XLinkCreateToParts::init_
BOTW_EXPORT(0x029e4ad8,
            &forwardBehaviorVoid<0x029e44acu>); // uking::behavior::XLinkCreateToParts::enter
BOTW_EXPORT(0x029e4adc,
            &forwardBehaviorVoid<0x029e44e0u>); // uking::behavior::XLinkCreateToParts::calc
BOTW_EXPORT(0x029e4ae0,
            &forwardBehaviorVoid<0x029e4514u>); // uking::behavior::XLinkCreateToParts::leave
BOTW_EXPORT(0x032dff38,
            &forwardBehaviorInit<0x0332cdb4u>); // uking::behavior::HorseTerrorBehavior::init_
BOTW_EXPORT(0x032dff3c,
            &forwardBehaviorVoid<0x0332ced8u>); // uking::behavior::HorseTerrorBehavior::enter
BOTW_EXPORT(0x032e0218,
            &forwardBehaviorVoid<0x0332cf80u>); // uking::behavior::HorseTerrorBehavior::leave

} // namespace uking::behavior
