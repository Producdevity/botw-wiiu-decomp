// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionNearHomePosTeleport.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool NearHomePosTeleport::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489c2cu, 0x10489c28u, 0x10080a68u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487040u, 0x1048703cu, 0x10080a58u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487038u, 0x10487034u, 0x10080a48u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10080a38u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10080a28u>>(type);
}

bool NearHomePosTeleport::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x022cc1c8u, this, heap);
}
void NearHomePosTeleport::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x022cc1ccu, this, params);
}
void NearHomePosTeleport::calc_() { botw::abi::tail_call<void>(0x022cc3dcu, this); }
void NearHomePosTeleport::leave_() { botw::abi::tail_call<void>(0x022cc3e0u, this); }
void NearHomePosTeleport::loadParams_() { botw::abi::tail_call<void>(0x022cc3e4u, this); }

BOTW_EXPORT(0x023095cc, &NearHomePosTeleport::init_);
BOTW_EXPORT(0x023095d0, &NearHomePosTeleport::enter_);
BOTW_EXPORT(0x023095d4, &NearHomePosTeleport::calc_);
BOTW_EXPORT(0x023095d8, &NearHomePosTeleport::leave_);
BOTW_EXPORT(0x023095dc, &NearHomePosTeleport::loadParams_);
BOTW_EXPORT(0x02309578, &ksys::act::ai::ActionBase::destroyBaseDefault<0x022cc174u>);
BOTW_EXPORT(0x023098bc, &NearHomePosTeleport::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x02309514,
            &constructActionWithPad<NearHomePosTeleport, 0x10080aa4u, 0x022cc034u, 0x6cu>);

} // namespace uking::action
