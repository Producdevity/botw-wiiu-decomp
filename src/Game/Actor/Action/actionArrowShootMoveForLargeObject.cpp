// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionArrowShootMoveForLargeObject.h"

namespace uking::action {

void ArrowShootMoveForLargeObject::loadParams_() {
    botw::abi::call<void>(0x020e29acu, this); // uking::action::ArrowShootMove::loadParams_
    getStaticParam(&mRayCastDist_s, "RayCastDist");
    getStaticParam(&mCallSEKeyAtStick_s, "CallSEKeyAtStick");
    getDynamicParam(&mIsReInitShoot_d, "IsReInitShoot");
}

bool ArrowShootMoveForLargeObject::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104876b4u, 0x104876b8u, 0x1001ce5cu>,
        sead::RuntimeTypeInfo::TypeNode<0x104876a4u, 0x104876a0u, 0x1001ce4cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1001ce3cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1001ce2cu>>(type);
}

BOTW_EXPORT(0x020e84e8, &ArrowShootMoveForLargeObject::loadParams_);

BOTW_EXPORT(0x020e8bf0, &ArrowShootMoveForLargeObject::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
