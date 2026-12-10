// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForceOffMagneGrabbed.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool ForceOffMagneGrabbed::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10486f68u, 0x10486f6cu, 0x1000ded0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1000dec0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1000deb0u>>(type);
}

bool ForceOffMagneGrabbed::oneShot_() {
    auto* gval_1 = detail::readGlobalPtr(0x10467be0u);
    if (gval_1 == nullptr) {
        return true;
    }
    botw::abi::call<void>(0x02e2a198u, gval_1);
    return true;
}

BOTW_EXPORT(0x0207b97c, &ForceOffMagneGrabbed::oneShot_);
BOTW_EXPORT(0x0207b8c4, &constructAction<ForceOffMagneGrabbed, 0x1000dee8u>);
BOTW_EXPORT(0x0207b928, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0207baa0, &ForceOffMagneGrabbed::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
