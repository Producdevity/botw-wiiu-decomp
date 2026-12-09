#include "Game/Actor/AI/aiKeeseSwarmNormal.h"

namespace uking::ai {

bool KeeseSwarmNormal::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x025c2384u, this, heap);
}

void KeeseSwarmNormal::leave_() { botw::abi::call<void>(0x025c6c00u, this); }

bool KeeseSwarmNormal::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c78cu, 0x1048c790u, 0x101168b0u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b490u, 0x1048b494u, 0x10116890u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10116880u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10116870u>>(type);
}

void KeeseSwarmNormal::loadParams_() { botw::abi::call<void>(0x025c6c6cu, this); }

BOTW_EXPORT(0x026e3a58, &ksys::act::ai::ActionBase::destroyBaseDefault<0x025c21d0u>);
BOTW_EXPORT(0x026e3aac, &KeeseSwarmNormal::init_);
BOTW_EXPORT(0x026e3ab8, &KeeseSwarmNormal::leave_);
BOTW_EXPORT(0x026e3e14, &aiHandlePendingChildChange);
BOTW_EXPORT(0x026e3e50, &aiPostLeave);
BOTW_EXPORT(0x026e3e80, &KeeseSwarmNormal::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x026e3abc, &KeeseSwarmNormal::loadParams_);

} // namespace uking::ai
