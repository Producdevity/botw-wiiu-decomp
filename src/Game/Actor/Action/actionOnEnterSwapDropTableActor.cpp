// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionOnEnterSwapDropTableActor.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool OnEnterSwapDropTableActor::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489f74u, 0x10489f78u, 0x1008a37cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10489f6cu, 0x10489f70u, 0x1008a36cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10489f5cu, 0x10489f60u, 0x1008a35cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487c80u, 0x10487c84u, 0x1008a34cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1008a33cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1008a32cu>>(type);
}

bool OnEnterSwapDropTableActor::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x023432d4u, this, heap);
}
void OnEnterSwapDropTableActor::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x023432d8u, this, params);
}
void OnEnterSwapDropTableActor::leave_() { botw::abi::tail_call<void>(0x023432e0u, this); }

void OnEnterSwapDropTableActor::loadParams_() {
    botw::abi::call<void>(0x023432e4u, this);
    getStaticParam(&mDieType_s, "DieType");
}

BOTW_EXPORT(0x02343778, &OnEnterSwapDropTableActor::loadParams_);
BOTW_EXPORT(0x023436ec, &OnEnterSwapDropTableActor::init_);
BOTW_EXPORT(0x023436f0, &OnEnterSwapDropTableActor::enter_);
BOTW_EXPORT(0x02343774, &OnEnterSwapDropTableActor::leave_);
BOTW_EXPORT(0x02343698, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02343280u>);
BOTW_EXPORT(0x023438c0, &OnEnterSwapDropTableActor::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x0234362c,
            &constructActionWithPad<OnEnterSwapDropTableActor, 0x1008a39cu, 0x023431ecu, 0x50u>);

} // namespace uking::action
