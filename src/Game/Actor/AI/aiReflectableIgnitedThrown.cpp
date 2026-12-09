#include "Game/Actor/AI/aiReflectableIgnitedThrown.h"

namespace uking::ai {

bool ReflectableIgnitedThrown::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x02857900u, this, heap);
}

void ReflectableIgnitedThrown::leave_() { botw::abi::call<void>(0x02857f48u, this); }

bool ReflectableIgnitedThrown::isFailed() const { return forwardChildBool<0x24u>(this); }

bool ReflectableIgnitedThrown::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d6e8u, 0x1048d6ecu, 0x101470a0u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048d6d0u, 0x1048d6d4u, 0x10147090u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10147080u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10147070u>>(type);
}

void ReflectableIgnitedThrown::loadParams_() { botw::abi::call<void>(0x02857f58u, this); }

BOTW_EXPORT(0x0285743c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02857880u>);
BOTW_EXPORT(0x02857490, &ReflectableIgnitedThrown::init_);
BOTW_EXPORT(0x0285749c, &ReflectableIgnitedThrown::leave_);
BOTW_EXPORT(0x02857518, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02857554, &aiPostLeave);
BOTW_EXPORT(0x028575d8, &ReflectableIgnitedThrown::isFailed);
BOTW_EXPORT(0x0285761c, &ReflectableIgnitedThrown::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x028574a0, &ReflectableIgnitedThrown::loadParams_);

} // namespace uking::ai
