#include "Game/Actor/AI/aiPlayerCamera.h"

namespace uking::ai {

bool PlayerCamera::isChangeable() const { return forwardChildBool<0x34u>(this); }

bool PlayerCamera::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104901ecu, 0x10491194u, 0x101de824u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101de814u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101de804u>>(type);
}

BOTW_EXPORT(0x02d00e70, (&constructAiZero<PlayerCamera, kAiCtor, 0x101de864u>));
BOTW_EXPORT(0x02d00fa0, &PlayerCamera::isChangeable);
BOTW_EXPORT(0x02d013a4, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02d013e0, &aiPostLeave);
BOTW_EXPORT(0x02d013ec, &PlayerCamera::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02d014a8, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);

} // namespace uking::ai
