// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionRegistedActorBroadCastMessage.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool RegistedActorBroadCastMessage::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a200u, 0x1048a204u, 0x1009200cu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048a1f0u, 0x1048a1f4u, 0x10091ffcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10091fdcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10091fccu>>(type);
}

bool RegistedActorBroadCastMessage::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x02371a44u, this, heap);
}
void RegistedActorBroadCastMessage::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x02371a4cu, this, params);
}
void RegistedActorBroadCastMessage::calc_() { botw::abi::tail_call<void>(0x02371a5cu, this); }
void RegistedActorBroadCastMessage::leave_() { botw::abi::tail_call<void>(0x02371a64u, this); }
void RegistedActorBroadCastMessage::loadParams_() { botw::abi::tail_call<void>(0x02371a68u, this); }

BOTW_EXPORT(0x02371170, &RegistedActorBroadCastMessage::init_);
BOTW_EXPORT(0x02371174, &RegistedActorBroadCastMessage::enter_);
BOTW_EXPORT(0x02371178, &RegistedActorBroadCastMessage::calc_);
BOTW_EXPORT(0x0237117c, &RegistedActorBroadCastMessage::leave_);
BOTW_EXPORT(0x02371180, &RegistedActorBroadCastMessage::loadParams_);
BOTW_EXPORT(0x0237111c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x023719e4u>);
BOTW_EXPORT(0x02371468, &RegistedActorBroadCastMessage::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(
    0x023710b8,
    &constructActionWithPad<RegistedActorBroadCastMessage, 0x10092024u, 0x0237196cu, 0x294u>);

} // namespace uking::action
