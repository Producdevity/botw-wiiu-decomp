// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSendTargetActorRequestShareAwn.h"

namespace uking::action {

bool SendTargetActorRequestShareAwn::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a45cu, 0x1048a460u, 0x100995b4u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048a454u, 0x1048a458u, 0x1009958cu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048a41cu, 0x1048a420u, 0x1009957cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1009956cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1009955cu>>(type);
}

bool SendTargetActorRequestShareAwn::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x0239c980u, this, heap);
}
void SendTargetActorRequestShareAwn::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x0239c984u, this, params);
}
void SendTargetActorRequestShareAwn::calc_() { botw::abi::tail_call<void>(0x0239c988u, this); }
void SendTargetActorRequestShareAwn::leave_() { botw::abi::tail_call<void>(0x0239c98cu, this); }
void SendTargetActorRequestShareAwn::loadParams_() {
    botw::abi::tail_call<void>(0x0239c990u, this);
}

BOTW_EXPORT(0x0239d0c4, &SendTargetActorRequestShareAwn::init_);
BOTW_EXPORT(0x0239d0c8, &SendTargetActorRequestShareAwn::enter_);
BOTW_EXPORT(0x0239d0cc, &SendTargetActorRequestShareAwn::calc_);
BOTW_EXPORT(0x0239d0d0, &SendTargetActorRequestShareAwn::leave_);
BOTW_EXPORT(0x0239d0d4, &SendTargetActorRequestShareAwn::loadParams_);
BOTW_EXPORT(0x0239d238, &SendTargetActorRequestShareAwn::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
