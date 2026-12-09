#include "Game/Actor/AI/aiSwarmRoot.h"

namespace uking::ai {

bool SwarmRoot::init_(sead::Heap* heap) { return botw::abi::call<bool>(0x025e7548u, this, heap); }

void SwarmRoot::leave_() { botw::abi::call<void>(0x025e83d8u, this); }

bool SwarmRoot::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b608u, 0x1048b60cu, 0x10161eacu>,
        sead::RuntimeTypeInfo::TypeNode<0x104892c8u, 0x1048b1fcu, 0x10161e8cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10161e7cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10161e6cu>>(type);
}

BOTW_EXPORT(0x0290e164, &ksys::act::ai::ActionBase::destroyBaseDefault<0x025e7324u>);
BOTW_EXPORT(0x0290e1b8, &SwarmRoot::init_);
BOTW_EXPORT(0x0290e21c, &SwarmRoot::leave_);
BOTW_EXPORT(0x0290e5ec, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0290e628, &aiPostLeave);
BOTW_EXPORT(0x0290e79c, &SwarmRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
