// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionFirstRunelGrudgeDemo.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool FirstRunelGrudgeDemo::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048862cu, 0x10488630u, 0x100464fcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487fd4u, 0x10487fd8u, 0x100464ecu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487fccu, 0x10487fd0u, 0x100464dcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100464ccu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100464bcu>>(type);
}

bool FirstRunelGrudgeDemo::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x0216e7a8u, this, heap);
}
void FirstRunelGrudgeDemo::calc_() { botw::abi::tail_call<void>(0x0216eb9cu, this); }
void FirstRunelGrudgeDemo::leave_() { botw::abi::tail_call<void>(0x0216ebd0u, this); }
void FirstRunelGrudgeDemo::loadParams_() { botw::abi::tail_call<void>(0x0216ec64u, this); }

BOTW_EXPORT(0x021d1a10, &FirstRunelGrudgeDemo::init_);
BOTW_EXPORT(0x021d1ac8, &FirstRunelGrudgeDemo::calc_);
BOTW_EXPORT(0x021d1acc, &FirstRunelGrudgeDemo::leave_);
BOTW_EXPORT(0x021d1ad0, &FirstRunelGrudgeDemo::loadParams_);
BOTW_EXPORT(0x021d19bc, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0216e754u>);
BOTW_EXPORT(0x021d1da4, &FirstRunelGrudgeDemo::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x021d1958,
            &constructActionWithPad<FirstRunelGrudgeDemo, 0x10046570u, 0x0216e6e4u, 0x70u>);

} // namespace uking::action
