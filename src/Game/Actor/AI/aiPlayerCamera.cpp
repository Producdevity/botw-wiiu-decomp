#include "Game/Actor/AI/aiPlayerCamera.h"

#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

bool PlayerCamera::isFinished() const {
    auto* actor = rawPtr(mActor);
    if (!botw::abi::call<bool>(0x02d33bccu, actor) && !botw::abi::call<bool>(0x030801d0u))
        return true;
    if (botw::abi::call<bool>(0x02d33190u, actor))
        return true;
    if (botw::abi::call<bool>(0x02d94010u, actor))
        return true;
    const auto* child = vcallGetCurrentChild();
    return aiIsChildFinished(child) || aiIsChildFailed(child);
}

bool PlayerCamera::isChangeable() const { return forwardChildBool<0x34u>(this); }

bool PlayerCamera::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104901ecu, 0x10491194u, 0x101de824u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101de814u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101de804u>>(type);
}

BOTW_EXPORT(0x02d00e70, (&constructAiZero<PlayerCamera, kAiCtor, 0x101de864u>));
BOTW_EXPORT(0x02d00ed4, &PlayerCamera::isFinished);
BOTW_EXPORT(0x02d00fa0, &PlayerCamera::isChangeable);
BOTW_EXPORT(0x02d013a4, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02d013e0, &aiPostLeave);
BOTW_EXPORT(0x02d013ec, &PlayerCamera::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02d014a8, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);

} // namespace uking::ai
