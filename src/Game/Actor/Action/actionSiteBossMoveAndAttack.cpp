// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSiteBossMoveAndAttack.h"

#include "Game/Actor/Action/actionSkeleton.h"
#include "Game/Actor/Action/actorCastView.h"

namespace uking::action {

namespace {

struct SiteBossActorView {
    BOTW_PAD(0x00, 0xf04);
    u8 mAttackController[4];
};
BOTW_CHECK_OFFSET(SiteBossActorView, mAttackController, 0xf04);

} // namespace

bool SiteBossMoveAndAttack::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a75cu, 0x1048a760u, 0x100a2fc4u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048a758u, 0x1048a754u, 0x100a2fb4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100a2fa4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100a2f94u>>(type);
}

bool SiteBossMoveAndAttack::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x023cf2f8u, this, heap);
}

void SiteBossMoveAndAttack::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x023cf300u, this, params);
    if (auto* boss = dynamicCastActor<SiteBossActorView, 0x10487aa4u, 0x10487aa0u, 0x100a3014u>(
            detail::ptrOf(mActor))) {
        if (botw::abi::call<u32>(0x02a1db18u, boss->mAttackController) == 0) {
            detail::setFailed(this);
        }
    }
}

void SiteBossMoveAndAttack::leave_() { botw::abi::tail_call<void>(0x023cffdcu, this); }
void SiteBossMoveAndAttack::loadParams_() { botw::abi::tail_call<void>(0x023cffe0u, this); }

BOTW_EXPORT(0x023d0938, &SiteBossMoveAndAttack::init_);
BOTW_EXPORT(0x023d093c, &SiteBossMoveAndAttack::enter_);
BOTW_EXPORT(0x023d0b00, &SiteBossMoveAndAttack::leave_);
BOTW_EXPORT(0x023d0b04, &SiteBossMoveAndAttack::loadParams_);
BOTW_EXPORT(0x023d08e4, &ksys::act::ai::ActionBase::destroyBaseDefault<0x023cf2a4u>);
BOTW_EXPORT(0x023d0dd8, &SiteBossMoveAndAttack::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x023d0880,
            &constructActionWithPad<SiteBossMoveAndAttack, 0x100a3040u, 0x023cf174u, 0x6cu>);

} // namespace uking::action
