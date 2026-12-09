#include "Game/Actor/AI/aiGoronCannon.h"

namespace uking::ai {

bool GoronCannon::init_(sead::Heap* heap) { return botw::abi::call<bool>(0x02512408u, this, heap); }

void GoronCannon::leave_() { botw::abi::call<void>(0x02512b38u, this); }

bool GoronCannon::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c2f4u, 0x1048c2f8u, 0x10104738u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b61cu, 0x1048b618u, 0x10104728u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10104718u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10104708u>>(type);
}

void GoronCannon::loadParams_() { botw::abi::call<void>(0x02512b40u, this); }

BOTW_EXPORT(0x02669a34, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0251238cu>);
BOTW_EXPORT(0x02669a88, &GoronCannon::init_);
BOTW_EXPORT(0x02669e50, &GoronCannon::leave_);
BOTW_EXPORT(0x02669ef8, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02669f34, &aiPostLeave);
BOTW_EXPORT(0x02669f48, &GoronCannon::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x02669e54, &GoronCannon::loadParams_);

} // namespace uking::ai
