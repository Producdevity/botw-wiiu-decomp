// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionAirOctaWoodBridge.h"

namespace uking::action {

bool AirOctaWoodBridge::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487310u, 0x1048730cu, 0x10015f70u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10015f50u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10015f40u>>(type);
}

BOTW_EXPORT(0x020bd398, &AirOctaWoodBridge::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
