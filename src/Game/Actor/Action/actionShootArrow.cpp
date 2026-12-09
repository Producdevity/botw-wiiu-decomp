// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionShootArrow.h"

namespace uking::action {

bool ShootArrow::isChangeable() const { return false; }

bool ShootArrow::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104872b4u, 0x104872b8u, 0x1009d9f8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x1009d9e8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1009d9d8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1009d9c8u>>(type);
}

BOTW_EXPORT(0x0227ba08, &ShootArrow::isChangeable);
BOTW_EXPORT(0x023b0c40, &ShootArrow::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x023b0d3c, &ksys::act::ai::ActionBase::destroyActionDefault);

} // namespace uking::action
