// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiChildDeviceReflectArrow.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void ChildDeviceReflectArrow::loadParams_() {
    botw::abi::call<void>(0x0297d4a4u, this); // uking::ai::WithoutWeaponArrow::loadParams_
    getStaticParam(&mReflectCountMax_s, "ReflectCountMax");
    getStaticParam(&mReflectAimSpeed_s, "ReflectAimSpeed");
    getStaticParam(&mReflectAccel_s, "ReflectAccel");
}

bool ChildDeviceReflectArrow::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b7d0u, 0x1048b7ccu, 0x100d9e8cu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048a784u, 0x1048b7c8u, 0x100d9e7cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100d9e6cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100d9e5cu>>(type);
}

BOTW_EXPORT(0x0253f9bc, &ChildDeviceReflectArrow::loadParams_);

BOTW_EXPORT(0x025403a8, &aiHandlePendingChildChange);
BOTW_EXPORT(0x025403f8, &ChildDeviceReflectArrow::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
