#include "Game/Actor/AI/aiKorokPinWheelRoot.h"

namespace uking::ai {

bool KorokPinWheelRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c800u, 0x1048c7fcu, 0x101186ccu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101186bcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101186acu>>(type);
}

BOTW_EXPORT(0x026ed210, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x026ed598, &aiHandlePendingChildChange);
BOTW_EXPORT(0x026ed5d4, &aiPostLeave);
BOTW_EXPORT(0x026ed5e0, &KorokPinWheelRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
