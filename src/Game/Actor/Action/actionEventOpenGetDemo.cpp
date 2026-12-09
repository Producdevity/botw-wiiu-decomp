// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEventOpenGetDemo.h"

namespace uking::action {

bool EventOpenGetDemo::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104883ecu, 0x104883f0u, 0x1003f314u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1003f304u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1003f2f4u>>(type);
}

BOTW_EXPORT(0x021aba50, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x021ac3d4, &EventOpenGetDemo::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
