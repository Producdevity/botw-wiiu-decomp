// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSiteBossFlyWaitTurnToTarget.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool SiteBossFlyWaitTurnToTarget::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a6f4u, 0x1048a6f8u, 0x100a1290u>,
        sead::RuntimeTypeInfo::TypeNode<0x104898e0u, 0x104898dcu, 0x100a1280u>,
        sead::RuntimeTypeInfo::TypeNode<0x104898d4u, 0x104898d8u, 0x100a1270u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100a1260u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100a1250u>>(type);
}

bool SiteBossFlyWaitTurnToTarget::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x022d0edcu, this, heap);
}
void SiteBossFlyWaitTurnToTarget::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x022d1c64u, this, params);
}
void SiteBossFlyWaitTurnToTarget::calc_() { botw::abi::tail_call<void>(0x022d1050u, this); }
void SiteBossFlyWaitTurnToTarget::leave_() { botw::abi::tail_call<void>(0x022d1c14u, this); }
void SiteBossFlyWaitTurnToTarget::loadParams_() { botw::abi::tail_call<void>(0x022d1ca4u, this); }

BOTW_EXPORT(0x023c3464, &SiteBossFlyWaitTurnToTarget::init_);
BOTW_EXPORT(0x023c3468, &SiteBossFlyWaitTurnToTarget::enter_);
BOTW_EXPORT(0x023c346c, &SiteBossFlyWaitTurnToTarget::calc_);
BOTW_EXPORT(0x023c3470, &SiteBossFlyWaitTurnToTarget::leave_);
BOTW_EXPORT(0x023c3474, &SiteBossFlyWaitTurnToTarget::loadParams_);
BOTW_EXPORT(0x023c3410, &ksys::act::ai::ActionBase::destroyBaseDefault<0x022d1bc0u>);
BOTW_EXPORT(0x023c3824, &SiteBossFlyWaitTurnToTarget::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x023c33ac,
            &constructActionWithPad<SiteBossFlyWaitTurnToTarget, 0x100a1324u, 0x022d1ae0u, 0x98u>);

} // namespace uking::action
