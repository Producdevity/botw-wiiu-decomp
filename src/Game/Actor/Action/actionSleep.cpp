// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSleep.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool Sleep::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489168u, 0x1048916cu, 0x100a672cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487388u, 0x10487384u, 0x100a671cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x100a670cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100a66fcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100a66ecu>>(type);
}

void Sleep::loadParams_() { botw::abi::tail_call<void>(0x023fea2cu, this); }

BOTW_EXPORT(0x023e7dac, &Sleep::loadParams_);
BOTW_EXPORT(0x023e7b48, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x023e8110, &Sleep::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x023e7ae4, &constructActionWithPad<Sleep, 0x100a67c4u, 0x023fe8ecu, 0x8u>);

} // namespace uking::action
