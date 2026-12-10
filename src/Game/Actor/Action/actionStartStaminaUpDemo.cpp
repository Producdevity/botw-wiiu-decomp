// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionStartStaminaUpDemo.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool StartStaminaUpDemo::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a968u, 0x1048a96cu, 0x100a93acu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100a939cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100a938cu>>(type);
}

bool StartStaminaUpDemo::oneShot_() {
    botw::abi::call<void>(0x02b78618u, 1u, 0u);
    return true;
}

BOTW_EXPORT(0x023f9898, &StartStaminaUpDemo::oneShot_);
BOTW_EXPORT(0x023f97e0, &constructAction<StartStaminaUpDemo, 0x100a93c4u>);
BOTW_EXPORT(0x023f9844, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x023f99c8, &StartStaminaUpDemo::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
