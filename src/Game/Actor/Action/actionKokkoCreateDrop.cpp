// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionKokkoCreateDrop.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool KokkoCreateDrop::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489834u, 0x10489838u, 0x10075794u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487d50u, 0x10487d54u, 0x10075784u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10075774u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10075764u>>(type);
}

bool KokkoCreateDrop::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x0214bb9cu, this, heap);
}
void KokkoCreateDrop::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x0214bba4u, this, params);
}
void KokkoCreateDrop::calc_() { botw::abi::tail_call<void>(0x0214bc08u, this); }
void KokkoCreateDrop::leave_() { botw::abi::tail_call<void>(0x0214bc0cu, this); }
void KokkoCreateDrop::loadParams_() { botw::abi::tail_call<void>(0x0214bc10u, this); }

BOTW_EXPORT(0x022c5b24, &KokkoCreateDrop::init_);
BOTW_EXPORT(0x022c5b28, &KokkoCreateDrop::enter_);
BOTW_EXPORT(0x022c5b2c, &KokkoCreateDrop::calc_);
BOTW_EXPORT(0x022c5b30, &KokkoCreateDrop::leave_);
BOTW_EXPORT(0x022c5b34, &KokkoCreateDrop::loadParams_);
BOTW_EXPORT(0x022c5ad0, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0214bb48u>);
BOTW_EXPORT(0x022c5c74, &KokkoCreateDrop::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x022c5a6c, &constructActionWithPad<KokkoCreateDrop, 0x100757acu, 0x0214bae4u, 0x0u>);

} // namespace uking::action
