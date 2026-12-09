// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionAirOctaFloat.h"

namespace uking::action {

bool AirOctaFloat::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104872d8u, 0x104872d4u, 0x1001565cu>,
        sead::RuntimeTypeInfo::TypeNode<0x104872d0u, 0x104872ccu, 0x1001564cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1001563cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1001562cu>>(type);
}

BOTW_EXPORT(0x020b602c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x020ba87cu>);
BOTW_EXPORT(0x020b7498, &AirOctaFloat::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
